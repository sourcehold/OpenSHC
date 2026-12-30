# Matching tricks in OpenSHC: what they are, why they are there, and why they should go

*Surveyed on 2026-12-07: `main` at e6e33e78c and the heads of all 41 open pull requests (sourcehold, gynt and kotijekriv
branches). Counts are from `git grep` over `src/OpenSHC` and the `cmake/` and `reccmp/` lists.*

A **trick** here is anything that makes a function reach 100% in reccmp without being plain, idiomatic C++ that the
original authors could have written. Each one either changes how the compiler sees the code (build flags, visibility,
pragmas, keywords), forces an instruction sequence (inline assembly, `volatile`, `__forceinline`), or changes how the
match is *counted* (status-file conventions, reccmp data). They were all added for a reason, and most of those reasons
are real properties of the original binary. But each one hides that reason instead of reproducing it, and most of
them are fragile: an unrelated header edit or a new callee can move the result.

The common removal path is the same for nearly all of them: **reproduce the cause, not the symptom.** The original
was built from ordinary translation units holding several classes each, with no `/GL` (see
`tools/compiler-internals/gl-conundrum.md`). Once enough of a class is reimplemented that its functions can be
compiled together, as the original compiled them, most of these tricks stop being needed.

## Summary

| # | Trick | On main | On open PRs | Kind |
|---|---|---|---|---|
| 1 | Per-file `/GL` (`cmake/compiler-flags-gl.txt`) | 502 files | every branch | build |
| 2 | Function-visibility units (`cmake/function-visibility.txt`, `OPENSHC_FUNCTION_VISIBILITY_UNITS`) | 134 callers | most branches | build |
| 3 | `__declspec(noinline)` forwarder in an inheriting struct | 1 | — | source |
| 4 | `volatile` reads and writes | 9 files | #242, #526, #529, #559 | source |
| 5 | `__forceinline` helpers | 0 | #313 | source |
| 6 | `#pragma optimize("", off)` | 0 | #242 (5 files) | source |
| 7 | Function-like `#define` macros local to a `.cpp` | 1 | #242, #243, #559 | source |
| 8 | Inline `__asm` blocks and `*Asm.hpp` macro headers | 38 files, 4 headers | #275, #293, #313, #373, #470 | source |
| 9 | A missing return value through `__asm` (`#pragma warning(disable : 4716)`) | 1 | carried by branches | source |
| 10 | `__assume(0)` after a call the compiler cannot see is noreturn | 1 | carried by branches | source |
| 11 | Header types changed only for a match | via Ghidra syncs | #275, #279, #373 | headers |
| 12 | Status-file and reccmp counting conventions | many lines, 32 csv rows | most branches | scoring |
| 13 | Source shapes chosen for the allocator | throughout | throughout | source (borderline) |
| 14 | Translation-unit symbol count, padded by `cmake/unit-padding.txt` | a few functions | — | build |

---

## 1. Per-file `/GL` — `cmake/compiler-flags-gl.txt`

**What it does.** Every `.cpp` listed is compiled with `/GL` (whole-program optimisation), so code generation for it is
deferred to the linker, which sees the bodies of all other `/GL` objects.

**How it works.** `CMakeLists.txt` reads the list and sets `COMPILE_OPTIONS /GL` on those files. When caller and callee
are both `/GL`, the back end knows which registers the callee really writes. The caller can then keep `this` in `ecx`,
or a value in `edx`, across the call instead of spilling it to a callee-saved register. It can also inline across files.

**Why it was added.** In the original, callers often keep `ecx`/`edx` live across calls to functions they know leave
them alone. With one function per `.cpp`, our compiler never sees the callee, assumes `eax/ecx/edx` are clobbered, and
renames every register after the call. `/GL` on both sides restores that knowledge. It is only effective when the
callee's function resolver is switched on, so the callee is compiled from our source and not proxied to the binary.

**Why it should be removed.** The original was **not** built with `/GL`: its Rich header shows 170 C and 100 C++
objects and zero `/GL` objects (`gl-conundrum.md`). What `/GL` imitates is the original's real layout: several classes per
translation unit, where `c2.dll` remembers which registers each already-compiled function writes. So `/GL`:
- produces the right registers for the wrong reason. Link-time code generation also changes inlining, function
  order and data layout in ways the original never had.
- grows without bound: 502 files on main. Every addition can shift other `/GL` functions, and the per-file list must
  be maintained by hand.
