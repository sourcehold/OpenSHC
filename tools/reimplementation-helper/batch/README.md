# Batch reimplementation helpers

Scripts for working on many functions at once: everything listed in
`cmake/openshc-sources.txt.local`. They were written for a style pass over ~350 functions
and complement the openshc-mcp tools (same build, reccmp and commit commands, but with
compact output and one run covering the whole list).

Run them from anywhere with Python 3; they `chdir` to the repository root. Scratch
output goes to `build-RelWithDebInfo/batch/` (git-ignored). A recent `clang-format`
(`pip install clang-format`, or set `CLANG_FORMAT`) is needed for the scripts that
rewrite sources, because the Visual Studio bundled one is too old for `.clang-format`.

| Script | Purpose |
|---|---|
| `build_quiet.py [--keep-going]` | `build.bat RelWithDebInfo OpenSHC.exe`, prints only errors (the compiler's, or cmake's when the configure fails) and `BUILD_OK`/`BUILD_FAIL` (build.bat exits 0 even on errors). Retries once on a PDB server error, see the note below. |
| `build_parallel.py [-j N] [--no-link] [--dry-run] [filter...]` | The same build with the object compiles run `-j` at a time, then `build_quiet.py` for the link and the verdict. nmake has no `-j`, so a whole-list build otherwise compiles one file on one core: the 1138 object compiles take ~38 minutes at `-j 4` on four cores, against ~2.4 objects a minute serially (~7.5 hours for the same set); ~50 minutes for a full run including the LTCG link. Replays nmake's own command per object, so it is the same compiler, flags and response file; see the note below before changing it. |
| *(any script)* | Builds and compares `OpenSHC.dll` by default; set `OPENSHC_TARGET=OpenSHC.exe` to build and compare the executable (with `reccmp/exe`) instead. |
| `remove_resolvers.py` | The one-off rewrite that replaced the function and struct resolvers with direct calls and plain globals; see its docstring. |
| `generate_initial_values.py write\|check NAME...` | Writes a global's initial values from the original's `.data` as an aggregate initializer in `src/OpenSHC/Globals/NAME.cpp`, typed from the exe's PDB; `check` compares the built `OpenSHC.exe`'s bytes with the original's. Run it with the `reccmp/exe` venv's Python. |
| `syntax_check.py [-j N] [substr...]` | `cl /Zs` every (matching) list file, `-j` at a time; finds all compile errors in one pass without linking, and far cheaper than compiling (20 files of `AI/AICState`: 47s at `-j 4`, 134s serially, 676s to actually compile at `-j 4`). |
| `reccmp_report.py [--run] pct\|save\|cmp\|diff` | Match % and *normalized* % (call/tail-jump targets and resolver addresses ignored) per function, snapshots, before/after comparison, compact asm diffs. |
| `orig_asm.py NAME [--both\|--stats]` | The **original** instruction stream of one function (not the interleaved diff), in address order; `--stats` reports the tells that decide how to reimplement it: `mov reg, 0` (handwritten asm), frame pointer, frame size, jump tables. |
| `show_functions.py PREFIX [--skip-100]` | Print function bodies under `src/OpenSHC/PREFIX` with their percentages, in the block format `splice_functions.py` reads. |
| `splice_functions.py BLOCKS.txt` | Replace many function bodies at once (keeps the `// FUNCTION:` line, can add includes/usings), then clang-format. |
| `commit_progress_batch.py PREFIX... [Name=remark]` | One `reimplement:` commit per changed function with its status line, like `commit_progress`. |
| `enable_local_functions.py [--disable]` | Set the `MACRO_FUNCTION_RESOLVER` flag to `true` for exactly the .cpp files in the build list, so calls between them land in our own code. `/GL` buys nothing without this - LTCG cannot see a callee it does not compile (`getSalesPrice` 68.4% -> 100%). The repository-wide `Enable-Reimplemented-Functions.ps1` flips every resolver that has a .cpp anywhere in the tree, which does not link while the list is a subset. Never committed, like the `Globals` flags. |
| `unit_build_list.py FILE.cpp... [--append] [--dry-run]` | Write the build list a function has to be measured with: every .cpp of its group in `cmake/function-visibility.txt` (a proven span of the original's translation unit, or a caller with the callees it must see), plus any target in no group. The full build compiles each group as one unit, so a narrow list that holds only the target measures it against a different unit: `UpdateGranary` read 28.4% and `UpdateArmory` 37.6% on their own, against 60.9% and 69.4% with their 255-file span, which is what the status file records. |
| `link_fix.py [-j N] [--rounds N]` / `link_fix.py LOG...` | Make a narrowed build list link. With the data resolvers enabled every global the list touches needs its constructor and destructor, and the `ConstructedInstance` initialisers in `Global/Init`; `link_fix.py` reads the `unresolved external symbol` lines, appends the .cpp that defines each one, re-runs `enable_local_functions.py` and `build_parallel.py`, and repeats until it links (a 255-file span needed 21 extra files over two rounds). Given saved build output instead, it only extends the list. |
| `fix_func_refs.py [--drop-include H]` | After a header refactor: rewrite `X_Func::name` references whose resolver moved to another namespace. |
| `move_to_resolver_namespace.py FILE...` | After a header refactor: re-wrap a definition in its resolver's new namespace and `git mv` it to the matching folder. |
| `refactor_struct_fields.py ERRORS.txt [--dry-run] [--window N]` | After a Ghidra sync renamed struct fields: read a `syntax_check.py` log and rename every `C2039` field to whatever now sits at that offset. The offset comes from the old name (`field10_0x49d4b4`), or, for a named field, from `git rev-list --all` over the header. One pass fixed 483 uses in 119 files after the November 2026 sync. Re-run it until `syntax_check.py` is clean: cl stops a file at `C1903`, so later uses in the same file are only reported on the next pass. |

Analysis helpers, for deciding *what* to change when a function is stuck below 100%:

| Script | Purpose |
|---|---|
| `diagnose.py NAME\|FILE.cpp` | **Start here.** One page for one function: resolver switches, `slot_map.py` frame, `structural_diff.py` mix/order/duplicates/polarity, the `diff_triage.py` flags and every `diff_*.py` detector, read with the rules from `finding-mismatches.md`, ending in a verdict (FRAME / MIX / ORDER / ALLOCATION / RET ...) and the command to run next. About half a minute. Pair it with `tools/compiler-internals/tuple_dump.py`, which prints the function after every compiler phase and says *which pass* made a difference. |
| `diff_triage.py [--run] [filter]` | One line per function: match %, raw and register/slot-normalized difflib ratios, `sub esp` frame size per side, byte-sized `[esp]` accesses per side, `ret` placement. Flags `FRAME` / `BYTE` / `RET` / `alloc-only`. |
| `slot_weight.py FILE.cpp [--reorder]` | Which local got which `[esp + N]` slot, read out of MSVC's own `_name$ = N` table in a `/FA` listing, beside each local's reference count and weight per byte - the key `StkColorCmp` actually sorts on. Says whether the layout is monotone in that weight, flags slots shared by several locals and locals placed on a dead parameter's slot, and with a reccmp run names the first position where the original's slot census disagrees with ours. `--reorder` sorts the declarations by descending weight, which only decides ties. |
A walkthrough of these three - frame, then instruction mix, then registers, with two worked
functions and the traps - is in [../../compiler-internals/finding-mismatches.md](../../compiler-internals/finding-mismatches.md).

| `slot_map.py FILE.cpp [--orig-only] [--refs]` | Compares the function's **stack frame** against the original's, with no reccmp run. Ours is read from MSVC's `/FA` slot table; the original's is inferred from its disassembly by propagating `esp` depth over the control-flow graph, which needs each callee's `ret N` since a `__thiscall` callee pops its own arguments invisibly. Prints both layouts side by side with each slot's offset, size, reference count and the `weight * 1000 / size` key `StkColorCmp` sorts on, and pads the shorter column at the front so a missing local shows up as one `?` row rather than shifting everything. Validated on the AICState build list: 55 of 60 frames exact, including every function already at 100%. A frame that is too small is strong evidence of a missing local - this is what found the two locals `renderDebugDataAiInfo` was missing. Warns instead of guessing when depth tracking cannot be trusted (indirect call, unreached block, conflicting join). |
| `structural_diff.py [NAME] [--all] [--score]` | Scores a function by **structure** instead of match percentage, in three tiers: `kind` (bare mnemonic sequence, every operand stripped), `shape` (operands with registers and constants anonymised) and `skel` (only register NAMES anonymised) and `raw` (reccmp). It also reports WHERE each kind of difference starts: when the first register difference sits at or after the first structural one, the register names are an effect of that mix defect and will follow once it is fixed, and a substitution set that closes into a cycle (`eax -> edx -> ecx -> eax`) is the signature - the allocation is right and the scratch registers were handed out in a different order. It **detects hoisted duplicates**: when MSVC lifts an expression out of both arms of an `if`/`else` and the original did not, the mix delta reads as one missing copy of each mnemonic in the run (`add -1, mov -1, push -1`), which looks like three unrelated missing instructions and is really one missing duplicate of `mov reg, [reg + G]; add reg, 1; push reg`. Counting occurrences with registers anonymised names it outright and says which way to fix it - that signal was worth 67.5% -> 83.6% on `renderDebugDataAiInfo`. It fires on 4 of 60 AICState functions and is silent once fixed. `delta` counts the per-mnemonic mismatches, so it names defects rather than giving a ratio - "we emit two `xor` the original does not". `--all` ranks the build list into three verdicts: `mix` (wrong instruction mix, where source work pays), `order` (right mix, wrong order - statement order, which is what took the sixteen `setAICParameters_NN` to 100%) and `allocation` (same instructions in the same order; the gap is register naming, so leave it alone). Use it before picking a target: the percentage is dominated by allocation and can rank a structurally wrong function above a structurally perfect one. |
| `block_order.py [NAME...] [--min N] [--max-raw R] [--all]` | Lists the functions whose reccmp diff has a block that both sides contain but at different places - a block-*order* difference - as opposed to register or slot differences, which align in place and drop out. Both sides are reduced with registers, branch displacements and stack offsets folded, aligned, and every unaligned original run is matched against the unaligned runs of ours elsewhere; a common run of at least N instructions (default 4) that is not only push/pop/jmp is reported with its original address and our address and source line. Runs over every non-100 function in a few seconds. What decides block order, and the source forms that move a block, are in `tools/compiler-internals/msvc-backend.md`, "Block layout". It reads `diff.json`, so a block the original keeps past our function's length is missed, and a moved run inside repeated code (switch arms with the same tail) can be pairing noise: read the diff before acting. |
| `regmatch.py` | What is left of every game function reccmp scores below 100 once registers are ignored. Register assignment moves with the 64-bucket symbol binning and other compiler entropy, so a function that differs only there counts as matched. Per function: lines still differing with register names folded (`reg`), with registers and stack offsets folded (`reg+slot`), reccmp's raw score, and `(order only)` when the remaining lines are the same instructions in another order. `reg` 0 is recorded in the status file as `100.0% | Matches with registers ignored (...)`. The fold replaces every register by one token, so it also hides base/index order (`[a + b]` against `[b + a]`); it reads `diff.json`, like `block_order.py`. Run from the worktree root after a build. |
| `diff_slots.py NAME` | Every `[esp + N]` slot with its access count on each side, and the slots only we use. Run after `diff_triage.py` reports `FRAME`. |
| `slotpair.py FILE.cpp` | The original-to-ours stack-slot permutation, for when `diff_slots.py` shows the same slot *count* on both sides but a different access count per slot - the locals are then right and only their order is wrong. Tracking `esp` from the entry drifts wherever a `__stdcall` or `__thiscall` callee pops its arguments; this instead uses the fact that at an aligned `-`/`+` pair the depth is equal on both sides, so the difference of the two `[esp + N]` displacements is the difference of the slot offsets. `+4` on one pair and `-4` on another is two adjacent slots exchanged. A displacement only names a slot relative to a depth, so one displacement can appear in two pairs with different deltas; each is correct at its own site. Fix a tie with `perm_decls.py` - and note that the colorer sorts by reference weight per byte and leaves only *ties* to declaration order, so where the weights differ no permutation will move those slots (`applyAIV` is the negative case: slots permuted by +-4 and +-8, thirteen variants all tie-or-worse). |
| `diff_jcc.py [NAME]` | Comparisons whose operator is one strictness step off the original (`jl`/`jle`, `jg`/`jge`, `ja`/`jae`) or whose `cmp` operands are the other way round, with context. |
| `diff_types.py [--run] [NAME]` | The non-comparison counterpart of `diff_jcc.py`: `movsx` against `movzx` for the same field (its signedness is wrong in the generated header), `add` against `sub` with the same magnitude (a sign error in a formula - how `2400/n + 40` was caught being `- 40`). It pairs only equal-length runs inside one reccmp block, so it stays quiet once the streams drift: it reports nothing across the 101 functions of `Game::GameStateStructures` and fires on both bugs when they are reintroduced. |
| `diff_anchor.py [--run] [NAME]` | Functions whose struct/loop base anchor differs from the original's (`lea esi, [ecx + 0x367e4]` against a different constant). Every displacement in the function then differs while the opcodes still line up, which reads as allocator noise - it is the whole gap between 83.7% and 61.7% on `processFoodConsumption`. The delta is the distance between the two fields MSVC chose; the decompilation names the original's as the pointer it starts the loop with. |
| `diff_lea.py [--run] [NAME]` | `lea reg, [a + b]` on our side where the original has the destructive `add a, b`: `field = snapshotLocal + delta` has to keep the snapshot, `field = field + delta` updates the cached read in place. Drop the local when nothing between the read and the use writes the field - that was `updatePopularity`'s last 6.1%. `RLEA` is the reverse, a local the original keeps and we do not. |
| `diff_signed.py [NAME-SUBSTRING]` | Comparisons the original makes signed and we make unsigned (or the reverse): `jg/jge/jl/jle` against our `ja/jae/jb/jbe` over the same `cmp`. Fix it by comparing through `(int)` in the source, not by editing the generated header, and re-run the tool to confirm - one instruction barely moves the percentage. |
| `quick_diff.py FILE.cpp... [-q] [-s] [-d] [-r] [-l] [--structural] [--name FUNCTION] [--runs N \| --sbs [A-B]]` | Compile one file with `/FA` and diff it against the original function disassembled straight from `_original/` - about 6 seconds, no link and no reccmp, so a dozen source variants can be tried in the time of one build. Handles free functions (the mangled scope is the innermost namespace), x87 operand spellings (`fmulp ST(2), ST(0)` vs `fmulp st(2)`, `__real@` constants) and indexed local-array slots (`_arr$[esp+edi*8+112]`); before those three fixes every floating-point instruction and every local-array element access on our side mismatched and `structural_diff.py` reported duplicates that did not exist. Shows the whole original function, which reccmp's diff does not when ours is shorter. A triage loop: confirm a 1.0 with `reccmp_report.py --run`, and do not trust a *rise* of its ratio below about 0.6 - on a badly matching function difflib rewards a different alignment, and one such "gain" was a 10-point loss in reccmp. On a large function whose blocks are still out of order, `-r` diffs with every register replaced by `R` (and prints that ratio as `reg`), `-l` tags each of our lines with its source line, `--runs N` lists only the mismatching runs of at least N instructions with the source lines they cover - the work list for a 3000-instruction function - and `--sbs A-B` prints the two streams side by side for original instructions A..B. `--structural` adds `structural_diff.py`'s `kind`/`shape`/`delta` for the same compile, lists the mismatched mnemonics (`add 12/13` is original/ours), and prints the diff on register- and constant-anonymised lines; unlike `structural_diff.py` it takes any file, not only the build list. |
| `quick_gl.py FILE.cpp [CALLEE.cpp...] [-q] [-s]` | `quick_diff.py` for a file in `cmake/compiler-flags-gl.txt`: compiles it with `/GL` and LTCG-links it into a throw-away DLL with the `/GL` objects of the callees it calls through `X_Func::` (found in the build list and the GL list), then diffs the function against the original. quick_diff strips `/GL`, so it cannot show an `ecx`/`edx` kept across a call; this does, in about 6 seconds. Needs a full build first (for the callee objects) and the callees' resolvers enabled (`enable_local_functions.py`). `aiFindBuildingToAttack` reads 0.7027 in quick_diff and 1.0000 here, as in reccmp. |
| `switch_order.py FILE.cpp [--apply [LINE...] \| --tables \| --order LINE V,...]` | Put every switch's case bodies in the order the original compiled them. MSVC emits case bodies in source order, so sorting the original's jump-table targets by address recovers the source order, while Ghidra prints the cases sorted by value. Decodes each `jmp [r*4 + T]` (including the byte-indexed two-level form), matches it to a source switch by case values and body count (so a switch written twice gets one table each), and reorders. Cases that fall through into the next move as one unit, so a reorder cannot change behaviour; a case counts as ending in a jump only if its last *top-level* statement is one - `if (x) { ...; break; }` still falls through. On its own this took `renderGmOverlayBuilding` 37% -> 60%. `--tables` prints the decoded tables; `--order` reorders by hand. |
| `flip_branches.py FILE.cpp [--find] [--apply LINES\|found] [--out F] [--chains]` | Swap if/else arms into the original's layout: `if (A op B) {X} else {Y}` -> `if (A !op B) {Y} else {X}`. MSVC makes the *then* arm the fall-through, Ghidra prints the jump target first, so a decompiled `if ((x & m) == 0) {A} else {B}` was usually `!= 0` with the arms the other way round - flipping every mask test in `renderMap` was worth 4 points. `--find` compiles the file, pairs basic blocks by register-canonical content (the branch itself left out, since a flipped one ends in the inverted jump) and marks each branch whose fall-through and target are exchanged against the original; `--apply found` flips those. Plain `x == 0` tests paid 14 times in 17, so measure: `--out` writes a variant for `quick_styles.py`. `--chains` also offers the head of an else-if chain (`if (!C) { if (D) ... } else {A}`). |
| `orig_emulate.py 0xADDR --this-size N [--arg V] [--dump OFF:COUNT[:i\|h\|b]]` | Run an original function under unicorn on a zeroed `this` and print what it wrote - for table-filling functions, where a match percentage says nothing about whether a rewrite computes the same values. Self-contained code only (no imports, globals as stored in the file); importable as a library. Needs `pip install unicorn`. |
| `push_pattern.py FILE.cpp...` | Per call, the argument-push run as `pushes/interleaved` for both sides. A neat run (`0` interleaved) means every argument was already in a register or slot, i.e. the source had a **local**; a mixed run is what writing the expression inline at the call produces. A starred row is a call where the two sides disagree - add the local, or drop it, accordingly. Counts only calls whose set-up it can see, so a differing call *total* means our source has an extra call (a duplicated block), not that the tool failed. |
| `perm_decls.py FILE FIRST LAST` | Permute one short run of declarations and keep the order that matches best, scored by `quick_diff.py -s`. Declaration order does **not** decide stack slots - the colorer sorts by reference weight per byte and leaves only *ties* to the order the symbols arrive in, so this pays exactly when two locals of equal weight are declared the wrong way round (`assignSelectionToKey` 95.9% -> 100% from one swapped line) and does nothing otherwise. Run `slot_weight.py` first to see whether the weights tie at all. For initialised declarations the order does decide which *register* each one gets, which is a separate effect worth permuting for. |
| `reorder_search.py FILE NAME [--pairs] [--dry]` | Hill-climb the match % by reordering independent statements: permute runs of >=3 by default, or swap every adjacent independent pair with `--pairs`. Builds once per move and reverts anything that does not improve. |
| `quick_reorder.py FILE START END [START END ...] [-s]` | The same hill-climb scored by `quick_diff.py` instead of a build, so a trial takes seconds: every statement of each named block (from the line containing START up to the line containing END) is tried at every other position, and only strict ratio gains are kept. With `-s` stack offsets count, which makes **declaration order** visible - it took `AICState::selectAttackTarget` 68.8% -> 100% and `smallestTribeOfUnitType` 57% -> 96% with two or three moves each. It does not check data dependencies (a use before a declaration fails to compile and is rejected, a store moved across a read is not), so give it blocks of declarations and pure `return` guards and read `git diff` afterwards. Set `QD_OUT` per run to run several in parallel, and let them finish before a full build (shared PDB, C1033). On a branch whose `quick_diff.py` predates `QD_OUT` support the variable is silently ignored, every run shares one `x.asm`, and each trial that reads another run's listing scores -1 and is rejected - the hill-climb then reports `final == start` having measured nothing. Check that `quick_diff.py` mentions `QD_OUT` before running these in parallel. |

### Choosing what to work on

| Script | Purpose |
|---|---|
| `rank_functions.py [filter] [--top N]` | Rank by source lines x (1 - match), so the big badly-matching functions come first instead of the small ones with a low percentage. |
| `scan_dispatch.py [filter]` | Functions whose dispatch form disagrees with the original (jump table on one side, if/else-if chain on the other), and which way to fix each. |
| `scan_chains.py [filter] [--min N]` | `if/else if` chains comparing one expression against several constants: the candidates to convert when `scan_dispatch.py` says the original has a table we do not. |
| `quick_styles.py FUNC [-s] [--rank exact\|reg\|fine] [--structural] [style...]` | `try_styles.py` scored by `quick_diff.py` instead of a build: about a second per variant against roughly half a minute for an incremental build plus a reccmp run, so a dozen source forms cost less than one build cycle. Same variant directory (`build-RelWithDebInfo/batch/variants/FUNC/*.cpp`), same table, same winner-restore; `-s` keeps `[esp + N]` offsets, for declaration order. It never touches the source list or the DLL, so it leaves no stale `diff.json` behind. The score is difflib's ratio, not the reccmp percentage - rank the forms here, then confirm the winner with `reccmp_report.py --run`, and mind `quick_diff`'s warning about ratio rises below about 0.6. Each row shows three scores - `exact`, `reg` (registers anonymised: the structural part) and `fine` (instructions equal including registers among those `reg` aligned) - and the source as it stands is scored first as `(current)`. On a large function `exact` can fall while reccmp rises, so rank by `reg` or `fine` there. A variant whose code is identical to an earlier row is marked `= row`: that, not a tied score, is the proof that a readability rewrite changed nothing. `--structural` ranks by fewest mismatched mnemonics, then `kind`, then the ratio: on `processPeasantSpawnAndDespawnCycle` the plain ratio preferred the old form (94.2, delta 7) over the committed one (82.9, delta 2), which is the wrong way round once structure is what you are fixing. |
| `make_variants.py FUNC SPEC.py [--keep]` | Write the variants for `quick_styles.py` / `try_styles.py` from a Python file defining `VARIANTS = {name: [(old, new), ...]}`, each applied to the function's current source. A replacement that is not found skips its variant rather than writing one without the change. |
| `unit_variants.py FUNC SPEC.py [-s] [-j N]` | `quick_styles.py` for a function in a visibility unit: writes the variants with `make_variants.py`, compiles each one - and the current source - inside a copy of the function's `function-visibility-units/unit_NNN.cpp`, and diffs the function with `quick_diff.py`, `-j` at a time. A lone compile cannot see that the unit's callees leave a register or a global alone, so it is the wrong yardstick for such a function (`UpdateGranary` keeps a `startResources` value in `ebx` across `computeResourceSumForBuilding` only inside its unit). About a minute per compile for a few hundred functions; the unit has to be in the current build list (`unit_build_list.py`). |
| `try_styles.py FUNC [style...]` | Compile and measure several hand-written variants of one function, restore the winner, print the table. Variants live in `build-RelWithDebInfo/batch/variants/FUNC/*.cpp`. |

### Readability passes

These undo decompiler artefacts. Each measured as code-generation neutral or better where
it was applied, but none is guaranteed to be -- re-measure after running one.

| Script | Purpose |
|---|---|
| `declare_at_use.py [filter]` | Move the leading declaration block down to each variable's first use, and drop declarations that are never used. Only moves one when the first assignment provably dominates every later use. |
| `decast.py [filter]` | Collapse doubled casts, `(int)((int)(x))` -> `(int)(x)`. Skips `(int)((int)X + Y)`, where the inner cast covers one operand and dropping it would move the conversion onto the sum. |
| `dropcast.py [filter] [--apply] [--show]` | Drop the `(int)` casts integral promotion makes redundant: on a short/ushort/char/byte lvalue (a local, a parameter, or a field typed through `this`, a `DAT_X::instance` global or a chain of named fields, read from the generated headers), around a bracketed expression of only int and narrow operands, int literals and `+ - * / %`, and `(uint)` as the whole subscript on a narrow unsigned operand. A pointer field is never narrow, but indexing it gives its element. Code-generation neutral by construction (0 changed instructions over ViewportRenderState); dry run unless `--apply`. Fix a wrong header type first, in its own commit, then run this. |
| `test_dropcast.py` | Cases for `dropcast.py`, including the pointer field an earlier version mistook for its element and the casts that must stay (uint operands, oversized literals, calls, a field name typed differently in two structs, a signed subscript). |
| `deparen.py [filter] [--apply]` | Drop redundant brackets from `if`/`while` conditions using C precedence. Keeps the load-bearing ones (`(a \|\| b) && c`, `(x & 7) == 0`, assignments and comma operators inside conditions). Dry run unless `--apply`. |
| `test_deparen.py` | Precedence tests for `deparen.py`. Run after touching its table: an earlier version silently rewrote `(a != 0 \|\| b != 0) && (x & 0x100) == 0` into a different expression that still compiled. |
| `undiv.py [filter] [--apply]` | Turn MSVC's biased shift for a signed power-of-two division back into a division: `(x + (x >> 0x1f & 7U)) >> 3` -> `x / 8`. Dry run unless `--apply`. Usually a large gain rather than merely neutral: over one namespace it was worth up to 22% on a single function. |
| `test_undiv.py` | Cases for `undiv.py`, including the near-misses it must leave alone: a shift disagreeing with the mask, a mask that is not 2^k - 1, and a bias taken from another variable. |
| `unmod.py [filter] [--apply]` | The same for a signed power-of-two remainder: `v = x & 0x8000000f;` plus the negative-case repair is `v = x % 16`. Forces a signed dividend, because the repair only exists for a signed operand and an unsigned `%` compiles to a bare `and`. |
| `test_unmod.py` | Cases for `unmod.py`: a repair constant that does not complement the mask, a repair applied to another variable, and a bare mask with no repair. |
| `unptr.py [filter] [--apply]` | Replace the decompiler's field-walking pointers (`piVar1 = &x.f; *piVar1 = *piVar1 + 1;`) with the field itself. Only the two-adjacent-line shape, since a pointer freezes the address while the field form re-evaluates the index. Reports which pointers are still in use. |
| `test_unptr.py` | Cases for `unptr.py`, including a pointer declared on the spot (`char* pcVar3 = &...`, whose type prefix must go with it) and the set-up-then-use-later shape it must leave alone. |
| `undirwalk.py [filter] [--apply]` | Turn the two pointers Ghidra walks in lockstep over `clockwiseCardinalTranslationMatrix` and a row of `directionTranslationMatrix` back into `for (int _direction = 0; _direction < 8; ...)`. Derives the direction count and stride from the pointer steps and the absolute end address, and refuses when the row index is reassigned inside the body (that pointer froze the *initial* row) or when either pointer survives the rewrite. |
| `undirwalk4.py [filter] [--apply]` | The four-at-a-time variant of the same neighbour loops, including the ones that already carry the direction index and the set-ups `clang-format` wrapped across lines. Matches either set-up order and guards the row index. |
| `unoffset_matrix.py [filter] [--apply]` | Resolve hand-computed byte offsets into the same matrix, `*(short*)((int)matrix + i * 8 + 0xc)` -> `matrix[i + 1].short_.yOffset`. Code-generation neutral; it only removes magic numbers. |
| `unguarded_do.py [filter] [--apply]` | Collapse `if (cond) { do { ... } while (cond); }` into `while (cond) { ... }`. Usually neutral, but **measure**: where the original really did compile a do-while this has cost up to 22% on one function, so re-run `reccmp_report.py cmp` and revert per file. |
| `docount.py [filter] [--apply]` | Counted `i = 0; do { ... i = i + 1; } while (i < N);` -> `for (int i = 0; i < N; i = i + 1)`. Only when the counter is stepped by the last statement, written nowhere else, and not read after the loop. |
| `early_return.py [filter] [--apply]` | Turn a function whose body is one big `if (bounds guard) { ... } return X;` into `if (!guard) { return X; } ...`. Inverts a top-level `&&` chain of simple comparisons by De Morgan and bails on anything else. Measured code-generation neutral across 20 functions; it is a readability change. |

## Building in parallel (`build_parallel.py`)

Use it wherever `build_quiet.py` is used; it ends with the same `BUILD_OK`/`BUILD_FAIL`
line and the same exit code, because it finishes by calling it. It pays off on a whole-list
build or a wide batch and is pointless for one or two files, where the serial build is
already only as slow as those files.

It is **not** a second build system, and the reason it can be trusted is that it does not
try to be one:

- every object is compiled by the command `build.make` holds for it - the same `cl.exe`,
  the same response-file body expanded from `flags.make`, and the same
  `cmake -E cmake_cl_compile_depends` wrapper, so the `.obj` *and* its `.obj.d` land where
  nmake expects them;
- the precompiled header is built first and on its own, since every other object reads it;
- `build_quiet.py` then runs a normal incremental build, which picks up anything the script
  skipped or could not do (the `.asm`, the link) and has the last word on success.

Two things to keep in mind when touching it:

- **The PDB is shared.** Every object of a target writes one `vcNN.pdb` through `/Fd`, and
  that is only safe because `mspdbsrv.exe` serialises the writers. It is a singleton keyed
  on `_MSPDBSRV_ENDPOINT_`, so all jobs run on this worktree's endpoint from
  `common.build_env` - the same one `build.bat` derives. This is how `cl /MP` works. Giving
  the jobs separate endpoints would make them race on the PDB.
- **Staleness is decided per object** from the source, `flags.make`, the `.pch` and the
  headers recorded in the `.obj.d`, and anything unresolvable counts as out of date. Being
  wrong in that direction only costs a recompile nmake would have skipped; being wrong the
  other way would ship a stale object, which the handover in step 4 is there to catch.

Under wine, set `WINEPREFIX` and put a Windows `cmake.exe` on `WINEPATH` - `cmakew` needs
it to configure, exactly as it does for `build.bat`. The compiler is invoked directly rather
than through `cmd`, so no shell quoting is involved.

## Typical loop

```sh
python build_parallel.py -j 8 && python reccmp_report.py --run save base.json   # baseline
python show_functions.py Map/Units > work.txt                            # edit the bodies in work.txt
python splice_functions.py work.txt
python syntax_check.py Map/Units
python build_parallel.py -j 8 && python reccmp_report.py --run cmp base.json Map/Units
python reccmp_report.py diff someFunction                                # inspect what still differs
python commit_progress_batch.py Map/Units "someFunction=LTCG ecx reuse"
```

## Reading `diff_triage.py`

The two ratios are the quickest way to tell whether more source work can pay:

- `norm` much higher than `raw` - only register and stack-slot *naming* differs.
  The allocator is not reachable from the source; record the reason and move on.
- `norm` still low - real structure or ordering differs; keep looking.
- `FRAME` - one local too many or too few. Chase it with `diff_slots.py`; this has
  been worth 10-30 points (a redundant Ghidra temp, or two copies of a parameter
  where the original introduced fresh locals instead of reassigning it).
- `BYTE` - we have byte-sized stack slots the original does not: every `bool`/`byte`
  local is an `int` in the original.
- `RET` - we inline a cold early-return block the original places out of line.
  Restructure so the cold case is last in the source (`if (ok) { body } else { reset }`
  rather than a guard at the top), which is what makes MSVC outline it.

Confirm a `diff_jcc.py` fix by re-running that tool and checking the pair is gone,
not by the percentage: a single instruction moves the score by ~0.1 and tells you
nothing, while three such fixes in one namespace turned out to be real off-by-one
bugs that Ghidra had decompiled wrongly.

## Notes

- `normalized 100%` means only call-target differences remain. `commit_progress_batch.py`
  records such functions as `100% Reimplemented`.
- A file whose `// FUNCTION:` address has no reccmp entry is reported as `--` / skipped.
  Check the address against `src/precomp/addresses-SHC-3BB0A8C1.hpp`.
- Sources are always written as UTF-8 with LF line endings.
- Every script that runs `cl.exe` sets this worktree's own `_MSPDBSRV_ENDPOINT_`
  (`common.build_env`), the same name `build.bat` derives. `mspdbsrv.exe` is a per-user
  singleton keyed on that endpoint and each worktree carries its own toolchain copy, so a
  shared endpoint makes `cl.exe` talk to the wrong server and fail with
  `fatal error C1090: PDB API call failed`.
- `build_quiet.py` and `syntax_check.py` both retry such a failure twice, because it has two
  causes. A wedged server survives the kill `build.bat` does up front, so the first retry stops
  this worktree's `mspdbsrv.exe` (`common.kill_pdb_server`, never other worktrees'). A wedged
  *endpoint* outlives every `mspdbsrv.exe` using it, so the second retry moves to a fresh name
  (`common.fresh_pdb_endpoint`) rather than retrying into one that will keep failing.
- In `syntax_check.py` a PDB failure is not just a lost run: the fatal line counts as an error
  against whichever file hit it and the rest of the batch still gets checked, so without the
  retries the output looks like a normal error list and hides the real compile errors.