- makes builds slower and incremental builds much slower, since every link re-generates code for all `/GL` objects.

**Replacement.** Compile functions in the translation units the original used (`tu_layout.py` / `tu_merge.py` recover
those boundaries from the function addresses). Until then, prefer visibility units (2) over `/GL`, as the maintainers
already ask.

## 2. Function-visibility units — `cmake/function-visibility.txt`

**What it does.** With `-DOPENSHC_FUNCTION_VISIBILITY_UNITS=ON`, each caller listed in the manifest is compiled in
one generated wrapper translation unit together with the callees indented under it, instead of in its own file.

**How it works.** `cmake/function-visibility-units.py` groups the listed functions and writes one wrapper `.cpp` per
group that `#include`s the members. The wrappers replace their members in the build, and the members leave the `/GL`
list. Inside a wrapper, the compiler has already compiled the callee when it reaches the caller. It therefore knows the
callee's register usage, exactly as in the original's multi-function translation units. The option is **off by
default**. Status lines record both figures: `X% | 100.0 with OPENSHC_FUNCTION_VISIBILITY_UNITS on`, or, on some
branches since 2026-12-07, the visibility figure first (see 12).

**Why it was added.** It is a closer imitation of the original than `/GL` (1): it is the same mechanism, same-unit
register knowledge, without link-time code generation.

**Why it should be removed.**
- It is a build mode, not the default build, so the default build does not match. CI's regression check reads only
  the first figure of a status line, which is why some lines now lead with the visibility figure.
- The manifest is hand-written and per caller. A callee used by several callers is compiled into several units, and
  internal-name clashes force some groups apart.
- Changing what is in a unit changes the unit's symbol count, which can move unrelated functions (14). `cmake/unit-padding.txt`
  steers it per member.

**Replacement.** The same as (1): real multi-function translation units that follow the original's layout.
The manifest is the best record we have of which functions belonged together, so it is the starting point for that.

## 3. `__declspec(noinline)` forwarder in an inheriting struct

**Where.** `Map/TileMapState/getHeightAtTileIncludingOwnersBuildings.cpp` (main, from #560).

```cpp
namespace {
    struct GatehouseTotalHeight : TileMapState {
        __declspec(noinline) int getTotalHeightAtTile(int tile)
        {
            return MACRO_CALL_MEMBER(OpenSHC::Map::TileMapState_Func::getTotalHeightAtTile, this)(tile);
        }
    };
}
```

**What it does.** It redeclares a `TileMapState` method in a local class that inherits from it. Its body forwards to the
real function through the resolver. The caller then calls `static_cast<GatehouseTotalHeight*>(this)->getTotalHeightAtTile(tile)`.

**How it works.** A call through `MACRO_CALL_MEMBER` goes through the resolver's function pointer, so the compiler emits
an indirect call with its own register setup. A call to a real, non-inlinable member function produces the original's
direct `call` with `this` in `ecx`, and the same register use around it. `noinline` keeps the forwarder from
being inlined back into the indirect call. reccmp then sees identical code apart from the call target (status line:
`100.0% | 99.3 raw, 100 normalized: Only the call target differs`).

**Why it was added.** The callee `getTotalHeightAtTile` is not reimplemented, or not visible, in this build, so a
direct call to it is impossible.

**Why it should be removed.** It adds a fake class and a fake function to the program that the original never had. The
call goes to the forwarder, not the real function, so the binary is not equivalent call-for-call. Once
`getTotalHeightAtTile` is reimplemented and its resolver is on, the caller can call it directly and the struct goes away.

## 4. `volatile` reads and writes

**Where.**
- main:
  - `determineBuildingPlacementRotation` (`int volatile wallTileCount`, `int* volatile wall`);
  - `placeRock` (`*(short volatile*)&kind`);
  - `processDamageToBuilding` (`BOOLEnum volatile destroyed`);
  - `processEntityDamageToBuildingCollateral` (brush tile and `HeightLayer` read);
  - `raiseLand` (brush tile and `LogicLayer` write);
  - `renderPreviewMapperWithBrush` (`x`);
  - `updateGFXLayers` and `updateGfxLayer` (`GMFirstPictureIndex`, via the `GM_FIRST_PICTURE_INDEX` macro).
- PRs:
  - #242: `updateGfxLayer`.
  - #526: `updateSection1034Info` (`pass = *(int volatile*)&pass + 1`) and `updateWildlifeGrid` (`row = *(int volatile*)&dy`).
  - #559: `updateSection1034Info`.
  - #529: `MenuView_CrusadeMap_DoEveryFrame` (two `DAT_GameCore` fields).

Where only one access of a variable needs it, it is written `IN_MEMORY(type, variable)` (`src/precomp/CompileMacros.h`).

**What it does.** It forces a load or store to happen exactly where it is written, as a memory access. The compiler
may not keep the value in a register, combine two reads, move the access, or strength-reduce it across a loop.

**How it works.** Every `volatile` access is a side effect to MSVC's optimiser. The value is not a candidate for value
numbering, copy propagation, loop strength reduction or register allocation. The original re-reads memory at
those points (a stack slot that is reloaded, a global read twice, a loop counter kept in memory), so a `volatile`
cast reproduces the reload.

**Why it was added.** The original reloads values that our otherwise-identical C++ lets the optimiser keep in a
register or fold away.

**Why it should be removed.**
- It states something false: none of these values can change behind the compiler's back. A reader takes `volatile` to
  mean hardware or another thread.
- It pessimises: every such access stays a memory access forever.
- The real cause is almost always something the original source did differently: a store through a pointer the
  compiler had to treat as aliasing, a separate local, a different loop form, or a callee in the same unit that might
  write the global. In `c2.dll`, `GoptSingleUseCopyProp` (0x10b4e110) forwards a load when nothing in
  between may write it, and `GoptDetermineCondition` (0x10b51400) folds a re-test of an already-known value. Reproducing the
  original's aliasing or test removes the `volatile`. `updateTribeUnitAssignments` did that with a narrowed compare
  instead of a `volatile` read.

## 5. `__forceinline` helpers

**Where.** #313 (kotijekriv): `copyBinkToVideoBuffer` (`copyBinkToVideoBuffer_copyFrame`) and `renderBltAndFlip`
(`blitMenuOverlayUnk`).

**What it does.** It writes a repeated block once as a `static __forceinline` function, which the compiler must expand
at every call.

**How it works.** At `/O2`, MSVC 2005 inlines a small `static` function only when its heuristics say so. For these
bodies they say no, so plain `inline` leaves a real call that the original does not have. `__forceinline` overrides
the heuristic.

**Why it was added.** The original has the block expanded in place, probably from a macro or duplicated source.

**Why it should be removed.** It is a compiler-specific override, not how the original was written. It also inlines
whatever the heuristic rejected, which can change register pressure in ways that only happen to match today. The
code should be written the way the original was: duplicated, or as a macro if the same text really appears
several times.

## 6. `#pragma optimize("", off)`

**Where.** #242: `updateGFXLayers`, `updateMacroLayerRelated`, `updateGfxLayer`, `setBitFlagBasedOnWallTowerGatehouseOrKeep`,
`setTerrain`.

**What it does.** It compiles the function without optimisation, in the middle of an `/O2` build.

**How it works.** With optimisation off, there is no global register allocation, every local gets a stack slot, `this`
is spilled, and `ebp` is a frame pointer. That is the code these five originals show (AGENTS.md: "a frame pointer plus
a `this` spill — the original was built without optimisation").

**Why it was added.** These functions were evidently compiled without optimisation in the original, perhaps in a
debug-built object.

**Why it should be removed.**
- It is a build setting smuggled into the source.
- `quick_diff` and the `/FA` helpers do not see it as a separate mode, which makes their figures misleading (the
  shift_sweep report on #242 found its quick_diff ratios unusable for these files).

**Replacement.** If these functions belong to an object the original compiled without optimisation, that is a property
of the build. It belongs in the build files, for example a `cmake/compiler-flags-od.txt` next to the `/GL` list, ideally
for whole recovered translation units.

## 7. Function-like `#define` macros local to a `.cpp`

**Where.**
- main: `updateGfxLayer` (`GM_FIRST_PICTURE_INDEX`, which hides a `volatile` read; see 4).
- #242: `updateGfxLayer` (`DIRECTION_OFFSET`, `SEA_EDGE_PICK`, `ROTATE_BITFLAG_BY_ORIENTATION`, `MIN_OF`) and
  `computeTileLuminescence` (`MAX_OF`).
- #243 and #559: `processFoodConsumption` and `updateCrowding` (`PLAYER_FIELD(type, field)`).

**What it does.** It expands a repeated expression textually. `PLAYER_FIELD` walks to a player field by computed byte
offset instead of through the struct.

**How it works.** A macro is pasted before the compiler runs, so every use gets its own copy of the expression. A helper
function or a cached pointer would be a shared value the optimiser can CSE or keep in a register. `PLAYER_FIELD`'s
address arithmetic reproduces the original's base-plus-offset addressing, which a struct member access lowers
differently.

**Why it was added.** Each removes a specific difference: a value the original recomputes, or an address form the
original uses.

**Why it should be removed.** Macros hide types and are hard to review. Functions that only match with one belong in a separate, hack-only PR.
`PLAYER_FIELD` in particular bypasses the struct definition, so a header change to the player struct would not reach it.
Usually a correct field type in the header, or the original's local variable structure, gives the same code.

## 8. Inline `__asm` and `*Asm.hpp` macro headers

**Where.**
- main: 38 `.cpp` files, mostly `IO/LowLevelMemory`, `IO/DecoderState`, `UI/Rendering/{PencilRenderCore,TextureRenderCore}`,
  `UI/MinimapViewState`, some `PathFindingState`/`UnitsState`/`DirectionAlgorithmState`. Also four macro headers:
  `LinkageNeighbourAsm.hpp`, `NeighbourFlagsAsm.hpp`, `NeighbourFlagsGlobalAsm.hpp` and `RGB555To565Asm.hpp`.
- PRs:
  - #275: `TroopValueState.asm.hpp`, used by `recomputeAttackInfo`.
  - #293: `rotateByteLeft` and `computeMaskedBitAccumulator`.
  - #313: `BlitMapImageWithVerticalClipAndYOffset`.
  - #373: `findLinkageBasedPathOrWalkRadius` and `findSuitableSpawnLocationUnk`.
  - #470: `drawMinimap`.

**What it does.** It emits the given instructions verbatim; the compiler only allocates around them.

**Two different cases:**
- **Faithful.** The original itself contained hand-written assembly. AGENTS.md gives the signals: `mov reg, 0` (no
  compiler materialises zero that way) and `mov eax, 0` followed by `mov ax, [..]`, a hand-rolled `movzx`. A recurring
  instruction stream that never appears as a call was a macro, hence the `*Asm.hpp` headers. Reproducing hand-written
  assembly as `__asm` is not a trick; it is what the original source had. Most of main's rendering and memory
  routines are in this group.
- **Forced.** `__asm` used to obtain an instruction sequence that the compiler *would* generate from C++, but not
  from the C++ we found. A likely example is #293's `rotateByteLeft`: a `switch` over constant `rol` counts, which
  the original may have written with an intrinsic or a shift-or expression. These are tricks.

**Why the forced kind should be removed.** It freezes register choices that should come from the compiler, so
the function is no longer C++ the compiler optimises. It also blocks every later improvement to the surrounding code.
Each `__asm` block forces `ebp` as a frame pointer for the whole function (AGENTS.md), which itself changes allocation.
Each such block should be checked against the `mov reg, 0` signals. Where they are absent, the block should be replaced
by C++ (an intrinsic such as `_rotl`, or the C form the original was compiled from).

## 9. A missing return value through `__asm`

**Where.** `Global/Init/Constructor_Empty.cpp` (main; carried by all branches).

```cpp
#pragma warning(push)
#pragma warning(disable : 4716) // must return a value
void* Init::Constructor_Empty()
{
    __asm { mov eax, ecx }
}
#pragma warning(pop)
```

**What it does.** It returns the incoming `ecx` in `eax` from a `__cdecl` free function that has no way to name `ecx`.
The function then falls off its end, and the warning that a value-returning function returns nothing is silenced.

**Why it was added.** The original is `mov eax, ecx; ret`. That is what a trivial `__thiscall` constructor returning
`this` compiles to, so it is most likely one, declared in the headers as a free function.

**Why it should be removed.** The real fix is the declaration: as a member function or `__thiscall`, it is `return this;`
and needs neither the asm nor the pragma. It is a header/Ghidra signature correction.

## 10. `__assume(0)` after a call the compiler cannot see is noreturn

**Where.** `Global/WinMain.cpp` (main; carried by all branches), after `MACRO_CALL(OpenSHC::OS_Func::_exit)(0);`.

**What it does.** It tells the optimiser that the point is unreachable, so no epilogue and no stack cleanup are emitted
after the call.

**Why it was added.** `_exit` is `noreturn`, but the call goes through the resolver's function pointer, which loses that
attribute. The original has no code after the call.

**Why it should be removed.** It works around the proxy. Once `_exit` is called directly with its `__declspec(noreturn)`
declaration visible (reimplemented, or declared as such in the resolver), the compiler drops the epilogue by itself.

## 11. Header types changed only for a match

**Where.** Generated headers are changed in PRs, listed for porting to Ghidra; main carries them after
each "upstream ghidra changes" sync. Still PR-only:
- #373: `findNextTileInExistingSearchThatIsModuloDistanceAway` returns `int`.
- #279: `Tribe::countdown` is `short`.
- #275: `assignBehaviorTypeToNearbyTribes` takes `int`.

**Why it is listed.** Most of these are genuine corrections: the original reads the field signed, or leaves a result in
`eax`. They belong in Ghidra. A few were chosen only because they compile to the right code, and would be wrong
as types. Each should be justified by the original's loads and stores across *all* users (`movsx` vs `movzx`, `eax` used
by callers), not by one function's score.

## 12. Status-file and reccmp counting conventions

These do not change the binary. They change what the status file says the match is.

| Convention | What it records | Why | Why it should go |
|---|---|---|---|
| `reccmp/float-literals.csv` (45 rows) | Pairs our float constants and CRT helpers with the original's labels | reccmp otherwise reports differing addresses for identical constants | It belongs in reccmp's symbol matching, not a hand-kept list |
| `100% \| Reimplemented` at 100% *normalized* only | "Only call targets differ" | A call goes to a forwarder or proxy (3, 10) | The binary does not match call-for-call; it should go once the callee is direct |
| `100% (counted)` / "reccmp symbol artefact" | Raw below 100 because of a label or jump-target naming difference | reccmp names one side's label differently | It should be fixed in reccmp's label pairing |
| `100.0% \| 100.0 with OPENSHC_FUNCTION_VISIBILITY_UNITS on (X% without)` | The visibility figure first (since 2026-12-07, #501, #527, #556, #396) | The regression check reads only the first number | The default build is X%, see (2) |
| `96.5% \| 96.5 at best TU symbol count (shift_sweep), 96.1 as built` | The best figure over the 64 symbol-count shifts (createAnimal, #555) | A header edit moved the count, not the code (14) | The binary as built does not reach it |
| `100.0% \| 99.3 raw, 100 normalized` / `100.0% \| 99.9 raw` (#560, #396) | The figure set to the best known so the regression check passes | The other branch's line claims 100 for the same or worse code | It is the number the check needs, not a measurement |

## 13. Source shapes chosen for the allocator (borderline)

These are ordinary C++, but chosen for what the optimiser does with them rather than for readability. They are not
hidden, but they break when MSVC's inputs change, and they are easy to "clean up" by accident.

- **`goto`**: 13 files on main and up to ~100 hits on some drafts. It forces the block order or a shared tail the original has.
- **Duplicated code**: `UpdateFlag_1_2_4_Entity` (#527/#556) writes the frame check four times. Only then does the constant
  0 gain enough benefit to be kept in `edi`, as in the original.
  `unlinkEntityFromTile` writes the final unlink in both arms. Tail merging folds the copies back after
  allocation, but at allocation the extra zero store lifts the zero's benefit from 2 to 3. Below 3, `CmdPostspill`
  takes a register that holds only a constant away again (msvc-backend.md, "A register that holds only a constant").
- **Identical arms**: an `if`/`else if`/`else` whose arms all hold the same statements. MSVC removes the tests and the
  copies, but only after it has handed out the registers, so until then they count as extra uses of a variable. They are written
  with the macros `KEEP_ALIVE(value, statements)` and `IDENTICAL_ARMS_N(tests, statements)` from
  `src/precomp/CompileMacros.h`, so that they can be found and removed. `processFoodConsumption` is an example: one
  `KEEP_ALIVE` makes its loop walk the same field as the original, which took a hand-written pointer before.
- **Casts that dodge an optimisation**: `(short)_time != 0` in `updateTribeUnitAssignments` (#279) keeps a re-test
  that value numbering would otherwise fold.
- **Commuted operands**: c2's CSE compares operand trees as written, so `translationMatrix[half + y]` next to a
  `row = y + half` is computed again. `updateGatePassagePathLinkage` had that form; it now writes the lookup out for
  each read with `y + half` and no longer needs it.
- **Global instance instead of `this`**: calling through `DAT_*::ptr` or `DAT_*::instance` changes base-register choice.
- **Removing an unused include**: `initializeOrAdvanceAttackWave` (#554) went back to 100% only because removing it
  lowered the translation unit's symbol count (14).

## 14. Translation-unit symbol count (accidental, not a trick, but it decides some "100%"s)

`c2.dll` hashes address constants into a 64-bucket table by their translation-unit-wide symbol number. Every enum and
typedef declared above a function shifts it (`msvc-backend.md`, "The TU symbol count decides some register choices";
`shift_sweep.py`). Known sensitive functions:
- **initializeOrAdvanceAttackWave (#554):** 100% or 46.8%, nothing in between. It holds 100% only for 13 symbols fewer
  to 6 more than today.
- **MenuView_HistoricMissionIntro_DoEveryFrame (#529):** about 15 symbols of margin.
- **createAnimal (#555):** 96.1% as built, 96.5% at best.
- From main's screen: `placeDefensiveStructureTile`, the gameplay and sound option sliders, and
  `DisplayMapDescriptionAndAllocatePlayersToSlots`.

It means a header-only change can move a "finished" function, and the status line cannot tell.

**Padding the count (`cmake/unit-padding.txt`).** Where a function reaches 100% only at some symbol counts, the build
can give it one. Each line of the manifest names a `.cpp` and a number N; the wrapper generator
(`cmake/function-visibility-units.py`) declares N dummy typedefs right before the wrapper includes that `.cpp`, so only
that member and the members after it in the wrapper get other symbol numbers. A `.cpp` in no group gets a wrapper of
its own for it. The padding is never written into a source file.

To find N: give the `.cpp` the line `FILE 0` (for a file in no group, so it gets its wrapper; that alone can move it:
`LaunchSinglePlayerMapGame` drops from 100 to 99.4 in a wrapper of its own), configure, then
`real_shift_sweep.py OUT.jsonl --unit FILE --before` sweeps the 64 shifts in the generator's own form and scores every
function of the translation unit at each. Choose a shift in the middle of a run of good ones at which no function of the
unit is lower than at shift 0, write it as N, and keep it only if a full build and `reccmp_report.py cmp` against a
baseline show nothing worse anywhere. The sweep's ratio reads every global as `G`, so two loads from different globals
in the other order score the same: where the report splits the best shifts into several listings ("code at best"),
build one shift of each and let reccmp pick (`LobbyscreenStartButtonClick` ties at 9 and 38, and only 38 is 100.0).

What it does not reach: a function whose deciding symbols are all declared before the pad (in the precompiled header,
or by an earlier member) does not move at all, and padding before the unit's first member is then the next thing to
sweep (it reached `MenuView_HistoricMissionIntro_DoEveryFrame`, which padding before its own .cpp did not move).
Measured without a padding that helps: `createAnimal` gives one listing at every shift, before its .cpp or at the top of
its wrapper, so the 96.5 that `shift_sweep.py` found on a copy compiled alone is not reachable as built;
`processEntityDamageToUnit` and `UpdateUnitLossSpeechFeedback` give one best listing before their own .cpp and before
their unit's first member; `drawMinimap` gives four listings, which reccmp scores 99.9 or 99.8.

This is a match-driven hack like the others: N is tied to every declaration above the member, so a header edit there
moves the best N again, and the function then drops as built until the sweep is rerun. It goes away with the rest of
(14) once the translation units are the original's.

---

## Suggested order for removal

1. **Free now:** 9 and 10 (fix the declarations), forced `__asm` in 8 (check the signals, use intrinsics), 5 and 7
   (write the code as the original did).
2. **When the callee is reimplemented:** 3 (call directly), the "normalized only" lines in 12.
3. **Root cause, larger work:** 1, 2, 4 and 6 by compiling the original's translation units together
   (`tu_layout.py`, `tu_merge.py`, and the visibility manifest as the record of which functions belonged together).
   This also makes 14 stable, because the symbol count then matches the original's.
4. **Tooling:** the reccmp-side conventions in 12 (float literals, label pairing) belong in reccmp's matching.
