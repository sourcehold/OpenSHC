# MSVC 14.00 backend notes (`c2.dll`)

Notes on the **compiler** rather than the game: what the bundled optimizer does, how it was read, and how to
observe it. The reimplementation-facing conclusions live in
[IMPLEMENTATION_CHEAT_SHEET.md](../../IMPLEMENTATION_CHEAT_SHEET.md); this file is the evidence behind them and
the starting point for digging further.

Everything here is about `MSVC1400-SP1/VC/bin/c2.dll`, `Microsoft (R) Optimizing Compiler Version
14.00.50727.762` - the toolchain this project builds with, so it is the authority on our codegen rather than a
proxy for it.

For a step-by-step walkthrough of the tooling aimed at a newcomer - what to measure, in what
order, and how to read each report - see [finding-mismatches.md](finding-mismatches.md).

## The spill-cost weight, read directly: it is `1 << loop_depth`

This supersedes the inferred chain in the two sections below, which was wrong at both ends. Read
out of the code rather than reasoned from the names, `Spillcosts` computes its own weight and
never consults the branch-prediction machinery.

### Where the weight comes from

`Spillcosts` opens `sub esp, 0x30` followed by four pushes, so the `[esp+0x28]` that it multiplies
by is a **local** at frame offset 0x18, not an incoming argument - the first thing that ruled out
the idea that a weight is handed in from elsewhere. It is written at five sites, all inside this
block:

```
0x10b1066a  cmp  dword ptr [_PogoFlag], 2
0x10b10671  jne  0x10b106d9                  ; no profile
            ; profile path: esi:edi = total count, [ebx+0x190] = this block's 64-bit count
            ;   total == 0            -> weight = 1
            ;   count <= 0            -> weight = 1
            ;   otherwise             -> weight = count * 0x2710 / total + 1
            ;                            (0x2710 = 10000, two 64-bit helper calls)
0x10b106d9  mov  cl, byte ptr [ebx + 0x17e]
0x10b106df  mov  eax, 1
0x10b106e4  shl  eax, cl                     ; weight = 1 << [ebx+0x17e]
0x10b106e6  mov  dword ptr [esp + 0x28], eax
```

So:

* **without a profile** - every build here - `weight = 1 << depth`, where depth is the `word` at
  `+0x17e` of the block record;
* **with `_PogoFlag == 2`** the weight is the block's share of the total execution count scaled by
  10000, plus one.

`+0x17e` is a **loop nesting depth**. Every write to it comes from loop machinery -
`@HoistOutOfLoop@16`, `@LpCanonicalizeLoops@4`, `@LgFindExitBlocks1@12`, `@LurNewBlock@12`,
`@FPHoistOutOfLoop@20` - and the block creators zero it or copy it from a parent:
`@FgSplitBlock@12`, `@FgInsertAirlockBlock@16`, `@PtInlDupInlineeBlock@8`, `@PogoOptNewBlock@4`.

### So the full key is

```
key(+0x0c) = sum over regions where the value IS referenced     ( refs * count * 2^depth )
           - sum over regions where it is live but UNREFERENCED (        count * 2^depth )
```

with `2^depth` replaced by the scaled profile share under PGO.

### The weight formula, verified by measurement

The `1 << depth` reading above was tested on `addUnitToSmallestBehaviourTypeTribe` rather than left
as a reading of the instructions, and it holds quantitatively.

**The spilled values are the lowest-keyed ones.** `reg_scores.py --find smallestSize` locates the
function at invocation #371 and gives its `+0x0c` keys:

```
aicIndex +87   slot +79   firstSlot +71   groupsCount +40   aiType +32
playerID +30   selectedTribeID +28   this +23   selectedSlot +14   smallestSize +2
```

`slot_map.py` independently reports exactly two values in stack slots - `_smallestSize$` and
`_selectedSlot$` - and those are precisely the two lowest keys, **+2** and **+14**. Two tools, one
reading the compiler's own records through a debugger and one inferring the frame from the
original's disassembly, agreeing without being fitted to each other.

**Removing one in-loop reference costs exactly one `count * weight` term.** Rewriting the loop
from a bound to a counter,

```cpp
for (int slot = firstSlot; slot < firstSlot + groupsCount; slot++)      // bound in the condition
for (int slot = firstSlot, remaining = groupsCount; remaining > 0; slot++, remaining--)
```

takes the `firstSlot + groupsCount` expression out of the loop condition, so `firstSlot` and `slot`
each lose one depth-1 reference. Measured:

| candidate | bound form | counter form | change |
| --- | --- | --- | --- |
| `firstSlot` | +71 | +57 | **-14** |
| `slot` | +79 | +65 | **-14** |
| `groupsCount` | +40 | +52 | +12 |
| `smallestSize` | +2 | -1 | -3 |
| `aicIndex`, `aiType`, `this` | +87, +32, +23 | unchanged | 0 |

Two independent values each lose **exactly 14** for losing one reference in the same loop - the
same `count * weight` term, as the formula requires - while every candidate the edit does not touch
moves not at all. `groupsCount` gains because the counter form gives it a new reference in the loop
initialiser.

**But the lever does not fix the function.** The point of the rewrite was that a counter is
referenced every iteration where a bound merely lives across the body, so its key should rise
enough to win a register and drop the frame from 12 to the original's 8. It does not: the frame
stays at `+4`, and the instruction mix gets much worse - delta 10 to 22, `kind` 0.893 to 0.846,
quick_diff 0.6803 to 0.6179 - because the counter form emits a decrement the original does not
have. The original keeps a genuine bound in `edx`; the counter shape is simply not what it
compiled.

So the formula is now verified and usable for *predicting* which value is at risk of spilling, and
the measurement confirms the mechanism. What it does not provide is a way to rescue a particular
value here: the only moves available change the instruction stream more than they change the
ranking. Treat it as a diagnostic - "this value will spill because its key is lowest, and here is
the term responsible" - rather than as a fix.

### What the Bp heuristics actually feed

Not this. `@BpBlockProbabilities@4` has exactly one caller,
`@BpComputeFlowgraphProbabilities@4`, and that has exactly two:
`@PtInlFindInitialPartialInlineeAux@12` and `@PtInlComputeBenefit@4`. `@FgWeightFlowGraph@4`'s
five callers are `@DoInline@24`, `@PtInlCollectBUInfo@12`, `@LiListFunction@4`,
`@X87MapGFxToSTx@4` and `@PogoFgCreateScaledZeroCounts@20`.

The static branch-prediction suite is an **inliner** input - it estimates how much a partial
inline is worth - plus an x87 mapping use and a profile path. It does not reach register
allocation, and `Spillcosts` does not call any of it.

That is the whole reason the guard-inversion test came out flat: inverting
`if (aiType == AITA_NULL) return 0;` changes which arm is predicted taken, but it does not change
any block's **loop depth**, so no weight moves, so no key moves, so the allocation is untouched -
which is exactly what was measured, with the register substitution profile identical in kind and
count. It also explains, in passing, why `#pragma inline_depth(1)` perturbed codegen in the
earlier pragma sweeps while the branch-shape rewrites did not: inlining is the consumer of that
chain.

### The lever this does give

Loop depth, and it is predictive. A reference inside a loop at depth *d* contributes `2^d` to its
value's key; the same reference outside contributes 1. A value that is live across a loop without
being referenced in it is charged `2^d` per such region. So moving a reference into or out of a
loop changes that value's allocation priority by a factor of two per level, in a direction the
formula states in advance - which is a much sharper instrument than the branch-shape rewrites
tried above, and the one to reach for when a value is enregistered on one side and spilled on the
other.

Worth noting what this predicts about the functions in this file: `playerID` in
`aiGiveRaidInstructions` keys at **-147** because it is live across a depth-1 loop while being
referenced almost entirely outside it, so it collects the `count * 2` penalty repeatedly - and
`slot_map.py` independently shows it in a stack slot. The model and the observation agree without
being fitted to each other.

## Superseded: static branch prediction feeds register allocation (it does not)

`Spillcosts` keys on `refs * count * weight`, and `weight` is a block frequency. Following where
that comes from leads to the one lever found so far that the source actually controls.

Block weights come from `@FgWeightFlowGraph@4` / `@FgWeightGraph@12`, which consume edge
probabilities from `@BpBlockProbabilities@4`. With a profile loaded that is
`@BpComputeFlowgraphPogoProbabilities@4`; without one it is `@BpComputeFlowgraphProbabilities@4`,
which combines a suite of static heuristics - the classic Ball-Larus set, each one named:

```
@BpLoopBranchHeuristic@12   @BpReturnHeuristic@12     @BpCallHeuristic@12
@BpPointerHeuristic@12      @BpOpcodeHeuristic@12     @BpGuardHeuristic@12
@BpLoopExitHeuristic@12     @BpLoopHeaderHeuristic@12 @BpCmpHeuristicTemplate@8
```

So the chain is

```
branch shape -> Bp*Heuristic -> BpBlockProbabilities -> FgWeightFlowGraph -> block weight
             -> Spillcosts key -> InsertInList order -> ChoosePhysReg
```

and **which arm of a branch you write first can change the register allocation**.

### Two of them decoded

Each heuristic returns three values - `-1`, `0` or `+1` - built with the `sbb eax, eax` and
`lea ecx, [ecx + ecx - 1]` idioms, where `-1` means "this heuristic does not apply".

`BpReturnHeuristic` at `0x10c72f00` walks each successor to its terminating instruction, chasing
up to five links through `+0xc`, and tests the tuple opcode at `+8` against **`0x10` and `0x19`**,
the two return forms:

* both successors return, or neither does - `cmp esi, eax; jne` falls through to
  `or eax, 0xffffffff` - the heuristic **abstains**
* exactly one returns - the **non-returning** arm is predicted taken

`BpCallHeuristic` at `0x10c73030` is the same shape against opcode **`0x0f`**, a call: scan each
successor's instruction list, and if exactly one arm contains a call, the arm **without** the call
is predicted taken. (The opcode numbers are inferred from the function names plus the surrounding
code, not from a typed enum; the control flow is read directly.)

### Why this is the useful one

It is predictive rather than trial-and-error. A branch only has its probability - and therefore
its block weight, and therefore its contribution to every candidate's spill cost - decided by arm
order **when the heuristic discriminates**, which is when exactly one arm returns or exactly one
arm calls. Otherwise the heuristic abstains and arm order is free.

That retro-explains both results this file already records, which is the reason to trust it:

* `aiGiveRaidInstructions` gained **56.8% -> 60.3%** from swapping the arms of its final
  `if`/`else`. Swapping changed which arm is the fallthrough, and with it the predicted
  probabilities feeding the weights.
* `playNervous2BikFromPlayer` was **byte-identical** across four source forms, including
  early-return against guarded-call. Under this model that is expected: both forms leave both
  arms reaching a return, so `BpReturnHeuristic` abstains either way and nothing downstream
  moves.

### How to use it

When a function is structurally correct but its registers or frame differ, look for branches where
exactly one arm returns or exactly one arm calls, and check our arm order against the original's.
`structural_diff.py` already reports polarity flips; this says which of them are worth acting on -
a flip on a branch where the heuristics abstain is cosmetic, a flip on a discriminating branch
moves the block weights and can move the allocation.

Still unread, in rough order of likely value: `@BpGuardHeuristic@12` (guard clauses, which the AI
code is full of), `@BpLoopExitHeuristic@12` and `@BpLoopBranchHeuristic@12` (the loop-carried
values that several of these functions spill), and `@BpOpcodeHeuristic@12` with
`@BpCmpHeuristicTemplate@8`, which would say whether the *comparison operator* itself shifts a
probability - that would make `!= 0` against `> 0` a codegen-relevant choice rather than a
stylistic one.

### Correction: tested, and it is not a usable lever

The section above was written before the lever was tested. Two things it claimed are wrong, and
the practical conclusion does not survive.

**`BpGuardHeuristic` is inert.** Decoding `0x10c72e70` shows every path, including the one that
reaches the computation at `0x10c72edb`, falling through to

```
0x10c72eec  or   eax, 0xffffffff
0x10c72ef1  ret  4
```

`or eax, -1` discards whatever was computed, so the function **always returns -1**, which is the
abstain value. The guard heuristic never contributes in this build - the opposite of the
prediction above that it would be the most valuable one to read next. Whether that is deliberate
neutering or a discarded result, the behaviour is the same.

**The retro-explanation of `aiGiveRaidInstructions` was wrong.** Its winning branch is
`if (canNavigate(...)) commandUnitsToLocation(...) else sendUnitsToCampfire(...)`. Both arms
contain a call, so `BpCallHeuristic` abstains; neither arm returns, so `BpReturnHeuristic`
abstains. Both heuristics abstain on the one branch whose arm order was worth 3.5 points, so that
gain was plain instruction ordering and had nothing to do with block weights. Fitting it to this
model was wishful.

**The direct test shows no effect on allocation.** `addUnitToSmallestBehaviourTypeTribe` opens
with `if (aiType == AITA_NULL) return 0;` followed by the body - a branch where
`BpReturnHeuristic` genuinely discriminates, one arm being a return block and the other the rest
of the function. Rewriting it as `if (aiType != AITA_NULL) { body } return 0;` is semantically
identical and flips which arm the heuristic predicts taken. Measured:

| | instructions | `kind` | mix delta | quick_diff | frame | register substitutions |
| --- | --- | --- | --- | --- | --- | --- |
| baseline | 122 | 0.893 | 10 | 0.6803 | +4 | 27 |
| inverted guard | 123 | 0.849 | 11 | 0.5878 | +4 | 29 |

The code changed - one extra jump and a different block layout - but the **register allocation did
not move at all**. The substitution profile is identical in kind and count: `eax -> edi` 8 times,
`ecx -> edi` 5, `edi -> edx` 4, `eax -> edx` 3, `edi -> ecx` 1, `ebp -> edi` 1 in both, with the
totals differing only by the two added instructions. The frame stayed at `+4`.

So what survives is only what was read directly off the code: the call chain from the `Bp*`
heuristics through `BpBlockProbabilities` and `FgWeightFlowGraph` into the weight that
`Spillcosts` multiplies, and the decoded behaviour of `BpReturnHeuristic` and `BpCallHeuristic`.
What does **not** survive is the claim that this gives the source a handle on allocation. On the
one function where the construction could be made cleanly, flipping a discriminating branch moved
the block structure and left every register where it was.

Possible reasons, none of them established: the weight change may be too small to reorder any
candidate given the margins seen in the `+0x0c` keys (`tile` 212 against the next at 148); the two
source forms may present the same successor shapes to the heuristic despite looking different;
or the probability-to-weight step may compress differences more than the chain suggests. Settling
it would mean reading `FgWeightFlowGraph` and `BpBlockProbabilities` rather than inferring from
the ends of the chain, and measuring the weights directly under the debugger the way `Spillcosts`
was measured - which is the next thing to do before anyone trusts this path again.

## The PGO flag: three gated behaviours, and the phase order

The global at `0x10d0ffdc` that an earlier section could only describe as "a mode flag, read in
about 400 places, set at invocation level" is **`_PogoFlag`**, the per-function copy of
**`_PogoMasterFlag`** at `0x10d44b4c`. Pogo is Microsoft's internal name for PGO, and the flag
gates three separate behaviours that between them cover both the allocation and the scheduling
walls this file keeps running into:

| value | what changes |
| --- | --- |
| 0 (our builds) | full tail merging; `Spillcosts` penalty is `count * weight` |
| 1 (instrument) | `FgTryTailMerge` returns immediately - **no tail merging at all** |
| 2 (optimise) | `Spillcosts` penalty is just `weight`; `PogoOptCodeMotion` runs as an extra pass |

`FgTryTailMerge` at `0x10b2e1b0` opens with `if (_PogoFlag != 1)` wrapping its entire body, which
makes sense - merging blocks would corrupt the profile counters being collected. That is the pass
that merges the duplicate `aiGiveRaidInstructions` is missing.

**The phase order**, from the twelve `dop2_*` entry points in address order:

```
GetInitialTuples -> InitialOptsAndSetup -> PreLowerGlobalOpts -> Codegen ->
PostLowerPreRegAllocGlobalOpts -> GlobalRegAlloc -> CodegenUpdate ->
PostCodegenFlowOpts -> CodegenFinish -> FinalFlowOpts -> PreEncode -> EncodeAndRelated
```

`GlobalRegAlloc` is phase 6 and `FinalFlowOpts` is phase 10, and `dop2_FinalFlowOpts` is where
`FgDoLateFlowOpts`, `FgCodeMotion` and - only when `_PogoFlag == 2` - `PogoOptCodeMotion` are
called. So **tail merging and code motion run after register allocation**, which independently
confirms the claim made earlier in this file: two arms whose instructions are identical except
for their registers are not mergeable, so the allocation can be what preserves a duplicate.
`FgCodeMotion` is also the pass that sinks a load past a branch, which is what no source form of
`playNervous2BikFromPlayer` could prevent.

### Forcing the flag: a real lever, but not the explanation

`pogo_probe.py` compiles one file twice, the second time with `_PogoFlag` forced across
`Spillcosts` only - an entry breakpoint sets it and the `ret` at `0x10b1153f` restores it - so the
allocation penalty changes while the profile-dependent passes never see a value the build was not
configured for. It does change allocation, measurably, on
`addUnitToSmallestBehaviourTypeTribe`:

| | frame | distinct callee-saved | instructions | `kind` vs original | mix delta |
| --- | --- | --- | --- | --- | --- |
| original | **8** | **4** | **122** | - | - |
| baseline | 12 | 3 | 122 | **0.893** | **10** |
| `_PogoFlag=2` | **8** | **4** | 115 | 0.624 | 15 |

The smaller penalty does exactly what the formula predicts - the frame drops from 12 to the
original's 8 and one more value is enregistered, which is the direction every register-pressure
difference in this namespace pointed. But the overall match gets **worse**, because other `== 2`
paths activate and strip seven instructions. On `aiGiveRaidInstructions` it moves the two
contested values from `ebx`/`ebp` - the original's pair, merely swapped - to `esi`/`edi`, which is
further away.

So the spill-penalty term is a confirmed lever on allocation and on frame size, and it is not the
explanation for the gap; the original was not simply built in this mode. It is worth re-testing
per function when a frame comes out too large, since that is the one symptom it reliably fixes.

A warning from getting this wrong once: the first attempt put the restore breakpoint on the last
*byte* of `Spillcosts` rather than on its `ret`, so it never fired, the flag stayed 2 into the
profile-dependent passes, and the compile died on a null dereference in `FgFindDominatorsGraph`.
Bracket on a real instruction address, and keep a second restore at the next phase entry.

### Reading the symbol table without Ghidra

`pdbnames.py` recovers 9687 public symbols from `c2.pdb` by scanning for `S_PUB32` records
(`u16 reclen | u16 0x110e | u32 flags | u32 offset | u16 segment | name`) and mapping
segment-plus-offset through the PE section table. It is the practical name-to-address route,
because ghidra-mcp's name searches ignore the `program` argument and query whatever program is
current, while only `get_function_by_address` honours it. PDB names are decorated
(`@Spillcosts@12`) where Ghidra shows them stripped; every address agrees.

Pass names worth knowing, all from that map:

| area | symbols |
| --- | --- |
| tail merge / cross jump | `@FgTryTailMerge@16`, `@FgDoCommonTailMerge@20`, `@FgTailMergeWithoutCheck@8`, `@FgCrossJumpRemove@4`, `@PpSsaMdSubstPreventsTailMerge@8` |
| code motion and sinking | `@FgCodeMotion@4`, `@FgChangeSink@12`, `@GoptInvariantCodeMotion@12`, `@GoptCodeMotionBlock@12` |
| scheduling | `@Schedule@8`, `@SchNeedSchedule@8`, `@SchSchedGraph@4`, `@SchmdBlockNeedPreSchedule@8`, `_preSched` |
| profile-driven | `@PogoOptCodeMotion@*`, `@PogoCreateFinalOrder@4`, `@PogoDecorateFG@4`, `@BpComputeFlowgraphPogoProbabilities@4` |

`SchNeedSchedule` turns out to be a weak lever - it schedules any block with more than one real
instruction, gated only on `_preSched` for the pre-pass - but `@PogoCreateFinalOrder@4` shows that
final block order is profile-driven in PGO builds, which is a scheduling difference no source
change can reach.

## Compiler switches: none brings the code closer, and there is no processor switch

Measured with `QD_NOPCH=1 QD_FLAGS=<switch> quick_diff.py FILE -q` over 45 standalone functions below 100 and
40 at 100 (`QD_NOPCH` matters: with the precompiled header in use the compiler ignores optimisation switches
that differ from the header's, warning C4653, and every row comes out equal to the build).

* **No processor tuning exists in this compiler.** `/G5`, `/G6`, `/G7`, `/GB` and `/favor` are rejected as
  unknown options (D9002) by cl 14.00; it has one built-in "blended" model. That model is what the original
  shows: `add r, 1` / `sub r, 1` in place of `inc` / `dec`, and a scheduler with a 10-cycle `imul`. The
  Pentium 4 on the box is a hardware requirement, not a build setting.
* **`/arch:SSE`, `/arch:SSE2`:** accepted, 7 functions worse, none better. The original contains no SSE
  instruction at all.
* **`/O1`, `/Os`:** 83 of 84 worse (average of the 100% group 0.99 -> 0.53). **`/Oy-`:** 78 worse.
* **`/Ot`, `/Ox`, `/Ob2`, `/GF`, `/Gy`, `/GA`, `/GR-`, `/fp:fast`, `/fp:strict`:** no function changes (they
  are implied by `/O2`, or these functions have nothing they act on; `/Ob2` only differs where a callee's body
  is visible, which is the unit question, not a per-file one).
* **`/Oi-`:** 10 worse (the inline `memcpy` / `strlen` forms are the original's), 1 marginally better.
  **`/GS-`:** 5 worse (the original has the security cookie). **`/Ob0`:** 1 worse. **`/QIfist`:** 2 worse, 1
  marginally better.

So the build's `/O2 /Ob1` with the defaults is the original's setting for everything a per-file switch can
reach; what is left is not a flag.

## The resolver switches change the score but not the code

Both resolver switches are **off** in a fresh checkout - 829 `MACRO_STRUCT_RESOLVER(..., false, ...)`
in `src/OpenSHC/Globals` and every `MACRO_FUNCTION_RESOLVER` in the `.func.hpp` files - and every
measurement in this file was taken that way until it was checked. Turning both on
(`tools/reimplementation-control/enable_reimplemented_data.py` and
`tools/reimplementation-helper/batch/enable_local_functions.py`) moves the reccmp percentage a long
way:

| function | resolvers off | resolvers on |
| --- | --- | --- |
| `computeAttackPossibilities` | 72.4 | **89.7** |
| `recruitHarrassingSiegeEngines` | 65.9 | **73.2** |
| `playNervous2BikFromPlayer` | 64.0 | **76.0** |
| `decideOnTribeAttackLocation` | 64.4 | **68.8** |
| `renderDebugDataAiInfo` | 95.4 | **99.0** |
| `updateAIPlayerState` | 78.6 | **81.7** |
| `aiShouldAttackOrWaitForTeamCoordination` | 80.2 | **83.2** |
| `aiRecruitUnits` | 48.0 | **50.0** |

The whole build list averages **94.20 over 60** functions with them on. So any percentage quoted
from a default checkout is understated, sometimes by seventeen points, and a figure is only
comparable to another taken in the same configuration.

**But the structural measures do not move at all.** With the resolvers on, `slot_map.py`,
`structural_diff.py` and `quick_diff.py` return byte-identical results -
`addUnitToSmallestBehaviourTypeTribe` still reports frame `+4`, `kind` 0.893 and mix delta 10, and
the quick_diff ratios stay at 0.8000, 0.6803 and 0.7284 to four decimals. The reason is that a
resolver changes an *operand*, not an instruction: `mov ecx, OFFSET ?instance@...StructResolver@@`
against `mov ecx, 0x2157578` is the same `mov`, and a call through a trampoline is still one
`call`. reccmp scores operands, so it sees the difference; a mnemonic-level or frame-level
comparison does not.

That is a useful division of labour rather than a problem. The structural tools can be run in a
default checkout and trusted, and the resolvers only need flipping when a percentage is about to be
recorded. It also means the conclusions this file draws about frames, instruction mix and register
pressure are unaffected by the switch - they were checked.

### /GL does not transfer to this namespace

`enable_local_functions.py` documents the reason the function resolvers matter beyond runtime:
`/GL` buys nothing while a call still leaves the module, because LTCG cannot see the callee's
register use, and flipping `getSellResourceAmount` took `getSalesPrice` from 68.4% to 100% because
the original keeps `this` in the volatile `edx` across that call. That is exactly the symptom class
behind every register-pressure wall in this file, and no AICState file had ever been given `/GL` -
`cmake/compiler-flags-gl.txt` had 22 entries, none of them AICState.

Adding all sixty, with the function resolvers on, and verifying `/GL` really reached the compile
command (120 of 120 AICState entries carry it; `file_dependent_read_list` in `CMakeLists.txt`
makes cmake reconfigure when that list changes) produced **no gain whatsoever** - every function
identical, and `planToBuyWhenLowOnResourceAndSnoozeBuildings` 0.8 worse.

The likely reason is visible in the call sites: AICState's hot callees -
`checkTribeActivityPercentages`, `selectRandomBuildingIDFromListOfBuildingTypes`, and the
`TribesState`/`UnitsState` methods - are not in the build list at all, so those calls leave the
module whatever the flags say. `getSalesPrice` won because its callee was in the list beside it.
So the lever is real but its precondition is unmet here, and the concrete next step is to bring
those callees into the build list first and only then retest `/GL`.

## Every decoded name, confirmed against c2.pdb

The whole backend model in this file was decoded from unnamed code, so it is worth recording
that it has since been checked against the real symbols. Loading `c2.dll` **with its PDB** into
a Ghidra project confirms every function this file names, and resolves the one naming confusion
it had:

| address | PDB name | what this file decoded it as |
| --- | --- | --- |
| `0x10c07350` | `dop2_GlobalRegAlloc` | the register-allocation driver |
| `0x10b10420` | **`Spillcosts`** | accumulates the `+0x0c` ordering key |
| `0x10b11970` | `InsertInList` | candidate priority list, sorts on `+0x0c` |
| `0x10b119f0` | **`InsertByBenefit`** | the other insert, sorts on `+0x40` |
| `0x10b14b70` | `ChoosePhysReg` | picks the cheapest free register |
| `0x10beaef0` | `ColorStackElements` | the stack-slot colourer |
| `0x10beb760` | `colorElemental` | per-element slot placement |
| `0x10beb730` | **`StkGSBufferLevel`** | the class byte at `+0x18` |

Three of those are worth dwelling on.

**`Spillcosts`** is the function whose tail accumulates `+0x0c`, and the name is the semantic:
the key is a spill cost. A value gains `refs * count * weight` in each region where it is
referenced and is charged `count * weight` for each region it is live across without being
referenced - which is exactly what "what would it cost to spill this" means. The formula was
derived from the arithmetic before the name was known, and they agree.

**`InsertInList` against `InsertByBenefit`** explains the error this file used to contain. The
two are adjacent and nearly identical; the old note said "InsertInList sorts on `+0x40`, the
benefit" when in fact `InsertInList` sorts on `+0x0c` and it is `InsertByBenefit`, 0x80 bytes
later, that sorts on `+0x40`. The names make the distinction explicit, and the candidate list
the harness breakpoints is the former.

**`StkGSBufferLevel`** settles the class byte outright. The `/GS` reading in the section above
was an inference from the arithmetic plus one observed layout; the name says it directly - `Stk`
for stack, `GS` for the buffer security check, `BufferLevel` for the classification. Its
decompilation is also identical to the hand-decode, including `sym+0x63 < 3` for `<= 2`:

```c
char StkGSBufferLevel(sym)            /* sym in EAX */
{
  if (((sym+0x37 & 0x40000) != 0) && (sym+0x63 < 3) && (4 < sym+0x1c))
    return 3;
  return ((sym+0x20 & 0x4000000) != 0) + 1;
}
```

The PDB does **not** apply struct types, so the operands are still raw offsets and the fields of
the symbol record remain unnamed. The function names are what the PDB buys.

**How to query it.** `ghidra-mcp`'s read tools take a `program` argument, so a non-current
program can be queried without disturbing anything:

    get_function_by_address(address="0x10beb730", program="c2.dll")

That matters because `switch_program` reports success but does **not** redirect the query tools -
after switching, `get_metadata` still named the game executable and symbol lookups still missed.
Pass `program` instead of switching, and a shared session's `currentProgram` is never touched.
REA remains the alternative when no PDB is wanted, but it refuses a caller-supplied PDB
companion, which is why it could only ever report `FUN_` names.

## Getting symbols

`c2.dll` references `c2.pdb`, and Microsoft still publishes it:

```
https://msdl.microsoft.com/download/symbols/c2.pdb/8E3C6AD714BE4E55B528B0DBEB3BABD81/c2.pdb
```

(947 KB; the path is `<name>/<GUID><age>/<name>` from the RSDS record in the debug directory.) It is a
publics-only PDB - no line numbers, no locals, no struct layouts - but it names every function, and mangled C++
names carry parameter types for free, e.g.
`?ProcessFunc@CControlGraph@OptDbgNameSpace@@QAEXPAUILivenessCallback@2@@Z`.

Tools that will not accept a caller-supplied PDB can still be used: parse the `S_PUB32` records out of the PDB
(`reclen, rectyp=0x110E, flags, off, seg, name`), map `(seg, off)` through the PE section table, and you have a
name-to-address table to drive an address-based disassembler or a debugger. `c2.dll`'s image base is
`0x10b00000`.

The retail build has **no** internal dump switch - no `-d2*` option strings, no asserts, no trace output. The only
diagnostic strings are the PGO log (`Trace formation`, `Copy Elim`, `HCO Def Push`, `PEEP:`). There is no free
ground truth; it has to be read or traced.

## The backend's own source layout

The fatal-assert path passes `__FILE__`, so the binary leaks 66 source paths. Useful ones:

| area | file |
|---|---|
| stack slot layout | `P2/stack.c` |
| coloring | `P2/color.c` |
| register assignment | `P2/regasg.c` |
| global optimizer | `P2/globopt.c`, `P2/globlopt.c`, `P2/globdf.c` |
| IR | `P2/tuple.c`, `P2/fg.c`, `P2/dag.c` |
| x86 lowering and emission | `P2/x86/lower.c`, `P2/x86/code.c`, `P2/x86/mdlist.c`, `P2/x86/fpreg.c`, `P2/x86/fpo.c` |

An assert also gives a file *and line*, which anchors a function to its source: `ColorStackElements` reports
`P2/stack.c` line 1372.

## Addresses

VAs for an unrebased load at `0x10b00000`:

| symbol | VA |
|---|---|
| `@dop2_GlobalRegAlloc@4` | `0x10c07350` |
| `@dop2_PostLowerPreRegAllocGlobalOpts@4` | `0x10c07350`-adjacent, see PDB |
| `@Color@4` | `0x10b0cf40` |
| `@SsaColor@4` | `0x10be2b30` |
| `@CanColorPseudoreg@12` | `0x10b1b920` |
| `@ColorStackElements@12` | `0x10beaef0` |
| `@StkColorCmp@12` | `0x10bebb30` |
| `@QSortColors@12` | `0x10bebbb0` |
| `@SwapColors@8` | `0x10bebcf0` |
| `@StkColorWeightForEBPAdj@12` | `0x10bec120` |
| `@StkInsertDummyColor@8` | `0x10bec3c0` |
| `@Spillcosts@12` | `0x10b10420` |
| `@SpillOrDefer@12` | `0x10b0d690` |
| `@RegSpill@12` | `0x10bdad70` |
| `@CgAnnotateEdgeWeight@12` | `0x10b061d0` |
| generic bitset iterator (`FUN_10b04fa0`) | `0x10b04fa0` |

## Stack slot assignment - decoded

`ColorStackElements` builds one 28-byte record per stack element, sorts the records with `StkColorCmp`, and hands
out offsets in the sorted order. Record fields in use: `+0x08` the local's size rounded up to 4, `+0x0C` its
accumulated reference weight (accumulated with `+=` when elements merge), `+0x18` a class byte.

```c
// StkColorCmp
if (a->class != b->class)                  // byte at +0x18, unsigned
    return (a->class > b->class) ? (dir ? +1 : -1) : (dir ? -1 : +1);
ka = (a->weight * 1000) / a->size;         // +0x0C scaled, divided by +0x08
kb = (b->weight * 1000) / b->size;
return ka == kb ? 0 : (ka >= kb ? +1 : -1);
```

So for a homogeneous block of same-class scalars the layout is **descending weight per byte**. The direction flag
is a function-level property; `ColorStackElements` walks the sorted elements `0..n` or `n-1..0` accordingly and
passes the same flag to `QSortColors`.

Confirmed on `planToBuyWhenLowOnResourceAndSnoozeBuildings` (fourteen `int allowX = 1;` locals, eleven colored):

| slot | local | refs | declared |
|---|---|---|---|
| -48 | allowBlacksmiths | 5 | 6th |
| -44 | allowTanners | 5 | 7th |
| -40 | allowQuarries | 4 | 8th |
| -36 | allowWoodcutters | 4 | **4th** |
| -32 | allowBakeries | 4 | 9th |
| -28 | allowBreweries | 4 | 10th |
| -24 | allowInns | 4 | 11th |
| -20 | allowWells | 3 | 13th |
| -16 | allowFarms | 3 | **12th** |
| -8 | allowIronMines | 3 | **1st** |
| +8 | allowArmourers | 5 | 1st, on `_playerID$`'s slot |

Monotone in weight, scrambled in declaration order. Two further checks: adding **one** reference to a local
reshuffled the whole table - another local left the stack for a register, a third took a vacated slot - and the
result was again exactly monotone (`5 5 5 4 4 4 4 3 3 3`); and renaming `allowQuarries` to `zzz` and
`allowWoodcutters` to `aaaaaaaaaa`, inverting both alphabetical order and length for an adjacent equal-weight
pair, left the function byte-identical.

The **class byte at `+0x18`** is the primary key, and it is no longer unknown. A twelve-instruction
classifier at `0x10beb730` computes it, and the placement pass at `0x10beb760` inlines the same thing:

```
0x10beb730  test dword ptr [eax + 0x37], 0x40000
0x10beb737  je   0x10beb748
0x10beb739  cmp  dword ptr [eax + 0x63], 2
0x10beb73d  jg   0x10beb748
0x10beb73f  cmp  dword ptr [eax + 0x1c], 4
0x10beb743  jle  0x10beb748
0x10beb745  mov  al, 3
0x10beb747  ret
0x10beb748  test dword ptr [eax + 0x20], 0x4000000
0x10beb74f  setne al
0x10beb752  add  al, 1
0x10beb754  ret
```

that is

```
class(symbol) = 3                                      when (symbol+0x37 & 0x40000)
                                                        and symbol+0x63 <= 2
                                                        and symbol+0x1c  >  4
              = 1 + ((symbol+0x20 & 0x4000000) != 0)   otherwise
```

so the class is **1, 2 or 3**, and the only size-dependent term is `symbol+0x1c > 4`: anything wider
than a dword takes class 3 and sorts as a group apart from the scalars. The byte is written only when
a gate holds -

```
((flags(DAT_10d195cc + 0x44c) & 0x20000) && DAT_10d0d700[0x17]) || (byte(DAT_10d0d700 + 0x2b) & 1)
```

- and otherwise stays 0, so with that feature off every slot shares one class and the key degenerates
to the weight alone.

**What it is.** Read off the arithmetic rather than from a symbol name, this is the `/GS`
buffer-ordering rule: arrays are what can overflow, so they are classed separately and placed nearest
the canary. `renderDebugDataAiInfo` corroborates it - `char text[1000]` sits at `-1004`, above every
int scalar (`-1024` through `-1008`) and immediately below `__$ArrayPad$` at `-4`, which is the layout
that rule produces. The `/GS` reading is an inference from the arithmetic plus that one observation,
not a proven name; the arithmetic itself is read directly off the instructions.

That explains the symptom this entry used to record as unexplained - arrays and address-taken locals
interleaving with scalars for reasons the weight model does not cover - because the class outranks the
weight.

**It does not unblock `planToBuyWhenLowOnResourceAndSnoozeBuildings`**, which is what prompted the
work, and the prediction that it would was wrong. All ten of that function's locals are `int`, so
`symbol+0x1c` is 4 for each, none reaches class 3, and the class is uniform unless the `0x4000000`
flag differs between them. That leaves the weight, where both sides agree, and then declaration
order, which a hill-climb over all fourteen declarations plus three hand-made swaps showed is already
a local optimum. The byte discriminates by width, and that function has nothing but dwords.

Finding this file's functions, since it is not obvious: the four `P2/stack.c` assert sites come from
searching the image for the UTF-16 path and then for pushes of its address. Their line numbers are
1372, 2533, 2534 and 2573, and 1372 is the one already attributed to `ColorStackElements`, which
fixes that function at `0x10beaef0`.

`slot_weight.py` in `../reimplementation-helper/batch/` reports this per function.

## Registers - what is and is not known

**Established.** `.rdata` holds the register names in three parallel 4-byte-stride tables terminated by
`"noreg"`. The table is indexed **backwards from its end**, and the numbering is 1-based in x86 encoding order:

```
eax=1  ecx=2  edx=3  ebx=4  esp=5  ebp=6  esi=7  edi=8      (0 = none)
```

An earlier revision of this file read the table forwards and recorded the reverse (`edi=0 ... eax=7`). That was
wrong; reading `0x10cfc190 - (n-1)*4` reproduces the names above exactly.

**Established.** A set is a 64-bit bitvector with set/clear mask tables indexed by `n & 0x3f`
(`DAT_10cf65e8`/`DAT_10cf67e8`), and the iterator at `0x10b04fa0` takes the lowest set bit, adds the set's base,
and clears the bit - so a set is always walked in ascending order:

```c
for (; (set >> bit & 1) == 0; bit++) {}   // low dword first, then the high one
return set_base + bit + dword_offset;
```

**Not established.** That iterator is *generic*, not a register allocator. Where its use could be observed it was
walking sets of symbols - `ColorStackElements` feeds its result straight into a symbol array as
`DAT_10d0faa4 + n * 4` - and tracing `sellExcessGoods`'s allocation returned members numbered 0 to 40 across 140
distinct set objects, which is a symbol or pseudo-register space rather than the eight GPRs. An earlier claim here
that register choice is "the lowest-numbered free register" was an inference from the name table plus the
ascending-order mechanic, and is retracted.

`Spillcosts` is 854 lines of live-set bitvector manipulation with no cost arithmetic in it, which suggests the
cost model decides *who gets spilled* rather than *which register a winner gets*, but that is also not traced.

### Where registers are actually chosen

Tracing one function's allocation answered this. During `sellExcessGoods` (invocation #613) the colouring entry
points ran as follows - `Color` once, `SsaColor` twice, `ColorStackElements` once, `Spillcosts` six times,
`SpillOrDefer` seven times, and `CanColorPseudoreg` and `RegSpill` not at all. So `@Color@4` is the per-function
register colourer, and bounding it with the next public symbol gives its 29 direct callees, among them:

| callee | VA |
|---|---|
| `@ChoosePhysReg@12` | `0x10b14b70` |
| `@OrderGlobregs@12` | `0x10b11770` |
| `@SubsumeGlobregs@8` | `0x10b0fdb0` |
| `@InsertNewGlobregs@8` | `0x10b133e0` |
| `@UpdateAffectedGlobregs@20` | `0x10b15470` |
| `@HandleCurrUncolorable@8` | `0x10b0d830` |
| `@BetterToDefer@4` | `0x10b19de0` |
| `@InitialSplitPoints@16`, `@InsertSplitPoints@28` | `0x10b0ded0`, `0x10b13460` |

**`@ChoosePhysReg@12` is where a physical register is picked.** Its second argument (`edx`, it is `__fastcall`)
is the **mask of still-available registers**, and watching that mask across calls gives the consumption order
directly. During `sellExcessGoods` it ran 18 times and the mask walked:

```
ffffffff -> fffffffd -> ffffffed -> fffffeed -> fffffeec -> fffffee8
            bit 1       +bit 4      +bit 8      +bit 0      +bit 2
            esi         ebx         (non-GPR)   edi         ebp
```

which is exactly our generated prologue, `push esi; push ebx; push ebp; push edi`. The original consumes the same
four registers in the opposite order, `ebp -> edi -> ebx -> esi`. That difference is now an **observable**, not an
inference: run the trace, read the mask progression, compare with the original's prologue.

`eax` is not the chosen register - it returns pointers or 0 - so the assignment is recorded in a structure rather
than returned.

Internally `ChoosePhysReg` does use `bsf` (lowest set bit) over a mask, at `0x10b14d03` and `0x10b151de`, and the
mask is first narrowed with the same 64-bit set/clear tables (`and`/`or` against `DAT_10cf65e8`/`DAT_10cf67e8`).
So "lowest-numbered free register" holds **within the already-filtered candidate set**, which is why the observed
consumption order (1, 4, 0, 2) is not ascending.

### Which candidate asks first: OrderGlobregs and InsertInList

`@OrderGlobregs@12` (`0x10b11770`, 512 bytes) runs once per function and does **not** sort - it builds an ordered
list by repeated insertion through `@InsertInList@8` (`0x10b11970`), which is 128 bytes and fully readable. In it
`eax` is the candidate being inserted and `edi` the list head, `+0x14`/`+0x18` are next/prev, and there are two
sort keys:

```c
// InsertInList - list kept in descending (key, key2) order
if (new->key  >  p->key)                    insert new before p;   // +0x0c, compared SIGNED
else if (new->key == p->key &&
         new->key2 >= p->key2)              insert new before p;   // +0x44, compared UNSIGNED
else                                        advance to p->next;
```

with an insert-at-front fast path when the new node outranks the head, so among equal keys the newer candidate
goes first. `+0x44` is a small symbol id used only as a tiebreak.

`+0x0c` is **not** the benefit, though an earlier reading of these notes said so. The sibling inserter
`@InsertByBenefit@8` (`0x10b119f0`) orders on `+0x40` and *copies* `+0x0c` from the list neighbour
(`mov ecx,[ecx+0xc]; mov [edx+0xc],ecx`), and `@BetterToDefer@4` sets `+0x0c` to `min(components) - 1`, so
`+0x0c` is a rank derived while ordering. The benefit is **`+0x40`**, which `BetterToDefer` also gates on
(`cmp dword ptr [eax+0x40], 0; jle` - not worth it). Tracing all three fields for `sellExcessGoods`:

| name | `+0x0c` rank | `+0x40` benefit | `+0x44` id |
|---|---|---|---|
| `amount` | +104 | **70** | 111 |
| `variance` | -4 | **22** | 110 |
| `resourceType` | -34 | **20** | 39 |
| `j` | +88 | **20** | 108 |
| `resourceOffset` | -26 | **20** | 35 |
| `playerResourceBase` | -52 | **12** | 17 |
| `aicIndex` | +88 | **8** | 20 |
| `this` / `aiType` | -134 / +42 | **6** | 8 / 4 |
| `playerID` | -134 | **4** | 7 |

The benefit is a small positive **weighted use count**: `amount`, assigned in eight branches and read by the
`sellGoods` call, scores 70; `playerID` scores 4. So register candidacy is driven by the same quantity as stack
slot order - how often, and at what loop depth, a value is used.

Traced over `sellExcessGoods`, the candidates and their scores look like this (40+ insertions, abbreviated):

```
key=+104 key2=6f    key=+97 key2=11    key=+96 key2=22    key=+88 key2=14
key= +88 key2=6c    key=+85 key2=74    key=+72 key2=6b    key=+64 key2=27
key= +42 key2=04    key=+40 key2=0b    key=+32 key2=08    key=+32 key2=07 ...
key=  -4 key2=6e    key=-20            key=-26 key2=23    key=-34 key2=27 ...
key=-155             key=-156           key=-160
```

So the pass scores every candidate and orders them by descending benefit; the positive-scoring ones are the
handful that actually win registers, and they ask `ChoosePhysReg` in that order. Candidates recur with different
scores across the run (`key2=0x27` appears at -34, then +64, then -2), which is the colourer iterating - `Color`
runs once but `Spillcosts` and `SpillOrDefer` run six and seven times for this function, re-scoring between
rounds.

**The whole chain, then:** `OrderGlobregs` scores and orders the candidates, `Color` walks that order, and
`ChoosePhysReg` serves each from the still-available mask. Since the order is a benefit score derived from how
values are used, the source-level lever on register assignment is the same one as for stack slots - how often and
where each value is read - which is why permuting statements sometimes moves a register and usually does not.

### Reading the scores per source variable

The candidates *can* be mapped back to source names. A candidate node's `+0x00` is its symbol record (0 for a
compiler temporary), the symbol record's `+0x04` points one byte before the variable's name, and the names sit in
a string pool with a small header packed after each string:

```
name = poi(poi(poi(candidate) + 4)) + 1
```

`reg_scores.py` does this. `--probe` counts candidate insertions per `GlobalRegAlloc` invocation so the function
can be picked out (ours is normally the largest - for `sellExcessGoods` 42 candidates against the
resolver-template flood at 33, which identifies it in one run with no source edits), and `--invocation N` dumps
the table. For `sellExcessGoods`:

| score | name | | score | name |
|---|---|---|---|---|
| +104 | `amount` | | -4 | `variance` |
| +88 | `aicIndex` | | -26 | `resourceOffset` |
| +88 | `j` | | -34 | `resourceType` |
| +42 | `aiType` | | -52 | `playerResourceBase` |
| +72, +96, +85 | temporaries | | -134 | `this`, `playerID` |

and then a second round re-scores several of them - `this` and `playerID` from -134 to +32,
`playerResourceBase` from -52 to +97, `resourceType` from -34 to +64 and then to -2 - because the colourer
iterates, which is also why `Spillcosts` and `SpillOrDefer` run six and seven times here.

Run across the functions that had resisted every source-level hypothesis, the scores give each one a
recognisable signature:

| function | match | scores |
|---|---|---|
| `aiRecruitUnits` | 50.0% | `buildingID` +188, `unitID` +174, `unitType` +51, `recruitInterval` +47 against `recruitDiggingUnit` **-335**, `i` **-279**, `behaviourType` -251, `recruitCount` -197 |
| `decideOnTribeAttackLocation` | 68.8% | `destinationTile` +122, `tribeID` +93, `destinationY` +58, `destinationX` +42, `buildingID` +42, `targetPlayer` +40, `this` -1 |
| `recruitHarrassingSiegeEngines` | 73.2% | everything positive and bunched: `unitID` +44, `tribeID`/`engineIndex`/`buildingID` +36, `aiType` +32, `siegeEngineToBuild` +26, `harrassingSiegeEnginesMax`/`this` +21, `aicIndex` +11, `playerID` +9, `engineersGuild` +2 |
| `planToBuy...SnoozeBuildings` | 90.3% | the fourteen `allowX` locals all **negative** at first (-20 to -94) with only `playerID` +46 and `wood` +26 positive; a later round flips some to +48 while `allowWells` stays worst (-94, -93, -76, -43) |

Three different diagnoses fall out, where before all four looked like the same "allocator noise":

* `recruitHarrassingSiegeEngines` is decided by **near-ties** - four candidates at +36, two at +21. With equal
  scores the order falls to the symbol-id tiebreak, so no source change states a preference and small edits flip
  the result arbitrarily. That matches it resisting every targeted attempt.
* `aiRecruitUnits` has a **structural** difference: our loop counter `i` is a candidate at -279, where the
  original reuses the dead `playerID` parameter as its counter and so has no such candidate competing at all.
* `planToBuy` is **iteration-dependent** - the locals that matter start negative and only become positive in a
  later colourer round, so its layout is decided by the spill rounds rather than by a single ordering.

That makes the register side measurable per variable. `playerID` scoring -134 in the first round is why our build
serves it late and leaves it in a volatile register (`edx`), where the original keeps it in `ebp` from the start;
the question "did this source change move `playerID` up the list?" can now be answered with one trace instead of
being inferred from a register permutation in the reccmp diff.

### ChoosePhysReg decoded: a cost minimisation

The pick is not a bit-scan over a narrowed mask - that reading was wrong, and so was the note here calling
`0x10ce5a08` "not a per-register preference table". It is a table of **per-class candidate lists**, which is why
it holds pointers; class 0, the integer class, reads `eax, ecx, edx, esi, edi, ebx, ebp` - volatiles first, then
callee-saved, `esp` excluded. The rule, from `P2/color.c`:

```c
cost[] = 0                                        // array at 0x10d14f10, indexed reg*4, per pick
for each interfering candidate g with g->benefit > 0:
    for each (reg, count) preference pair of g:
        cost[reg] += count;                       // a neighbour wanting reg makes reg dearer
    if g has exactly one legal register R:
        cost[R] += g->benefit * 100;              // taking R from a single-choice neighbour is expensive
for each (reg, count) preference pair of this candidate:
    cost[reg] -= count;                           // our own affinity makes reg cheaper
pick = the register in classList[class] that is legal here with the lowest cost
       (ties to the earlier class-list entry)
```

`reg_scores.py --whyreg` dumps that array at each pick. For `sellExcessGoods`:

```
candidate            got   eax    ecx    edx    ebx    esp   ebp   esi    edi
aicIndex             eax   [0]    2      0      0      0     0     0      0
j                    edx   0      2      [0]    0      0     0     0      0
variance             edi   0      2      0      0      0     0     0      [0]
resourceOffset       ebx   0      2      0      [0]    0     0     0      0
playerResourceBase   edx   0      2001   [0]    0      0     0     0      0
this                 ecx   0      [-1]   1      0      0     0     0      0
playerID             edx   0      0      [-1]   0      0     0     1200   0
resourceType         ebx   -1     0      0      [-1]   0     0     0      0
```

Every entry is accounted for: `ecx` costs 2 for everyone because `this` has a thiscall affinity to it, and `this`
takes it at -1 because its own affinity subtracts; `playerID` sees `esi` at 1200, which is
`playerResourceBase`'s benefit of 12 times 100, a neighbour with one register left; the zeros are ties and fall
to class-list order, which is why `aicIndex` lands in `eax`.

So the counterfactual is arithmetic. To move `playerID` out of `edx` into `ebp`, `ebp` needs a cost below -1,
i.e. `playerID` needs an affinity to `ebp` worth 2 or more.

### Attributing each cost term: `--whycost`

"`ebx` costs 1100" is not yet a statement about the source. Three instructions do the accumulating -
`0x10b14c2c` adds a neighbour's preference count, `0x10b14caa` adds `benefit * 100` when a neighbour has one
legal register left (`ebx` holds that neighbour), and `0x10b14d59` subtracts this candidate's own affinity - so
breaking on them and reading the neighbour's name attributes every term. `--whycost` does that:

```
aiRecruitUnits
  playerID -> ebx
      ebx   total  +13800   PIN +800 by (temp); PIN +300 by (temp); PIN +100 by (temp)
  (temp) -> edx
      ebp   total   +4700   PIN +300 by (temp); PIN +1400 by behaviourType; PIN +1000 by i
      edx   total   +1600   PIN +1600 by this
```

The useful line is the second: **`ebp` is expensive for everyone because `behaviourType` pins it with 1400 and
`i` with 1000**. Those are named source variables, and it is a stronger statement than their own bad scores -
they do not merely lose their own pick, they make `ebp` cost 2400 more for every other candidate. It also
explains why removing `i` by counting `recruitCount` down lost ground: that just moves the pin to
`recruitCount`.

The same run on `sellExcessGoods` is the cautionary half:

```
  playerID -> edx
      esi   total   +1200   PIN +1200 by (temp)
      edx   total      -1   OWN -1 by itself
```

The 1200 is charged by a **compiler temporary**, not by a named local - an earlier note here guessed it was
`playerResourceBase` because its benefit of 12 times 100 matches, and that was a coincidence. Attribution is
what tells the two apart, and only a named source variable is something a programmer can act on.

### Acting on the attribution: measured, and it does not pay

`--whycost` named `behaviourType` (+1400) and `i` (+1000) as the two source variables pinning `ebp` in
`aiRecruitUnits`, so the indicated edit is to stop them being separate candidates. Every form of that was tried
against reccmp, from a 50.0% baseline:

| edit | match |
|---|---|
| baseline | **50.0%** |
| `recruitDiggingUnit` as `bool` | 49.5% |
| count `recruitCount` down, drop `i` | 48.7% |
| narrow `behaviourType` into the loop | 48.9% |
| narrow both `behaviourType` and `unitType` | 36.6% |

All five lose, and the tool explains why - which is the part worth keeping. Re-running `--whycost` on the
narrowed variant shows `behaviourType`'s pin went **up**, from +1400 to +1600, and `ebp`'s total from 4700 to
4900. Benefit is uses per unit of live range, so shortening a live range with the same uses *raises* the
benefit, and the pin is `benefit * 100`. The three levers therefore all fail for the same reason, coherently:

* narrowing a range raises the benefit, so the pin gets dearer;
* deleting a candidate moves the pin to whatever replaces it (`recruitCount` took it over);
* widening a range adds interference instead.

So the pin cannot be reduced from the source at all: only *fewer uses* would lower it, and the uses are what
the function has to do. `aiRecruitUnits` at 50.0% is a local optimum under every lever this model exposes, and
that is now a derived statement rather than five failed guesses.

See [reading-reg-scores.md](reading-reg-scores.md) for a plain-language walkthrough of the output.

So across the three functions measured: `recruitHarrassingSiegeEngines` charges nothing at all (pure class-list
order, nothing to act on), `sellExcessGoods` is pinned by temporaries (nothing to act on), and `aiRecruitUnits`
is pinned by `behaviourType` and `i` (something to act on, if the computation can be restructured so those
values do not exist as separate candidates).

### Why there is still no source-level fixer

The benefit is a property of what the code *does*, not of how it is written. It counts uses weighted by block
frequency, so none of the levers that cost nothing semantically - declaration order, statement order, renaming,
redeclaring - can move it. That is the reason every syntactic hill-climb in this repo has failed to shift a
register assignment, and it means a tool cannot be asked to "fix" a register mismatch by rewriting syntax.

Affinities are the only term a programmer could hope to influence, and they come from **copies between a value
and a fixed register**: a parameter arriving, an argument passed in a particular slot, a return value in `eax`,
`this` in `ecx`. That is a semantic property - where a value crosses a call boundary - and for the
*callee-saved* registers it is barely reachable at all, because affinities to `ebx`, `ebp`, `esi` and `edi` come
from copies the allocator itself inserts rather than from anything the source states. The interference term is
likewise a property of which values are simultaneously live.

What the numbers do support is a sharper statement of the problem. For an `alloc-only` function either

* our use counts differ from the original's, in which case the fix is to restructure the computation so each
  value is used the same number of times in the same places - `aiRecruitUnits` carrying a loop counter the
  original does not have is this case - or
* our use counts already match, in which case what remains is the symbol-id tiebreak and the function is
  unreachable from the source. `recruitHarrassingSiegeEngines`, with four candidates tied at +36, is this case
  and should be abandoned.

`reg_scores.py --rankdiff` tells you which of the two you are in, per variable. It pairs our benefit ranking
with the callee-saved save order on both sides - registers are consumed in the order they are first needed, so
the push order *is* the consumption order, and it comes free from the last reccmp run. For `sellExcessGoods`:

```
our benefit ranking:        1 amount 70   2 variance 22   3 resourceType 20   4 resourceOffset 20 ...
consumption order  original: ebp edi ebx esi
                   ours:     esi ebx ebp edi
```

Both sides use the same four registers, so the candidate *set* matches and neither side carries a value the other
does not - that much is solid, and it rules out the `aiRecruitUnits` case for this function. What the permutation
*means* cannot be settled from here: either our candidates are ranked differently, or they are ranked the same
and `ChoosePhysReg` narrowed the mask differently. The tool says so and labels the pairing a hypothesis rather
than a finding, because the mask narrowing is undecoded. It also flags the degenerate case where the two orders
are exact reverses, which would be systematic rather than per-candidate.

So the honest scope of the "fixer" is: it decides set-mismatch against order-mismatch, names the candidate that
would have to be re-ranked under the ranking hypothesis, and states what that would cost (a change in weighted
use counts, which is a change in what the code does). It is a decision procedure, not an automatic rewrite, and
the last step from "this candidate is mis-ranked" to "therefore edit this line" needs the mask narrowing decoded
first.

### Do the suggestions prescribe a fix? Measured: no

`reg_scores.py --advise` names the patterns above and suggests what to try. Those suggestions were then tested
against reccmp on `aiRecruitUnits` (50.0%), the function with the strongest structural signal - a loop counter `i`
at -279 and a flag `recruitDiggingUnit` at -335 against a +188 top candidate:

| variant | suggestion acted on | match |
|---|---|---|
| baseline | - | **50.0%** |
| count `recruitCount` down, drop `i` | DISFAVOURED loop counter | 48.7% |
| `recruitDiggingUnit` as `bool` | DISFAVOURED flag, and Ghidra renders it `bool` | 49.5% |

Both lost ground. Removing a disfavoured candidate changes the whole scoring landscape - fewer candidates means
different spill rounds - so "delete the worst one" is not a monotone improvement, and the scores diagnose without
prescribing.

What the scores are reliably good for is **triage**, including the negative verdict. A function whose candidates
share scores (`recruitHarrassingSiegeEngines`: four at +36, two at +21) cannot be steered from the source at all,
because the order falls to the symbol-id tiebreak - so the correct action is to stop working on it. That is worth
knowing before spending an afternoon on hill-climbing, even though it never adds a percent.

Still not decoded: how the score itself is computed, and what narrows `ChoosePhysReg`'s mask before the `bsf`.
One dead end recorded so it is not retried: the table at `0x10ce5a08`, indexed by `eax * 4` in `ChoosePhysReg`,
holds pointers and runs into unrelated data after a few entries, so it is not a per-register preference table.

## Debugger harness

`cl.exe` is 32-bit, so use the x86 `cdb` (`C:\Program Files (x86)\Windows Kits\10\Debuggers\x86\cdb.exe`).
`c2.dll` loads **unrebased** at `0x10b00000`, so PDB addresses work directly as breakpoints and cdb never needs to
load symbols. `c1xx.dll` and `c2.dll` run in-process, so no child-process debugging is needed.

```
sxe ld:c2
g
r $t0=0
bp1 0x10b04fa0 ".printf \"IT arg=%08x\\n\", @eax; gc"
bp2 <ret address> ".printf \"  ret %d\\n\", @eax; gc"
bd 1-7
bp0 0x10c07350 "r $t0=@$t0+1; .if (@$t0==0n613) { be 1-7 }; .if (@$t0==0n614) { bd 1-7 }; gc"
g
q
```

Four things learned the hard way:

* One TU of ours costs about **1455 `GlobalRegAlloc` invocations and 118k iterator calls**. Leave the inner
  breakpoints **disabled** and let the outer one enable them for the invocation of interest; seven enabled
  conditional breakpoints blew a 900-second timeout, the disabled form finished comfortably.
* `gu` inside a breakpoint command makes cdb skip the rest of that command ("previous commands caused target
  execution inside an event handler"). To read a return value, break on the function's `ret` instead.
* Nested `.printf` quoting breaks the outer parse. Keep every breakpoint command one level deep and gate it on a
  pseudo-register flag that the outer breakpoint sets.
* When taking `ret` addresses from a disassembly, bound the scan to the function. Reading 400 bytes and taking the
  first six `ret`s crossed into neighbouring functions and produced 1210 "returns" from 532 calls, with pointer
  values posing as register numbers.

**Identifying the invocation** is the fiddly part: hundreds of resolver-template instantiations allocate
identically (exactly 463 iterator calls each), so size alone does not single out the function. Compile the file
twice, with the function's body replaced by `return;` the second time, and find the invocation whose count drops
by the total difference. For `sellExcessGoods` the total fell by 524 and the matching invocation was #613 at 532
calls; re-running with the breakpoints armed captured exactly 532, which confirms it.

## Order of work, and where reccmp belongs in it

The match percentage is the goal, but it is a poor instrument for most of the way there, because it is
dominated by register and stack-slot *naming* - terms the source cannot state. Worse, it moves against
real progress: adding a local that the original has shifts every `[esp + N]` displacement in the function,
and each of those is scored as a mismatch until the layout lines up, so a correct change reads as a
regression. Work in this order instead, and each step has an instrument that is immune to the next step's
noise:

1. **Frame size and slot layout** - `slot_map.py FILE.cpp`. Compares our `/FA` slot table against the
   layout inferred from the original's disassembly: offsets, sizes, reference counts and the sort key.
   A frame that is too small is a missing local, and the reference counts say which local is in the wrong
   place. Independent of every later step.
2. **Instruction mix** - `structural_diff.py NAME`. `delta` names concrete defects ("we emit two `xor`
   the original does not"); `kind` is the bare mnemonic sequence. Independent of register naming.
3. **Statement order** - the same `kind` tier, once `delta` is zero. This is what took the sixteen
   `setAICParameters_NN` functions to 100%.
4. **Register and slot naming** - only now is the percentage the right objective, because it is all that
   is left. `reorder_search.py` and `perm_decls.py` hill-climb on it.

The reason this ordering works is that the earlier steps are *causes* and the later ones are *effects*:
register allocation is deterministic given the compiler's IR, so an identical instruction stream in an
identical frame allocates identically. Chasing the effect while the cause is still wrong is what makes a
function feel stuck.

A worked case of the instruments disagreeing, and of trusting the right one, is below: on
`renderDebugDataAiInfo` the frame went from wrong to byte-exact - all seven slots, every offset and every
reference count - while reccmp *fell* by 0.9 points.

## Frame size as a local-count oracle

`sub esp, N` in the prologue is the one number in the original that states, directly and without any
allocation noise, **how much stack the original function's locals occupy**. It is worth checking first,
because a mismatch there is a missing or surplus local and no amount of statement reordering will fix it.

Worked example, `AICState::renderDebugDataAiInfo` (`0x004d1320`). The original opens `sub esp, 0x400`; our
version opened `sub esp, 0x3f8`, so the original had 8 bytes - two dwords - of locals we did not. Two
independent instruction-mix defects pointed at the same two values:

* `this->aics[aiType - 1]` appeared at three call sites, each emitting its own `imul reg, reg, 0x2a4`.
  The original emits that `imul` **once**, and earlier stores `aiType - 1` to a slot (`add ecx, -0x1;
  mov [esp+N], ecx`). Caching the index in a local collapsed three `imul` to one.
* the original *also* caches the resulting element address: `add eax, ecx; mov [esp+N], eax`, read back
  later as `mov ecx, [esp+N]; add eax, [ecx + 0x1f4]`. That is the second dword.

Adding the two locals took the frame from `0x3f8` to exactly `0x400`, the instruction-mix delta from 13 to
3 and the mnemonic-sequence similarity from 0.943 to 0.979. The frame size is what told us *how many*
locals to look for; the mix told us *which*.

The caveat is that the frame also moves when the compiler spills, so a frame that is too small is strong
evidence of a missing local while a frame that is too large can be either a surplus local or a spill.

## The mode flag at 0x10d0ffdc is not a lever, and neither pragma pays here

`FUN_10b10420` switches the penalty on `cmp dword ptr [0x10d0ffdc], 2` - `key -= weight` when it
equals 2, `key -= count * weight` otherwise - which raised the obvious question of whether the
original was simply compiled in the other mode. It was not, and the flag is not reachable from the
source:

* measured during our own compile, with a breakpoint on `dop2_GlobalRegAlloc` printing it:
  **`MODEFLAG 0`**. So we take the larger `count * weight` penalty.
* `#pragma optimize("s", on)` does **not** change it - still 0 - so it is not the per-file
  size/speed switch. It is read in about 400 places and is set at invocation level.
* and size-favoured code is plainly not what the original used anyway: that pragma takes
  `aiGiveRaidInstructions` from 241-vs-234 instructions and a mix delta of 7 to 205 instructions
  and a delta of **52**, with the quick_diff ratio collapsing 0.728 -> 0.372.

So both sides compute the key with the same formula, and the ranking difference is not a flag.

The two pragmas that the cheat sheet records as sometimes winning were also measured here, and both
**do** fix the structural defect while losing more than they gain. `aiGiveRaidInstructions` is
missing one copy of its tile computation because MSVC cross-jumped three identical `if`/`else` arm
tails into one, and the original kept two:

| variant | quick_diff ratio | mix delta | `imul 0x32c` (original has 4) | `this` lands in |
| --- | --- | --- | --- | --- |
| as committed | **0.728** | **7** | 3 | ebp |
| `optimize("y", off)` | 0.262 | 10 | **4** | edi |
| `inline_depth(1)` | 0.708 | 15 | **4** | ebp |
| both | 0.253 | 26 | **4** | edi |
| `optimize("s", on)` | 0.372 | 52 | 4 | - |

`optimize("y", off)` restores the duplicate exactly as its cheat-sheet entry predicts - it is the
pragma that stops `/Oy` cross-jumping identical sequences - but it also reserves `ebp` as a frame
pointer, which moves `this` to `edi` and rearranges everything. The original uses `ebp` as a
general register (`mov ebp, [esp+N]; imul ebp, ebp, 0x39f4`), so `/Oy` has to stay on, and with it
on the cross-jump happens.

Why it cannot be separated: the original's two copies are the same instructions in *different*
registers -

```
copy A   lea edx, [ecx + ecx*2]   add eax, dword ptr [edx*4 + 0x2337300]
copy B   lea ecx, [ecx + ecx*2]   add eax, dword ptr [ecx*4 + 0x2337300]
```

Cross-jumping runs after register allocation, so in the original it was the differing registers
that made the two tails non-identical and saved them from being merged. Ours were allocated the
same registers and merged. The duplicate and the `ebx`/`ebp` swap are therefore one coupled
phenomenon, not cause and effect - an earlier note in this file claimed the duplicate was upstream
of the register swap, which this corrects. Rewriting the expression does not break the tie either:
commuting the addition in one arm only, so its text differs, changes nothing because MSVC
canonicalises it.

What did pay on that function was an ordinary source defect the mix delta pointed at by
subtraction: delta 9 decomposed as the seven-instruction duplicate plus a leftover `je -1, jne +1`,
which is one inverted branch. The final `if` tested the navigation result the opposite way round,
and swapping its arms took it **56.8% -> 60.3%**. `diff_jcc.py` does not catch that because it
covers strictness steps and operand order, not a plain polarity flip - worth adding.

## The ordering key decoded: a per-region benefit/penalty balance

`+0x0c` is accumulated at the tail of `FUN_10b10420`, which the colourer calls for each register
class just before it builds the ordered list. The call chain is

```
dop2_GlobalRegAlloc   0x10c07350   driver
  -> colourer         0x10b0cf40   loops register classes 6..0
       -> 0x10b0ded0               live ranges
       -> 0x10b10420               ** accumulates +0x0c **
       -> 0x10b11560, 0x10b11770   walks the symbol hash table, calls InsertInList per candidate
            -> 0x10b16720          interference, per block
                 -> 0x10b16bd0     interference, per instruction
  -> ChoosePhysReg    0x10b14e2a   picks the cheapest free register
```

and the accumulation itself is:

```
0x10b1145b  add  edi, 1            ; count every element of list A
0x10b11476  add  edi, 1            ; plus list B elements carrying flag 0x10
0x10b11484  imul edi, ebp          ; ebp: a weight passed in - block frequency
0x10b11489  mov  esi, edi          ; esi = count * weight

; a candidate REFERENCED in this region:
0x10b11495  mov  ecx, [eax+0x18]   ; its reference multiplier for the region
0x10b11498  imul ecx, esi
0x10b1149b  add  [eax+0xc], ecx    ; key += refs * count * weight
0x10b114a2  mov  [eax+0x18], edx   ; reset the multiplier

; a candidate LIVE here but NOT referenced:
0x10b114d2  cmp  dword ptr [0x10d0ffdc], 2
0x10b114db  sub  [eax+0xc], ebp    ; key -= weight          (when that global is 2)
0x10b114e0  sub  [eax+0xc], esi    ; key -= count * weight  (otherwise)
```

So the key is **not** a use count. It is a balance taken region by region: a value gains
`refs * count * weight` where it is used, and is **penalised** `count * weight` for every region
it is live across without being referenced. A register held open through code that does not touch
it is charged for.

That predicts the numbers we measured, which is the check worth doing. On
`aiGiveRaidInstructions` `playerID` comes out at **-147** - live across the whole loop and barely
read inside it - and `i` at **1**; both are among the locals `slot_map.py` independently shows in
stack slots, and the negative-key candidates are exactly the spilled set.

**The consequence is that the key depends on the block structure, not just on how often a value
is named.** Two source versions with identical reference counts can rank differently if their
regions differ. That resolves the `aiGiveRaidInstructions` question left open above: our base
temporary outranks `this` (128 against 93) while the original's `this` won `ebx`, and the two
binaries reference those values an identical 27 and 22 times - but our block structure still
differs, because we emit one copy of the tile computation where the original emits two, which is
one region fewer. The register swap is downstream of that mix defect, which is what
`structural_diff.py` reports from the divergence positions alone.

So the lever for that function is the duplication, not anything register-side. Moving `i` into
the `for` initialiser reached delta 3 but disturbed too much else (56.8% -> 44.1%); what is wanted
is the missing duplicate on its own.

A note on tooling for this kind of chase: REA runs Ghidra in an ephemeral isolated project, which
decompiles `c2.dll` without touching a shared Ghidra session's `currentProgram`. It will not load
a caller-supplied PDB, though, so symbol names are absent - `FUN_10b10420` and friends are as good
as it gets, and the `P2/*.c` assert strings are what anchor a function to its source file
(`FUN_10b133e0` reports `P2/color.c` line 0x1b37). For named symbols a separate Ghidra project
with `c2.pdb` alongside would be the escalation.

## Correction: the candidate ordering key is +0x0c, not +0x40

An earlier version of these notes said `InsertInList` sorts candidates on `+0x40`, a weighted use
count, and that `+0x0c` was only a tie-break. That is backwards, and it sent a whole afternoon of
work on `aiGiveRaidInstructions` chasing the wrong number. Disassembling `@InsertInList@8` at
`0x10b11970` settles it:

```
0x10b1197f  mov ecx, dword ptr [edi + 0xc]     ; the candidate already in the list
0x10b11983  mov esi, dword ptr [eax + 0xc]     ; the one being inserted
0x10b11986  cmp esi, ecx
0x10b11988  jg  0x10b119e3                     ; greater goes first - descending on +0x0c
0x10b1198a  jne 0x10b11994
0x10b1198c  mov ecx, dword ptr [eax + 0x44]    ; tie on +0x0c: compare the symbol id
0x10b1198f  cmp ecx, dword ptr [edi + 0x44]
```

**Primary key `+0x0c`, descending; tie-break `+0x44`, the symbol id.** `+0x40` is a separate
weight that does not decide the order.

Where the old claim came from: there is a *second*, very similar insert function immediately
after this one, at `0x10b119f0`, and that one does sort on `+0x40` - and it *writes* `+0x0c`,
copying it from a neighbouring record:

```
0x10b11a49  mov edi, dword ptr [edx + 0x40]
0x10b11a4c  cmp edi, dword ptr [ecx + 0x40]
...
0x10b11a63  mov eax, dword ptr [eax + 0xc]
0x10b11a67  mov dword ptr [edx + 0xc], eax
```

The two are easy to confuse. The one the harness breakpoints, and the one whose candidates match
the function being compiled, is `0x10b11970`.

**How to verify which field orders the picks**, rather than trusting either note: dump both
fields per candidate and compare each ordering against the actual sequence of register
assignments from `--whyreg`. On `aiGiveRaidInstructions` the picks went `tile`, temp, 
`targetBuildingID`, temp, temp, `this`, `buildingID` x3, `y`, `x`:

| field | order it predicts | matches the picks? |
| --- | --- | --- |
| `+0x0c` | tile 212, temp 148, targetBuildingID 140, temp 128, temp 108, this 93, buildingID 88, y 80 | **yes, exactly** |
| `+0x40` | temp 82, this 60, tile 52, i 46, temp 44, tribeID 44 | no - puts `this` and a temp ahead of `tile` |

`+0x0c` reads as a *net* benefit: the values that come out low or negative (`i` at 1,
`playerID` at -147) are exactly the ones `slot_map.py` shows living in stack slots, so the two
tools cross-check each other.

A dead end worth not repeating: trying to find the code that *computes* `+0x0c` by taking a
candidate record's address from one run and arming `ba w4 <addr>+0xc` in the next. The records
are heap-allocated and the addresses are **not** stable between runs - the watchpoint fired
inside `ntdll!RtlpFreeHeap` and the record read back a symbol id of `311b11c`. The address has
to be captured and the watchpoint armed within a single run, which needs a breakpoint command
that stops rather than continuing (omit the trailing `gc`) so the script regains control.

Also: a linear capstone sweep of `c2.dll`'s `.text` stops at the first byte it cannot decode,
which gave 12106 instructions out of a 1.9 MB section and made a scan for field writes look
almost empty. Resync by skipping one byte and continuing; the real count is 647653, with 291
writes to `[reg + 0x40]` and 2543 to `[reg + 0xc]`.

## What this does and does not unlock for aiGiveRaidInstructions

The function's remaining register gap is a clean two-cycle: the original keeps `this` in `ebx`
and `playerID * 0x39f4` (the player-record base) in `ebp`; ours has them swapped, which accounts
for 46 of its 70 differing operands. `ebx` precedes `ebp` in the class list, so whichever is
served first takes it, and with the corrected key our base temporary sits at **128** against
`this` at **93** - so the temporary is served first and takes `ebx`.

For the original to have given `this` `ebx`, its `this` must have outranked its base temporary.
Both binaries reference those two values an identical 27 and 22 times, and the call pattern is
identical on both sides (14 `mov ecx, <this>` plus 3 `mov ecx, <global>`), so there is no
difference in use counts to exploit. `this` is a genuine `__thiscall` parameter in both - the
original does `mov ebx, ecx`, ours `mov ebp, ecx` - so this is not a case of the object being
reached as a global instead.

Three source forms were measured and all rejected:

| change | effect |
| --- | --- |
| `PlayerData& pd = ...playerDataArray[playerID]` used throughout | base moves to `esi`, `this` stays in `ebp`; quick_diff ratio 0.695 -> 0.499 |
| `AICState* self = this;` for the member calls | byte-identical output, the optimiser folds it |
| `i` moved into the `for` initialiser | mix delta 9 -> 3, but 56.8% -> **44.1%** |

So the ordering key is now known and measurable, and it says the two values are ranked the way
they are for reasons that are not expressible in the source. What would settle it is the formula
behind `+0x0c`, which is still open - the write that computes it has not been located, only the
two places that copy it.

## Register allocation is an effect, not a cause

The register names in a near-matching function are not a problem to be attacked directly, and
`ChoosePhysReg` says why. Dumping the per-register cost array at every pick in
`renderDebugDataAiInfo` (invocation #800, 41 candidates) gave **all zeros** for every volatile
pick:

```
candidate              got   eax     ecx     edx     ebx     esp     ebp     esi     edi
(temp)                 esi   0       0       0       0       0       0       [0]     0
y                      edi   0       0       0       0       0       0       0       [0]
x                      ebx   0       0       0       [0]     0       0       0       0
color                  ebp   0       0       0       0       0       [7500]  0       0
siegeTroops            eax   [0]     0       0       0       0       0       -1      0
castleID               eax   [0]     0       0       0       0       0       0       0
```

With the costs tied at zero the minimisation is vacuous and the winner is simply the first free
entry in the class list - `eax, ecx, edx, esi, edi, ebx, ebp`. Nothing about how the source is
spelled or typed enters into it. The only inputs left are the order candidates are served
(score descending, then the symbol-id tiebreak) and which registers are still live at that
point, and both of those are decided by the instruction stream.

That makes the useful question not *which* registers differ but **where** they start to
differ, which `structural_diff.py` now reports:

| | `renderDebugDataAiInfo` | `aiCreateSiegeUnits` |
| --- | --- | --- |
| instructions aligned on the register-stripped skeleton | 293 of 305 | 319 of 322 |
| first structural difference | instruction 139 | instruction 30 |
| first register difference | instruction 152 | instruction 223 |
| dominant substitution | `eax -> edx -> ecx -> eax`, 90% of 59 | `esi <-> ecx`, 2 |

In both cases the registers diverge *after* the structure does, and in
`renderDebugDataAiInfo` the first 149 instructions have identical registers while the
callee-saved assignments - `ebx` for `x`, `edi` for `y`, `esi` for the player base, `ebp` for
the colour - are identical throughout. A substitution set that closes into a cycle is the
signature of this: the allocation is structurally right and the scratch registers were handed
out in a different order, which happens as soon as one extra or missing instruction changes
what is live.

So the rule is: if the first register difference is at or after the first structural
difference, the register names are an effect of that structural defect and will follow once it
is fixed. Spending effort on them while a mix defect remains is spending it on a symptom. The
converse case - registers diverging *before* any structural difference - is the one worth
investigating, and there the lever is statement order, because that is what sets both the
serve order and the liveness.

## MSVC hoists the maximal common expression, which decides how to write it

When the same expression appears in both arms of an `if`/`else`, MSVC's global optimiser hoists it
above the branch - and it hoists as *much* of it as is common, which is the part that matters when
matching. `renderDebugDataAiInfo` has two `sprintf` calls differing only in the format string. The
original duplicates the whole argument setup in each arm:

```
imul eax, eax, 0x6d98              ; shared: the AIV index, scaled
cmp  dword ptr [esi - 0xdf4], 0
jne  arm_b
mov  eax, dword ptr [eax + 0x1866ac0]   ; arm A: load castleID, base folded in
add  eax, 1
push eax
push 0x5aad50                      ; "AIV:n/a"
lea  ecx, [esp + 0x2c]
push ecx
jmp  shared_call
arm_b:
mov  edx, dword ptr [eax + 0x1866ac0]   ; arm B: the SAME load again
add  edx, 1
push edx
push 0x5aad48                      ; "AIV: %d"
lea  eax, [esp + 0x2c]
push eax
shared_call:
call sprintf
add  esp, 0xc
```

Only the `imul` is shared; the identical load is not. Writing the full expression out in both arms
does **not** reproduce that - MSVC hoists the load, the `add`, the value `push` and the `lea` of the
buffer above the `cmp`, leaving just `push OFFSET <string>` per arm. Four forms were tried and all
four hoisted: the expression inline in both arms, a shared local assigned before the branch, a local
declared before and assigned separately inside each arm, and a ternary on the format string. (The
`push` moving above the branch is worth noticing on its own - a post-allocation peephole cannot move
a push across a branch, so this is the global optimiser, before register allocation.)

The reason is the *extent* of the common expression. Written out twice, the whole chain
`playerDataArray[playerID].aivID` -> `* 0x6d98` -> load `castleID` -> `+ 1` is common, so all of it
is hoisted. The original shares only the front of that chain, which is what you get when **the source
holds the index in a local** and writes the array access out in each arm:

```cpp
int aivID = DAT_GameState::instance.playerDataArray[playerID].aivID;
if (...) sprintf(text, "AIV:n/a", DAT_AIVState::instance.aivs[aivID].castleID + 1);
else     sprintf(text, "AIV: %d", DAT_AIVState::instance.aivs[aivID].castleID + 1);
```

The index is shared because the source shares it; the two loads are left alone. That took the function
from 305-vs-302 instructions and a mix delta of 3 to **305 against 305 with a delta of 0**, and
reccmp from 67.5% to 83.6%.

A pointer or reference local to the element gets close but not there - delta 1, because it keeps the
address as a value and pays an `add` to materialise `base + index * size`, where the original keeps
only `index * size` in the register and re-folds the array base into each load's displacement:

| form | mix delta | instructions | note |
| --- | --- | --- | --- |
| expression inline in both arms | 5 | 300 | whole chain hoisted |
| shared local before the branch | 3 | 302 | hoisted by construction |
| `AIVSpec*` / `AIVSpec&` to the element | 1 | 306 | extra `add` for the address |
| **index in a local** | **0** | **305** | matches |

The general rule: to get a computation duplicated per arm, share in the source exactly the prefix the
original shares, and write the rest out. Sharing less gets the whole thing hoisted; sharing more - a
pointer where the original had an index - adds the instruction that materialises what you shared.

## Settled: the aiRecruitUnits recruitCount tension

The tooling notes have carried an unresolved observation for a while - that `recruitCount++` gets
the original's `neg`/`sbb`/`jmp` counts right and scores 47.3%, while
`recruitCount = interval != 0 ? 2 : 3` gets them wrong and scores 50.0%, and that this is why
`structural_diff.py` exists. The duplication detector now explains it, and the answer is that the
structurally correct form cannot be recovered from.

**The duplicate is real and the detector names it.** On the committed form the report reads

```
DUPLICATION: we compute this run 2 time(s), the original computes it 1:
      mov r, r
      neg r
      sbb r, r
```

`neg r; sbb r, r` is the convert-to-boolean idiom, and the source says why - the test is written
twice:

```cpp
int recruitCount = recruitInterval != 0 ? 1 : 2;
if (isExtremeTrail)
    recruitCount = recruitInterval != 0 ? 2 : 3;     // second `!= 0`
```

Three forms were measured against it:

| form | instructions | `kind` | mix delta | quick_diff |
| --- | --- | --- | --- | --- |
| committed ternary | 304 | 0.9305 | 6 | **0.6821** |
| `if (isExtremeTrail) recruitCount++;` | 303 | **0.9320** | **5** | 0.6600 |
| shared `int hasInterval = interval != 0;` | 305 | 0.9322 | 11 | 0.6545 |
| `(interval != 0 ? 1 : 2) + isExtremeTrail` | 301 | 0.9185 | 7 | 0.6556 |

The increment form is the structurally correct one: the duplication disappears, `neg` and `sbb`
drop to the original's counts, delta falls 6 to 5. Note that sharing the boolean in a named local
makes things markedly *worse* - delta 11 - which is the same "share exactly what the original
shares, no more" rule seen in the AIV block.

**But it costs 2.7 points with nothing to recoup them.** Measured, not recalled: the increment
form builds at **45.3 / 47.3** against the committed ternary's **48.0 / 50.0**.

What decides it is what is left afterwards. At delta 5 the remainder is `xor +2`, `cmp -1`,
`jmp +1`, `test +1`, and reading the streams shows all of it to be one idiom:

```
original                        ours
mov eax, dword ptr [esi + G]    mov eax, dword ptr [esi + G]
xor ebx, ebx                    test eax, eax
cmp eax, ebx
```

The original keeps 0 in `ebx` and compares against the register where we emit `test`, and it
materialises zero twice where we do it four times. That is exactly the class recorded above for
`updateAIPlayerState` - which constant occupies a register - and it has no source handle:
`aiType == AIT_NULL`, `aiType == 0` and `!aiType` all compile to `test`.

So this is the opposite case to `renderDebugDataAiInfo`, where a frame fix cost 0.9 points and was
worth committing because the frame was provably byte-exact and a next step existed. Here the
structural gain is one instruction, the cost is 2.7 points, and the remaining defects are in a
class already shown to be unreachable - so there is no path that recovers it. Left at the ternary
form, 50.0%, with this recorded so the question does not get reopened a third time.

## A defect class: which constant gets the callee-saved register

`updateAIPlayerState` (78.6% with resolvers off, 81.7% with them on) is structurally almost
perfect - 483 instructions against 486, `kind` 0.989 - and its whole mix delta of 3 is
`xor +2, mov +1`. The cause is worth recording because it is a distinct class from the defects
already in this file, and because the obvious source fix does not work.

A census of the two streams:

| | immediate dword stores | `xor r, r` zeroings | `mov r, 1` |
| --- | --- | --- | --- |
| original | `0x9` x3, `0x5` x2, `0x1` x1, `0x8`, `0x7`, `0x2` - **no `0x0` at all** | **1** | 1 |
| ours | `0x9` x3, **`0x0` x3**, `0x5` x2, `0x8`, `0x7`, `0x2` | **3** | 2 |

The source has fourteen `= 0;` assignments and one `= 1;`. The original keeps **0** in `ebp` for
essentially the whole function and never stores it as an immediate; we keep **1** there and
materialise 0 three separate times.

Where it starts is exact. Both sides are identical for 45 instructions, including

```
36  mov ebp, dword ptr [edi + G]     ; ebp = _aiPlayerState
37  test ebp, ebp
40  jne L                            ; so on the fallthrough ebp is known to be 0
```

and then diverge immediately:

```
original                              ours
46  mov dword ptr [edi + G], ebp      46  xor eax, eax
47  mov dword ptr [edi + G], 0x1      47  mov ebp, 0x1
48  mov dword ptr [edi + G], ebp      48  mov dword ptr [edi + G], eax
49  mov dword ptr [edi + G], ebp      49  mov dword ptr [edi + G], ebp
```

The original reuses the register that already holds `_aiPlayerState` - known zero on this path -
for all three zero stores, and writes the literal 1 as an immediate. We materialise a fresh zero
in `eax` and **clobber** the known-zero `ebp` with the constant 1. The same inversion then runs
through the whole function: every `xor ebp, ebp` in the original is a `mov ebp, 0x1` in ours, and
the original's `add dword ptr [...], 0x1` is our `add dword ptr [...], ebp`.

**The obvious fix fails.** Inside `if (_aiPlayerState == 0)` the local is zero, so writing
`attackTicker = _aiPlayerState;` instead of `= 0` is semantically identical and ought to force the
reuse. It produces **byte-identical** output - quick_diff 0.8669 either way, delta still 3.
Constant propagation replaces `_aiPlayerState` with 0 before allocation ever runs, so the source
cannot express the difference; the compiler knows the value is zero in both spellings and still
chooses to dedicate the callee-saved register to 1.

So this is a third symptom of the same underlying thing as the frame and pressure walls: the
allocator's choice of what to keep in a callee-saved register, decided by the `+0x0c` keys, with
no source handle. What is new is the *signature* - a small `xor` surplus with matching immediate
stores, and an `xor r,r` against `mov r,1` at the same instruction on both sides - which is worth
recognising, because it looks like a code-shape defect and is not one. If a function shows
`xor +N` with the stores otherwise matching, check whether the original is reusing a known-zero
variable's register before looking for a source cause.

**A local's initial value can decide whether a constant gets a register of its own.**
`AlphaAndButtonSurface::openBuildingStatusMenuForBuildingID` (`0x00463310`) was one instruction off:
the original pushes `esi`, which holds 1, as the second argument of
`extendResourceCountdownForPlayerBuildingsOfType` (`push esi` at `0x004633BD`), and ours pushed the
immediate 1. With `menuTab` initialised to 1 at the top, `menuTab` is the one candidate in `esi`
(`+0x0c` key 175 in `reg_scores.py`, the highest in the function). The two compares against 1 reuse
that register's known value, but the push does not: the argument stays `push 1` whether it is
written `1`, `menuTab`, `TRUE`, `1u` or `(dword)1`. In the source that matches, `menuTab` has no
initial value, and its 1 is assigned in the one arm of the later switch that relied on the initial
value (`BT_BARRACKS`). Declared that way, `menuTab` still gets `esi` (key 176), but it is live only
from its assignments on, and the probe lists one candidate more: a `(temp)` that also gets `esi`
where `menuTab` is not live (by its place, the constant 1). The compares and the push then use it,
and the function matches (quick_diff 1.0000; 100% in #484).

So when the original uses a register for a constant that we write as an immediate, look for a local
initialised to that constant. Drop the initial value and assign the constant only where the code
relied on it: assigned early instead, in both arms of the test on the building's owner, it was worse
(quick_diff 0.9929 against 0.9964). Compile once with `/w14701` to confirm that every path still
assigns the local before use (C4701 stays quiet). The section above found that no spelling of the
same value moves the allocator; an initial value is a different handle, because it changes which
candidates there are. So far this is one function.

### How a constant becomes a register candidate, and where its "webs" come from

Traced on the siege-workshop trio (`UpdateShieldBuilding` and its two copies), where the original keeps 0 in `ebx`
across the worker loop and spills the loop counter `i`, and ours gives `ebx` to `i` and writes the zeros as
immediates. The chain in c2.dll:

1. **`Globregs`** (`0x10b563f0`) calls **`CmdIdentifyImmedCandidates`** (`0x10c26030`) before it enumerates the
   symbols. That walks every instruction and, for each immediate source operand that `CmdCanEnregImmed`
   (`0x10c23fb0`) accepts (operand kinds 7, and 3/4; never in instruction kinds `0x0f`/`0x12`), calls
   **`GrgRewriteImmedAsReg`** (`0x10b56700`).
2. `GrgRewriteImmedAsReg` hashes the constant (`GrgImmedTupleHash`, `0x10b5c050`, 64 buckets of
   `_ImmedHashTable`) and looks for a symbol with the **same value (`+0x18`) and operand kind**. The operand
   *size* is not part of the match. A miss creates a symbol of kind `0x0d` (byte `+0x04`; type `+0x10` = `0x1004`) with one
   globreg record (`GrgNewGlobreg`, kept at `[sym+0x34]+0x0c`). Either way the operand is replaced by a use of
   that symbol, through `_DummyGlobreg`, carrying the operand's own size. So **every use of the constant 0 in the
   function shares one symbol**: byte, word and dword stores, compares and pushes alike.
3. **`ComputeLifetimes`** (`0x10b59a20`) gives named symbols one lifetime per reaching definition (`NewLifetime`,
   `0x10b5a8f0`). A kind-`0x0d` symbol gets **no lifetimes**. Its uses are only counted (`[sym+0x34]+0x14`) and
   all pointed at the single globreg. `CreateGlobregs` frees the records whose count is below 1.
4. The result is **one `Color` candidate per distinct constant, spanning the whole function**. A probe that prints
   the constant next to each candidate (`poi(poi(sym+0x28)+0x18)` for kind `0x0d`) shows, for `UpdateShieldBuilding`
   after `Spillcosts`:

   ```
   num 1   V=0    refs 15  key  94  benefit 9   byte use (f4 0x8d02)
   num 4   V=1    refs 10  key -34  benefit 4   byte use
   num d/e V=0x20/0xfe      key  42             byte use
   num 2/3/6/11/10  V=3/-1/2/5/0x10   negative keys
   i                refs  5  key 258  benefit 20
   ```

   So no source spelling can make two zero candidates: `short const zero`, chained stores, an enum-cast 0 and
   `= 0` all produce the same value, and therefore the same symbol.
5. **A byte-sized use constrains the whole candidate.** `CmdSetConstraints` (called from `OrderGlobregs`) narrows
   a constant that has a byte use (here `cmp byte ptr [..], bl` on `nof_tribes`, or `mov byte ptr [..], 0x20`) to
   byte-capable registers. Live across calls, that leaves `ebx` alone (`L` mask `0x10`; f4 `0x8d02` -> `0x28c02`).
   That is also where the `PIN` charges on `ebx` come from (`benefit x 100` per constrained constant: 1500 = 0, 1,
   0x20 and 0xfe together, and up to 5900 inside the loop).
6. **The "several webs" exist only after the first colouring round.** Candidates are served in key order and
   `ChoosePhysReg` never refuses: it takes the cheapest *legal* register, whatever the cost. With `esi`, `edi` and
   `ebp` already gone to higher keys, `i` (258) takes `ebx` at cost 4500, and the zero (94, `ebx` only) is left
   uncolourable. The re-split round (`color_probe` stages 7/8: `InsertAdditionalSplits` `0x10b15d50`,
   `RewriteSplitGlobregs` `0x10b12d20`) then cuts the zero candidate into pieces at split points:
   - one piece of 2 refs inside the loop (key 48, gets `eax`: our `xor eax, eax` after the height temp);
   - one piece of 8 refs from the entry (key -9, gets `ebx` where `i` is not live);
   - the rest are pieces that `SpillObvious` turns back into immediate operands (`SUBST`).

   Split points themselves come from `InitialSplitPoints` (`0x10b0ded0`), which counts the register demand at
   each instruction and calls `ColMakeSplitPoint` where it reaches the available count (and `SpillPseudo` for any
   excess).
7. **So the lever is the first-round order, not the pieces.** The whole-function zero must outrank the competing
   local before colouring starts: 94 against 258 here. `+0x0c` behaves as a per-region balance, so it falls as a
   candidate's live range grows into regions where it is not used. Measured: `int i = 0;` at the top of the
   function with `for (; i < ...)` lowered `i` from 258 to 223 and left the zero at 94. That is not enough, and the
   function got worse elsewhere (quick_diff 0.8194 -> 0.8093).

   `i` shared with the second loop, `i` declared at the top but assigned in the `for`, swapping the in-loop zero
   stores, and a `short const zero` local were all byte-identical. The original's form must give the zero more
   weighted uses, or `i` a much longer or emptier range, than any of these.

Two takeaways for other functions:

- A constant's register depends on **all** of its uses in the function, including byte uses far from the
  mismatch. One byte use of 0 is enough to pin the whole constant to `ebx` across calls.
- The constant pieces that `reg_scores.py` lists as `(temp) #0` are what is left of a candidate that lost the
  first round. Their keys explain nothing about why it lost.

Probe: `color_probe.py FILE --name FUNC` prints `V=<constant>` on the `G` line of each constant's candidate.

#### What moves the zero's key: measured

Measured with `color_probe` at stage 4 (after `Spillcosts`) on `UpdateShieldBuilding`. Each variant changes
only the listed statements. The extra stores change behaviour, so they are probes, not fixes:

| variant | zero refs | zero benefit (`c40`) | zero key | `i` key |
| --- | --- | --- | --- | --- |
| committed | 15 | 9 | 94 | 258 |
| two in-loop `= 0` stores removed | 13 | 5 | **10** | 258 |
| two in-loop `= 0` stores added | 17 | 13 | **178** | 258 |
| the one `= 0` store after the loop removed | 14 | 8 | 92 | 258 |
| two `= 0` stores added after the loop | 17 | 11 | 101 | 258 |
| `(char)` compare on `nof_tribes` written `(int)` | 15 | 9 | 94 | 258 |

The rule:

- **A literal-0 use inside the loop is worth about 42 key units. A use outside any loop is worth 1-4.**
  The benefit grows by 2 per in-loop use and by 1 per use outside, so the key is the loop-weighted
  reference count. It is the same weighting the named locals get (`i`, five in-loop references, 258).
  To outrank `i` the zero needs about four more in-loop uses than ours has. No spelling of the existing
  ones provides that, because they are all one symbol.
- **The zero's key does not depend on the competitor.** In every row `i` stays at 258, and the other
  constants (`V=1` at -34) stay put as well. The two keys move independently, so a lever has to raise one
  or lower the other on its own uses.
- **Removing one byte use changes nothing** while another byte use remains: the `f4` flags stay `8d02` and
  the key stays the same. The byte constraint sets the legal set (`ebx` only, across calls). It does not
  change the key.

The same probe on `UpdateCow` (no loops) found a second lever, one that applies to the *other* constants.
There the zero (`V=0`, 44 refs, key -10) wins `ebx` in round 1, where the original loses it. The original's
`ebx` later holds -1 (`or ebx, -1`, `add [..], ebx` for each `-= 1`). It also stores the byte field
`engineerManningSiegeStateRef_checkType = 255` as `mov byte ptr [..], bl`, which means its byte store
used the **-1 constant**, not 255: `GrgRewriteImmedAsReg` matches on value, and the value of an
unsigned-byte 255 is `0xff` (its own candidate, `V=ff`), not `0xffffffff`. Written
`(char&)field = -1`, the store joins the -1 candidate (`V=ffffffff`: refs 4 -> 5, `f4` `d02` -> `8d02`,
key -32 -> -35). That reproduces the original's constant sharing. The field is also read as `(char)` in
the same function, so the original declared it signed. It is not enough on its own, though: -1 at -35
still ranks below the zero at -10, and the function measured worse (kind 0.9580 -> 0.9529), so it is not
committed. When a byte store of `0xff` / `0xfe` in the original uses a register that also holds -1 / -2,
check the field's signedness first.

#### A register that holds only a constant: `CmdPostspill` needs a benefit of 3

Winning a register in `Color` is not the end of it for a constant. A constant can get a register in the first
round even with a negative key: `ChoosePhysReg` never refuses, so a free register is enough. The pass that
then takes it away again comes *after* global allocation.

`dop2_CodegenUpdate` (`0x10c07400`, the phase right after `dop2_GlobalRegAlloc`) calls
`RegSimpleAssignBody` (`0x10bda210`), and that calls **`CmdPostspill`** (`0x10c25a90`):

```
for each reg in _IntRegOrder:
    if (_RegSym[reg] + 0x38) < 3:        // dword at 0x10d09fa8 + reg * 0x60
        SpillReg(reg); _RegUsed[reg] = 0
```

At its entry the `+0x38` counter is `0x1000000` for every register that holds an ordinary variable. For a
register that holds only a constant's candidate, it is that constant's **benefit** (`c40` in `color_probe`).
Below 3 the register is spilled: the constant's uses go back to immediates, compares against 0 become
`test r, r`, and a later peephole stores a register already known to hold the value instead of the immediate.

Measured on `unlinkEntityFromTile` (0x00401460). `tuple_dump.py --at update` still shows `mov ebp, 0`,
`cmp edx, ebp` and `mov word ptr [..], bp`; one phase later the stream has no ebp left. A probe at
`CmdPostspill` (`color_probe.py FILE --name F --postspill`, which prints every register's counter there next to the
candidates `Color` gave it) gives:

| form | zero refs | zero benefit `c40` | ebp counter at `CmdPostspill` | result |
| --- | --- | --- | --- | --- |
| committed before (one shared unlink tail) | 9 | 2 | 2 | spilled: zero as immediates / `test`, 37.0% |
| one more zero store before a return (probe) | 10 | 3 | 3 | kept in ebp |
| one more zero store inside the loop (probe) | 10 | 3 | 3 | kept in ebp |
| the unlink written out in each arm | 10 | 3 | 3 | kept in ebp: 100% |

The probes are not fixes (the extra stores change behaviour). They show that each added use of 0 is worth one
unit of benefit here, inside a loop or not. The fix is **duplicated code that tail merging folds back after
allocation**. With the final `prev.next = cur.next; cur.next = 0;` written at the end of both arms instead of once
after them, allocation sees two zero stores where the output has one. Cross-jumping in the late flow passes then
merges the two copies, and the listing is the original's, instruction for instruction.

The rule, then:

- When the original keeps a constant in a register of its own and ours writes immediates, run
  `color_probe.py FILE --name F --postspill`. A register marked `HANDED BACK` (counter 1 or 2) with a constant
  next to it is this rule. A constant with no register at all (c40 0, never in a `CPRDONE`) is not: it lost
  the colouring itself. The register column of `--uses` shows the first-round register even when
  `CmdPostspill` later takes it away, so `--uses` alone is not the check.
- At 2 or less the fix is more uses at allocation time, not a higher key: duplicate a tail that uses the
  constant into each predecessor, and let tail merging fold it back.
- `UpdateFlag_1_2_4_Entity` (the frame check written four times, matching-tricks.md section 13) is the same lever.
- This is a different wall from the siege-workshop trio above. There the zero loses the first-round *order*
  against `i` (key 94 against 258), so its benefit is never asked.
- The duplicate does not have to be a tail. `loadOrSaveGame` (95.1 -> 99.5): the original keeps 16 in `ebp`
  for two string capacity tests and one store; ours had a benefit of 1 (a piece that got `ebp` in the colour
  round, `pressure_search --all` shows it as `ebp(k-10 b1)`, and still came out as immediates). Five stores,
  one of them the 16, stood before an `if`/`else`. Written as the *tail* of both arms of the `if`/`else`
  before them, c2 kept 16 in `ebp` but hoisted the stores above that branch (wrong place). Written at the
  *head* of both arms of the `if (action == 9)` after them, c2 hoists them to between the `cmp` and its `jne`,
  which is where the original has them. So stores that sit between a compare and its jump in the original are
  a sign of statements written at the head of both arms.
- A scan for candidates: in the reccmp diffs, pair each original-only line with the ours-only line at the
  same place and count the pairs where the original's last operand is a register and ours an immediate. Of the
  functions it lists, only `loadOrSaveGame` was this rule. Not this rule: `RenderStatusMenu_Army` (the zero
  loses `ebx` to `firstGroupIcon`, key -13 against 60), `renderGmOverlayBuilding` (the zero is served last,
  key -1078; moving `slot`'s initialisation to its loop changes nothing) and `processDamageToBuilding` (below).

## Two slot-layout leads that were not source defects

Both functions whose frames still disagreed after the jump-table fix turned out not to be
source problems, and the way each failed is worth keeping.

**`aiCreateSiegeUnits` (96.9%) was a tool artifact.** It reported 13 slots against our 12, with
one at **-52 inside a 0x30 frame** - an offset past the end of what the prologue allocated,
which is arithmetically impossible. The cause is visible in its own warning: two paths reach
`0x4d23a7` with esp depths 4 apart, so the depth tracking drifted and invented a slot.
`slot_map.py` now excludes references below `-frame` and says so, with the explicit note that a
slot-count difference on a function reporting a depth conflict must not be read as a defect.
With the phantom gone both sides show 12 slots at matching offsets, and the function's real
residue is the 2-instruction `jmp` delta it already had.

That is the third artifact of this kind this session - an unreferenced slot symbol MSVC emits
but never uses, switch cases unreachable without following the jump table, and now depth drift -
and they share a cause: our side is *stated* by the `/FA` listing while the original's is
*inferred*, so the inferred side needs sanity checks before any difference it reports is
believed.

**`planToBuyWhenLowOnResourceAndSnoozeBuildings` (89.9%) is a real slot permutation with no
reachable lever.** 248 instructions on both sides, frame `0x30` on both, 10 slots on both, the
same reference weights - but the locals sit in different slots, and the zero-initialising stores
come out in a different order:

```
original:  mov [esp+0x3c], edi / mov [esp+0x48], edi / mov [esp+0x38], edi
ours:      mov [esp+0x48], edi / mov [esp+0x3c], edi / ...
```

With several locals tied on weight (three at 5 references, four at 4, two at 3) this looked like
the textbook declaration-order tie-break, which is the one case `perm_decls.py` and
`quick_reorder.py` exist for. It is not: a `quick_reorder -s` hill-climb over all fourteen
declarations kept **no** move, start and final both 0.9234.

`final == start` is also what the documented concurrent-run corruption looks like, so it was
checked rather than believed - three hand-made swaps of equal-weight pairs score **0.9194**,
**0.9153** and **0.9113**, all worse. The scoring is live, and our declaration order is already
a local optimum. The residue is therefore neither weight nor declaration order, which leaves the
class byte at `+0x18` - the part of `StkColorCmp` that is still undecoded.

So the earlier guess that "a slot-count difference is more likely source-reachable than a
pressure difference" was wrong in both directions: one difference was not real, and the other is
real but sits in the one input to the sort that has not been decoded.

## Two things that do not work

**Declaration order, when there are no ties.** `StkColorCmp` sorts by class and weight and uses declaration
order only to break ties, so where the weights are distinct the declaration order is simply inert. On
`renderDebugDataAiInfo`, moving both new locals to the top of the loop body and then swapping them against
each other gave byte-identical output three times over - `67.5 / 71.0` in every case. Permuting declarations
is worth trying only once `slot_weight.py` shows an equal-weight group.

**Forcing the compiler to duplicate a computation.** The original duplicates the whole argument setup in
both arms of one `if`/`else`, using `eax` in one arm and `edx` in the other - two separate computations the
compiler never merged. Ours hoists the common part above the branch. Three source forms were tried: the
expression written out inline in both arms, a shared local assigned before the branch, and a local declared
before the branch but assigned separately inside each arm. MSVC CSE'd all three. Whatever produces the
original's duplication is not expressible by moving that expression around, so this is a dead end to stop
pushing on rather than a defect to keep chasing.

## Structural similarity and the match percentage can move in opposite directions

Measured on `renderDebugDataAiInfo`, three source forms, each a full build and reccmp run:

| form | reccmp raw / normalised | mnemonic similarity | mix delta | frame |
| --- | --- | --- | --- | --- |
| committed baseline | **68.4 / 72.6** | 0.943 | 13 | `0x3f8` |
| index cached | 66.2 / 69.7 | 0.972 | 5 | `0x3fc` |
| index and element address cached | 67.5 / 71.0 | **0.979** | **3** | **`0x400`** |

The percentage is monotone *against* the structural measures across all three points, while the frame size
says the third form is the one that matches the original's locals. The mechanism is that adding a local
shifts every `[esp + N]` displacement in the function, and reccmp scores each of those as a mismatch until
the whole layout happens to line up - so a structurally correct change can cost points for as long as the
slot layout stays wrong.

The practical consequence is that **the percentage is not a safe objective for hill-climbing while the frame
size is still wrong**, and a drop of a point or two against a confirmed frame match is not evidence the
change was wrong. It also means a correct intermediate state can look like a regression, which is a reason
to record the frame size and the mix delta in the commit message alongside the percentage, not just the
percentage.

## The /GS cookie was costing every protected function its first instruction

This one is not a codegen subtlety, it is a build defect, and it had been capping a whole
class of functions below 100% for as long as `/GS` has been on.

**The signal.** `Text/FontSizeClass` has four functions that `structural_diff.py` calls
perfect - `delta 0`, same instructions in the same order, `kind 1.000` - and which all
scored *exactly* 96.0% normalized. Four unrelated functions stopping on the same number is
a shared cause, not four coincidences. `reccmp_report.py diff` on the smallest of them,
`getWidthOfWideText` at 27 instructions, named it on the first line:

```
-mov eax, dword ptr [StructResolver::Instance<unsigned int,12141088>::instance (DATA)]
+mov eax, dword ptr [__security_cookie (DATA)]
```

12141088 is 0x00B94220. Every `/GS`-protected function in the original reads its stack
cookie from that address; ours read the copy of `__security_cookie` that LIBCMT links into
our own `.data`. Two instructions per function - the prologue load and the epilogue
`call __security_check_cookie` - never matched, in *every* protected function in the
project. In a 27-instruction function that is 4%.

**The fix is a MASM absolute, which the project was already doing for data.** `src/symbols/data.asm`
already gives every game global an address with `EQU`, so the mechanism existed; it simply had
never been pointed at the CRT's own symbols. `src/symbols/crt-gs.asm` now declares

```
___security_cookie            EQU 00B94220h
___security_cookie_complement EQU 00B94224h
```

An absolute symbol makes `mov eax, [__security_cookie]` assemble to the literal address
rather than a relocation into our `.data`, and the instruction then matches the original
byte for byte. Verified in the linked image, not inferred: the built DLL contains **348**
occurrences of `A1 20 42 B9 00`, `mov eax, [0x00B94220]`.

**Two things have to come along with it, and both are load-bearing.**

*`__security_cookie_complement`.* Declaring only the cookie still fails with
`LNK2005: ___security_cookie already defined`. All three symbols live in one CRT object,
LIBCMT's `gs_cookie.obj`, so leaving the complement undefined pulls that object in on its
own account and brings its definition of the cookie with it. Defining all three means the
object is never linked and there is no duplicate - no `/FORCE:MULTIPLE` needed. (That flag
*does* make it link and was used to measure the upside first, but it is not a mechanism:
it silently keeps whichever definition came first.)

*`__security_init_cookie`, stubbed to `ret`.* This is a correctness requirement, not a
matching one. The real one generates a fresh random cookie and stores it to the cookie
variable - which is now 0x00B94220, *the game's own cookie*. Running it at our DLL's
startup would replace the value that every already-live game stack frame is going to check
when it returns, and those frames would take `__report_gsfailure`. The game initialises the
cookie in its own startup long before we are injected, so for us the right initialisation
is to do nothing.

**What is deliberately left alone.** The epilogue's `call __security_check_cookie` still
goes to our own copy. The game's is at 0x0057F755, but that reference is a *relative* call,
and a displacement computed at link time into a fixed foreign address is only correct while
the DLL loads at its preferred base - it cannot be relocated. Our copy is functionally
identical, and a differing call target is exactly what the normalized percentage forgives.

**Result.** Five of the fourteen functions in `Text/FontSizeClass` went to normalized
100.0: `getWidthOfWideText`, `renderMultilineWideTextUnk`, `renderSomeSpecificTextUnk` and
`renderWideText` from 96.0, and `wrapTextIntoLines` from 98.4. Raw percentages do not move,
and that is expected rather than disappointing - reccmp cannot *name* an address outside our
module, so it prints `<OFFSET1>` and still scores the operand as different, while the
normalized measure treats it as a resolver address and forgives it. The instruction is
nonetheless correct in the image.

The gain is not specific to this namespace. It applies to every `/GS`-protected function in
the project - any function with a local array - so it is worth re-measuring namespaces that
were previously parked just short of 100.

**Measured with a controlled A/B, because a build-level change deserves one.** Same 207-file
list (all of `AI/AICState` plus `Text/FontSizeClass`), same resolver state, toggling only this
one file:

```
207 functions: 200 identical, 7 improved, 0 worse
normalized 100 count:  181 -> 186
average normalized:    97.340 -> 97.432
```

`renderDebugDataAiInfo` also picked up 95.1 -> 96.3, so the fix reaches AICState too, not only
the namespace that exposed it.

**The change provably cannot perturb codegen**, which is worth knowing because it means an A/B
like the above can only ever come back "identical or better". `crt-gs.asm` is its own
translation unit and changes no `.cpp` compile command, and the compiled objects reference
`___security_cookie` as an *unresolved external* with none of the address bytes present - check
it with `grep -c ___security_cookie` on any `/GS` object. Only the link-time value of that
operand moves, so instruction selection, scheduling and register allocation are untouched. The
200 byte-identical functions are the confirmation.

**A warning about what is NOT a valid baseline.** The first attempt at this comparison used the
recorded percentages in `status/addresses-SHC-3BB0A8C1.txt` as the "before", and it reported 11
regressions and 37 improvements - all of it noise. Those numbers were recorded with a *different*
`cmake/openshc-sources.txt.local` (60 AICState files against this run's 193), and widening the
list changes cross-TU inlining enough to move real percentages in both directions, by as much as
46 points in one case. **Recorded status percentages are only comparable against the build list
they were taken under.** For any change that could affect more than one function, build the
control yourself.

**A note on regression-testing it.** Building every implemented function is not available as
a check: a list of all 860 `.cpp` files with a `FUNCTION:` marker does not compile, because
`AI/AIVState/aiPlaceAIVBuilding.cpp` references `Building::field240_0x2c8`, which does not
exist. That is pre-existing and unrelated, but it does mean the curated per-developer
`cmake/openshc-sources.txt.local` is the only build that works, and a project-wide before/after
has to be assembled from namespace-sized runs.

## Settled: renderMultilineTextUnk is an edi/ebx two-cycle, priced by c2.dll

58.7% looks like a badly wrong function and is not one. The frame is exact (`0x84` both sides,
all 18 distinct slot offsets matching), `kind` is 0.953, and `delta 8` is almost all scheduling.
The percentage is low because **one pair of values is swapped between two registers**, and that
swap renames 34 operands:

| | original | ours |
| --- | --- | --- |
| `this` | **edi** | ebx |
| `{_runXPos, possibleWidth}` | **ebx** | edi |
| `singleLineHeight` | esi | esi |
| `xPos` | ebp | ebp |

`esi` and `ebp` agree. It is a clean 2-cycle on `edi`/`ebx`, and `reg_scores.py` reads the whole
decision out of the running compiler.

**The two values are one unit on both sides.** The original computes `possibleWidth`
*destructively into `_runXPos`'s own register* at all three sites - `sub ebx, eax` at 0x4731ad,
`sub ebx, ebp` at 0x47321f and 0x4732a3 - then restores it with `mov ebx, ebp`. That is exactly
what the source says, because `_runXPos = xPos` follows the comparison, so `_runXPos` is dead and
its register is reusable. We coalesce the same pair; we just coalesce it into `edi`.

**The pick, with the cost array that decided it** (`--whyreg`, `--whycost`):

```
_runXPos -> edi
    eax   total   +2   PREF +1 by charWidth; PREF +1 by (temp)
...
this$GSCopy -> ebx
    ecx   total   -6   OWN -6 by itself
    edi   total   +4   PREF +4 by possibleWidth
```

`_runXPos` is served while `eax`, `ecx`, `edx` and `esi` are already consumed, so the class list
(eax, ecx, edx, esi, edi, ebx, ebp) hands it **edi** as the first free entry, at zero cost.
`possibleWidth`, coalesced with it, then carries an affinity for `edi`. Seven picks later
`this$GSCopy` is served, finds `edi` charged **+4** by that affinity and `ebx` at 0, and takes
`ebx`. Remove the +4 and `edi` ties with `ebx` at zero, ties go to the earlier class entry, and
`edi` (5th) beats `ebx` (6th) - the original's assignment. The whole 58.7% hangs on four cost
units.

**What actually sets the order, and the correction that matters.** The serve order is the
`+0x40` benefit, *not* the `+0x0c` spill cost. Read the wrong column and the function looks
reachable, because by `+0x0c` `this$GSCopy` (149) appears to outrank `_runXPos` (135). By the
column that decides:

```
wt+0x40   key+0xc   name
    112       392   length
    104       135   _runXPos      <- served first
     66       -65   this$GSCopy   <- served later
```

`_runXPos` outranks `this` by **38 units**, decisively rather than marginally. Note also that
`this$GSCopy` recurs later in the dump at wt 16 and 20: those are the colourer's re-scorings in
subsequent rounds, **not** additional regions, so they must not be summed. Summing them gives 102
against `_runXPos`'s 104 and invents a near-tie that does not exist.

For the original to put `this` in `edi`, its `this` had to outrank `_runXPos`. The benefit is a
block-frequency-weighted use count, and `_runXPos` genuinely has far more uses than `this` in any
source spelling of these semantics - `this` appears only as the `ecx` setup before nine member
calls, while `_runXPos` is read and written throughout both loops.

**Three levers tested, all refuted:**

| lever | why it should have worked | result |
| --- | --- | --- |
| `/GL` on the file and its four callees | the documented `ecx` lever; LTCG sees the callees do not clobber `ecx`, which should change `this`'s reference count | **58.7 -> 45.4**, much worse: it inlines the callees and rewrites the IR |
| one shared `possibleWidth` instead of three scoped ones | collapses three candidates each carrying an `edi` affinity into one | **byte-identical** (quick_diff 0.7492 either way) |
| hoisting the `/GS`-protected `_wordReceiver[64]` to function scope | the `/GS` shadow copy fragments `this`; a different protection scope might not | **byte-identical** |

So this is the pressure class after all, but now with a number on it: not "the allocator decided"
but "`_runXPos`'s benefit beats `this`'s by 38, which no spelling of equivalent code changes".
Left at 58.7%. The useful general lesson is the middle column above - `--whyreg` naming a single
`PREF +4` makes a function look one edit away from matching, and the benefit table is what tells
you whether any edit can reach it.

**Correction (next day).** The paragraph above says the serve order is the `+0x40` benefit and
that `_runXPos` beat `this$GSCopy` 104 to 66. The call graph read since (see "The two keys,
settled by the call graph") shows `Color` walks `InsertInList`, which sorts by **`+0x0c`**; `+0x40`
is what `SpillOrDefer` ranks by. The decision was still made in round one and still against
`this`: `_runXPos` keys **135** and `this$GSCopy`'s *first-round* key is **-65** - the +149 that
appeared to put it ahead is a split region from a later round, exactly the "re-scoring, not
regions" trap the paragraph warns about one line later, applied to the wrong column. The
conclusion is unchanged (and stronger: 200 units, not 38). The mechanism statement was wrong,
and the `--rankdiff` output quoted above labels the `+0x0c` column "benefit", which is what
started it.

## The two keys, settled by the call graph: `+0x0c` orders colouring, `+0x40` orders spilling

This document has flipped twice on which field orders the register candidates. The call graph
settles it, and both earlier readings were partly right about different things.

**The static evidence** (`call` scan of `.text`, names from c2.pdb):

```
@Color@4            10b0d155  call @Spillcosts@12          (and again at 10b0d2ab - rounds)
                    10b0d3aa  call @InsertInList@8          sorts by +0x0c desc, tie-break +0x44
                    10b0d37e  call @SpillOrDefer@12
                    10b0d471  call @ChoosePhysReg@...       walks the list
@SpillOrDefer@12    10b0d6e5  call @InsertByBenefit@8       sorts by +0x40
@OrderGlobregs@12   10b118c6  call @InsertInList@8
@StackPacking@4     10be8c8a  call @ColorStackElements@12   -> @colorElemental   (STACK SLOTS, not registers)
```

So: **`Color` colours in `InsertInList` order, which is `+0x0c` descending** (the spill-cost key
decoded earlier as `refs x count x 2^depth` per region). **`+0x40` is the benefit `SpillOrDefer`
ranks by** when a candidate cannot be coloured and something has to be spilled or deferred to a
later round. And `ColorStackElements` / `colorElemental`, whose names suggest a Chaitin-Briggs
colouring stack, are the *stack-slot* allocator - they hang off `StackPacking`, which is the
frame layout `slot_map.py` already models. A Chaitin-style stack is not how registers are
served here.

**The dynamic evidence agrees once rounds are respected.** `recruitHarrassingSiegeEngines` serves
`unitID` (key 44) at pick 5 and `tribeID` (key 36) at pick 11 - descending `+0x0c`, not
descending `+0x40` (12 vs 20, which would be the other way). `renderMultilineTextUnk` serves
`_runXPos` (key 135) before `this$GSCopy`, whose *first-round* key is **-65**; the +149 entry
that made it look like it should have won is a later-round split region. The decision was made
in round one, by 200 units, and the section on that function below has been corrected to say so.

### `+0x40` decoded anyway: `CmdLoadCost x 2^depth` per reference

`Spillcosts` writes both fields. Four sites for `+0x40`, two `add`/`sub` pairs (uses at
`0x10b10957`/`0x10b109c5`, definitions at `0x10b10f85`/`0x10b11007` with the signs swapped):

```
if CmdCanDirectSubstitute(tuple):  eax = CmdSubCost(...)      ; folds into the instruction
else:                              eax = CmdLoadCost(operand)   ; a load would be needed
[ebp+0x18] += eax          ; raw sum, unweighted
[ebp+0x24] += 1            ; reference count
[ebp+0x40] += eax * weight ; weight = 1 << loop_depth without PGO
```

`@CmdLoadCost@4` (0x10c23740) with `_Speed != 0` - every `/O2` build - returns **2**, or **1**
for an operand whose type byte at `+4` is `0xd`. `@CmdSubCost@8` (0x10c237c0) returns **0** on
every path read. The subtract side charges `2`, `6`, or `_regAvail[+0x18] + 3` by opcode class,
times weight. So the spill benefit is two points per depth-weighted reference that would
otherwise be a load, nothing for references that fold into their instruction, less a small
per-kind penalty. It does not multiply by the reference count the way `+0x0c` does, which is
why the two columns can rank the same candidates differently - and why reading the wrong one
produces confident wrong answers.

### What this says about `(temp)` candidates

The open question was why an unnamed `(temp)` in `renderMultilineTextUnk` sat above every named
local and consumed `eax/ecx/edx/esi` before `_runXPos` was served. By the right column it is no
mystery: that temp's `+0x0c` key is **552**, the highest in the function. Temps are CSE'd
subexpressions and go through the same `refs x count x 2^depth` as everything else; one used in
the innermost loop keys enormously. (Which subexpression it is cannot be read out of the
candidate record - temps carry no name - so the natural guess, the `_wordReceiver` address used
at depth 2 and 3, stays a guess.)

That answers "does expression shape control temp benefits" with a narrow yes. A temp's key is
a function of **the set of uses and their depths**, not of spelling. Naming a subexpression,
splitting it into three scoped copies, or hoisting a buffer declaration changes none of that -
which is exactly why three such variants came back byte-identical. What moves a temp is whether
MSVC treats two uses as the same subexpression at all, which is the "share exactly the prefix
the original shares" rule already recorded for `renderDebugDataAiInfo`. No second lever here.

## Block merging: what runs, what it costs to misread, and `merge_probe.py`

`structural_diff.py`'s POLARITY report says the original branches the other way round and
suggests swapping the arms. That was right for `aiGiveRaidInstructions` (+3.5) and would have
been wrong for `renderMultilineTextUnk`, where the flip was MSVC folding our two return blocks
together after allocation - the arms were already in the original's order. The two cases are
indistinguishable in the diff. This is about telling them apart without guessing, and it took two
corrections to get right, both recorded because both are easy to repeat.

**The call graph, from c2.pdb names and a `call` scan of `.text`:**

```
@FgDoLateFlowOptsOnce@20 ---+--> @FgTryTailMerge@16        0x10b2e1b0   pairwise tail merge
                            +--> @FgTryCommonTailMerge@8   0x10b306c0
                                     '--> @FgDoCommonTailMerge@20  0x10b307e0   common tail of all preds
@FgTryEpilogMerge@20 -------+--> both of the above again
@FgTryHeadMerge@16 -------------> @FgCompareMerge@12       0x10b2f700   head-merge comparison
```

Two merge *families*, both live for us. Each of the two "Try/Do" routines has exactly two exits,
which is what makes the whole thing instrumentable without decoding a predicate:

```
FgTryTailMerge        mov eax, 1  @ 0x10b2e6e5   merged      xor eax, eax @ 0x10b2e6f7   declined
FgDoCommonTailMerge   mov eax, 1  @ 0x10b30d73   merged      xor eax, eax @ 0x10b30833   declined
```

**Correction 1 - `_PogoFlag` does not select an implementation, it disables all of them.** Every
routine above opens with `cmp dword ptr [_PogoFlag], 1` and returns 0 on the `== 1` side. A first
reading had `FgCompareMerge` with the opposite polarity, which would have meant two mutually
exclusive implementations with one of them dead for us. It does not: `jne` skips *past* the
`xor eax, eax; ret` in all three. `_PogoFlag == 1` is PGO instrumentation, which has to keep
blocks intact for its counters, so it turns block merging off wholesale. Without a profile all of
it runs. The flag is printed on every probe run so this stays checked.

**Correction 2 - both families must be counted, or the tool lies.** The first version of the
probe read `FgTryTailMerge` alone and reported `renderMultilineTextUnk` as "20 attempts, 0
merged - a real source-shape difference, swap the arms". Wrong: in the same window
`FgDoCommonTailMerge` ran 17 times. The pairwise path declined everything and the common-tail
path did the folding. A single-routine reading of a two-family mechanism produced a confident,
specific, incorrect instruction.

**Two instrument pitfalls, since both bit here.** `cdb -cf` echoes every script line, so a
textual tag inside a breakpoint command is counted once in the echo - the first run reported
exactly 2 of everything, which was the echoed command plus the echoed error. Print `EV %d` with
a numeric id instead; the echo says `%d`, the hit says `3`. And a string nested inside a `bp`
command needs `\"` - plain quotes are "Malformed string", silently setting no breakpoint.

### `merge_probe.py`

```
python tools/compiler-internals/reg_scores.py FILE.cpp --find LOCAL      # invocation N
python tools/compiler-internals/merge_probe.py FILE.cpp --invocation N
```

Counts entries and both exits of both families inside the `GlobalRegAlloc` N..N+1 window (the
same per-function trick `reg_scores.py` uses; the late flow optimisations fall in the window).
Get N **in the same session**: it depends on the translation unit's template population, which
moves with the resolver state and compile command - `renderMultilineTextUnk` was #37 under one
configuration and #74 under another, and the stale number silently measured a different function.

Without `--invocation` the counts cover the whole translation unit and are dominated by the
resolver templates merging among themselves. Those numbers are meaningful only as a **difference
between two variants of the same file**, where the template noise cancels exactly.

### Validation

**Ground truth, by difference.** `countOccupiedPlayerSlots` was known to fold: the `else if`
form with two `++_sum` sites compiles to one `add eax, 1` per unrolled body. Whole-TU probe of
both variants:

```
                        || form     else-if form    delta
pairwise attempts         1653          1657         +4
pairwise merged            439           443         +4
pairwise declined         1214          1214          0
common-tail attempts       300           300          0
```

Exactly +4 merges for exactly 4 unrolled bodies, all pairwise, nothing else moved. That is the
mechanism confirmed quantitatively, and it also confirms the earlier reading of *why* the else-if
form matches: the body is larger at unroll time (two increment blocks), so the unroller stops at
x4 instead of x8, and tail merge then folds the duplicate back - once per body - in
FinalFlowOpts. The duplication exists only inside the window where the unroll factor is chosen.

**The live case.** `renderMultilineTextUnk`, invocation #74:

```
pairwise  FgTryTailMerge       attempts  20   merged   0   declined  20
common    FgDoCommonTailMerge  attempts  17   merged     2   declined   15
```

So the pairwise family rejected everything and the common-tail family did the work. The
polarity flip in this function is a merge artefact, as suspected from reading the streams, and
the instrument now says so directly instead of by inference.

### What `FgDoCommonTailMerge` compares (Ghidra reading, tentative)

Read from the decompilation of `0x10b307e0` while chasing `setDestinationForUnit`
(Map::Units::UnitsState), where the original has one `despawnUnreachableUnit` block that seven
failure paths reach and we keep three copies:

* It walks both predecessors **backwards** (`+0x10` is the previous tuple) and compares with
  `FgMdInstrsMatch`, skipping label/pseudo tuples (kind `0x1b`, opcode `0x300`). The walk stops
  at the first mismatch, and also - once at least one tuple has matched - at a kind `0x10`
  tuple, a kind `0x14` tuple, or a kind `0x12` tuple with `+0x30 == 0` whose opcode is outside
  `0x316..0x476` (bar `0x381`, `0x399`, `0x408`, `0x409`). Those look like block-boundary and
  call tuples, so the common tail cannot be extended upwards past them.
* The matched length is then sized with `decode` (bytes), capped at `_Speed ? 20 : 2`, plus the
  larger of the two blocks' `+0x1c` words (tail length already merged into them). A total of
  `<= 20` (for speed) declines the merge unless an earlier cut point was recorded.

In `setDestinationForUnit`, `tuple_dump.py --at final` shows our seven copies tuple-identical
from `mov ecx, this` to the end, and they differ only in the register that loads `unitID` for
the `push`. After the merge three copies survive, one per push register (`ecx`, `edx`, `eax`).
So the pass merged whole identical blocks and did not cut between the `push` and the call.
The original cuts exactly there (`0x53d63a`, after `push ecx`), and two of its predecessors
reach that point with the `push` hoisted into them by the head merge. A `goto`-shared block in
the source is not the answer either: it lowers the zero constant's key from 128 to about 56
(weight 34 -> 16), the constant loses `ebx`, and the function drops from 0.77 to 0.37 in
quick_gl. Unresolved.

## Block layout: one reverse-postorder pass, then tail merge and code motion

Asked while chasing `UpdateTannersWorkshop`, whose original places the bodies of states 1/3/5 and
2/4 after the state-10 arm, next to a shared tail that ours lays out differently. Everything here
is read from c2.dll (c2.pdb names) and checked on `tools/compiler-internals/layout_probes.cpp`
with `layout_probe.py`, which compiles a probe file with the project's flags and prints each
function's code with every branch target marked:

```
python tools/compiler-internals/layout_probe.py tools/compiler-internals/layout_probes.cpp --flow
python tools/compiler-internals/tuple_dump.py FILE.cpp --name FUNC --at prelower    # order right after the reorder
```

### The pass that decides the order, and its key

The order is set **once**, by `FgDFOReorderLoopRecog` (`0x10b26ca0`), which
`dop2_InitialOptsAndSetup` calls right after `FgBuildFlowGraph` - before the global optimiser,
lowering and register allocation:

* `FgThreadDFOAndFreeDeadCode` -> `GrInitDFOWalk` (`0x10b5cd30`): an iterative depth-first walk
  from the entry block. At each block it descends into the first unvisited successor in the
  block's successor list (`+0x0c`), and appends the block to a list when none is left: postorder.
* `FgChangeNextToDFOEx` (`0x10b281e0`): walks that list and `FgMoveBlock`s each block to the
  front, so the result is **reverse postorder**; the exit block is put last.

Nothing else reorders blocks: the only other caller of `FgMoveBlock` is `LgRemoveBreakBlocks1`
(loops), and the later callers of `FgThreadDFOAndFreeDeadCode` (`GoptRebuildFlowGraph`,
`LgBuildLoopGraph`, ...) only renumber and drop dead blocks. There is no frequency or weight key
without a profile (`_PogoFlag` is 0; the `PogoLayout*` / `PogoFg*` passes are the profile-driven
alternative), no sort by case value, and no loop-aware placement beyond what the walk gives.

The key is therefore **the order of each successor list**, and that comes from `FgAddAllArcs`
(`0x10b28910`). It walks the blocks in their physical order - the order the front end emitted,
which is source order - and for each block pushes onto the *front* of its predecessors' successor
lists: first an arc from every jump that references the block's label, then the fall-through arc
from the block before it. A successor list is thus ordered by the target's position, **latest
first**, and the walk explores the physically later successor first.

For a `switch` block `FgSortFlow` (`0x10b28b90`) re-adds the arcs: the default first, then
`FgCaseArcs` (`0x10b28c70`) recursing to the end of the case list and pushing on the way back, so
the first case of the list ends up at the front. Measured, the case bodies of a jump-table switch
come out in source order (which `switch_order.py` relies on); MSVC 8 uses a table even for five
dense values with two targets, so a switch is never the explanation for a compare chain.

### What it does to if/else chains

Reverse postorder with the later successor first keeps an `if`/`else if` chain in source order.
The exception is an arm entered by a **taken forward branch from a compare that is not the block
before it**, which is exactly what `a || b || c` produces:

```
cmp 1 / je A      <- A is later than "cmp 3", so the walk takes A first
cmp 3 / je A
cmp 5 / jne ELSE
A: ...  goto JOIN
ELSE: cmp 2 ...
```

The walk enters A from the first compare, before the rest of the chain, and everything that only
A reaches - in a state machine the join and all of the code after it - finishes first. A is
therefore laid out **after every later arm of the chain, immediately before the join**; a second
`||` arm, entered second, goes just before it. `orArms` in the probe file: the t2 and t1 bodies
come after the t10 arm, in that order. The same arms written as one `== n` test each
(`separateArms`) stay inline, and the identical copies are cross-jumped into the first one
(`cmp 3; je` into the state-1 body). So:

| source | where the body goes |
|---|---|
| `else if (s == 1)` | inline, after its compare |
| `else if (s == 1 \|\| s == 3)` | after the rest of the chain, just before the join |
| two such arms | the later one first: `..., B(2\|\|4), A(1\|\|3\|\|5), join` |
| identical separate arms | inline once; the later compares `je` into the first copy |
| `switch` with a table | case bodies in source order |

The block immediately before the join is the predecessor whose walk reached the join first, which
after a `||` arm is that arm, not the last arm of the chain.

### A block after the last `ret`: an early return folded into `||`

`queueNextBattleMusicSegment` (0x0047BF20): the original lays its "back to normal music" block out after the
function's last return, and the block tests the music state again although an early return on that state
stands right above it. Both come from one condition:

    if (state != 5 || (!inGameMenu && (view != X || !suspended))) {
        if (state == 5) { state = 1; }
        return;
    }

The first operand leads into the block too, where the inner test sends it straight to the return (c2 threads
the jump, so the listing still shows `jne <ret>` for it). Written as two separate `if`s the block is laid out
inline behind its test; a `goto` to a label at the end of the function, or the rest of the function as the
`if` arm and the block as its `else`, compile to exactly the inline code. So a redundant-looking re-test at
the head of a block is a sign of this form. It does not apply where the block is a switch case
(`setupBuildingData`'s outpost case), which is still open.

### Gotos: a labelled block goes where the walk first reaches it

`if (c) goto L;` gives a block of its own for the `goto`, physically right after the test, and the
next statement after that. The next statement is the later successor, so the walk explores it
first and the `goto` edge **last**. A block reached only by such gotos is therefore entered from
the first `goto` site the walk gets to after finishing everything else below that site. That is
usually deep in the code, so the block is laid out before everything the walk finished earlier,
which means **early**.

A test that jumps straight to the block has the opposite effect. Write `if (x == k) goto L;
...chain... L:` as `if (x != k) { ...chain... } L: ...`. The test's taken edge now goes to L itself,
and L is physically later than the chain, so the walk explores L first from that test. L and
everything only L reaches finish first, and the block is laid out **after** everything the chain
reaches. FgCodeMotion may then pull L's head into the first `goto L` left in the layout, as in
"What moves code after that".

Measured on `MenuItemActionHandler_InGameMenu_UnitSelectionAndControls` (`0x004348D0`). The
original lays the move-to-tile block (`moveToTile:`) out after all the cursor modes, with its head
code-moved into the first `goto` site:

* Before: `if (DAT_UnitsState.unitControlMode == 4) goto moveToTile;` came first and the mode chain
  followed. Ours put moveToTile after the first mode arm.
* After: the chain is wrapped in `if (DAT_UnitsState.unitControlMode != 4) { ... }`, with the
  moveToTile block written after it, so the test jumps to it directly. The block moved behind every
  mode: 61.1 -> 66.4%, kind 0.851 -> 0.951, delta 58 -> 45.
* Swapping arms inside the chain, so that the arm the original lays out first is written first,
  moves the rest of the chain the same way. Each such arm is an `if (a) {X} else {Y}` whose labels
  move with their statements. That and the follow-ups took the function to 68.0%.

The rule only moves blocks whose layout is decided by a `goto` edge. Over all the non-100
functions with a `goto` (excluding the ones `match103` owns):

* Only `UpdateTannersWorkshop` has a moved run at a label (the `blend` store).
* `renderMap`'s moved runs are not at labels.
* `computeBuildingCategoryEntryPointAndDestroyEarlierBuilding`, `discoverMapFiles` and
  `WindowMsgProcessingFunc` have no moved runs.

For Tanners, against the 2026-12 tree (81.6%, kind 0.882, delta 19):

| change | result |
|---|---|
| states 2 and 4 as one `\|\|` arm | 70.8%, kind 0.8955, delta 19 |
| same, state 0 reads `animationIndex` again instead of its local | 75.1%, kind 0.853, delta 22 |
| same, plus the per-state tails written out without gotos | 71.8%, kind 0.887, delta 21 |

In each case the dispatch now matches the original, but the state-0 index moves into a register.

### What moves code after that

Two late passes in `dop2_FinalFlowOpts` change what sits where (`FgDoLateFlowOpts`, then
`FgCodeMotion`), on code the global optimiser has already jump-threaded: `done = 1; goto J; J: if
(done)` becomes a jump straight into the then-block, so an arm that set a known flag no longer
falls into the join.

* **Tail merge keeps the earliest copy.** `FgTryCommonTailMerge` (`0x10b306c0`) takes the jumps
  that reference a label in list order and folds every later one into the first
  (`FgDoCommonTailMerge(later, first)`). Observed every time: the copy earliest in the layout keeps
  the code and the later ones jump back into it (`orArms`: the t10 arm's blend store jumps back to
  the decrement in the t9 arm; `writtenOut`: the t10 tail folds into the t6 arm). A predecessor
  that **falls through** into the join is not a jump and keeps its copy; the jumping ones then
  fold forward into it (`separateArms`: the t10 arm's blend store falls into the join and the t0
  arm's decrement jumps forward to it).
* **`FgCodeMotion` pulls the join up** when the instruction before it does not fall through - after
  threading, the `||` arm before it ends in a `jmp` - by moving the join's code, up to its first
  unconditional jump, into the place of the first `goto join` it handles (see "Code motion past a
  `ret`" below for its conditions). In `orArms` the join and the first part of its then-block land
  after the t9 arm's decrement.

### Levers, and Tanners measured

Which source changes move a body later: a `||` condition (after the rest of the chain) and arm
order (source order); nothing else in this pass - not a `default`, not loops or returns (no
weights; the return tail is `FgEarlyTailDup`'s business). Which copy of a shared tail survives
follows the merge rule above, so it is decided by layout position, not by where the label is
written.

`UpdateTannersWorkshop`'s original is `[..., state-10 arm, 2/4 body, 1/3/5 body, doneWithBlend
(edi = 1), blend store, join]`, the state-0 and state-9 decrements jumping forward into the blend
store. With the rule above no else-if chain of this shape gives that: the 1/3/5 body is entered
first from `cmp 1`, so it finishes before the `doneWithBlend` block and is placed after it; for the
original's order `doneWithBlend` would have to be reachable from that body or entered before it,
and neither holds for code that behaves the same. Tried, probe and full build:

| form | result |
|---|---|
| states 2 and 4 in one `\|\|` arm | 81.6 -> 75.1, kind 0.882 -> 0.878 |
| arms 1-5 bypass the join (`goto` into the done block and past it) | the blend store now falls into the join and the decrements jump forward, as in the original, but the 1/3/5 body moves after it: 81.6 -> 70.1, kind 0.882 -> 0.895, delta 19 -> 23 |
| `switch` (whole, or 1-5 with the chain in `default`) | jump table |
| inverted nesting (`if (s != 1 && ...)`) | join pulled into the state-0 arm |
| blend store after the chain behind a flag; tails written out per state | tails fold into the state-6 copy |

So the original's arrangement needs either a flow graph at reorder time that these forms do not
give, or a difference in the late passes; it stays open. Of the other functions looked at for this,
`UpdateTrebutchetBuilding`, `determineBuildingPlacementRotation` and `harassBuildingsWithSiegeAI`
have their bodies in the original's order (their differences are registers, frame and address
arithmetic), and `UpdateKillingPit`'s is a tail-merge direction: the original sends the switch's
default and the `frame == 0` path back into the first `updateBuildingGraphicsLayer; return` copy
of case -2. An early `if (frame == 0) { update; return; }` there adds a copy that is not merged
(121 -> 133 instructions), and `default: return;` changes nothing.

### Shared debug tails in a switch: which copy survives, and where the join goes

Asked for `processHelpRichTextTokens`. Each debug arm there ends in `charColor = 255; isPlain = 0;
PrintToDestination(...); textMemIndex += 2; textToRender.text = wideTextBuffer;` and then falls
into the code after the switch, `if (textToRender.value < L' ')` (the join). The original keeps the
print tail in the STRING arm, the last of the print arms. FONT, COLOUR, LINKCOLOUR, LINK, INCLUDE and
SOUND jump into it, and the join's head is laid out after the ENDLINK debug arm (`wcscpy`). Ours keeps
the first copy (FONT) and the join's head lands right behind it.

`tuple_dump.py --at final,preencode --lines` on the real function separates the two late steps:

* At `final`, before tail merge and code motion, the join's head (lines 608-615) sits after the
  TAB arm, the last case before `case 0`. TAB's non-debug path falls into it, and none of the debug
  arms do.
* At `preencode`, the print tails are merged into the earliest copy (FONT), and `FgCodeMotion` has
  moved the join's head to the place of that copy's `goto join`. That is the first `goto join` in
  the layout, because the PIC debug arms are merged into it as well.

Probes in the scratch files `tailprobe*.cpp`, read with `layout_probe.py --flow`: four
`if (mode == 1) { c = 255; pr(w, F, buf[idx]); idx += 2; t = w; break; }` arms, some
`wcscpy(w, S)` arms, and a loop body after the switch.

| form | survivor | join's head after |
|---|---|---|
| print arms 1-4, then `case 0: return` / default, join right after arm 4 at `final` | arm 4 (it falls into the join; arms 1-3 jump into its tail) | arm 4 (not moved) |
| arms print, print, copy, print, copy, plus a long arm 6 | arm 1 | arm 1 |
| same, arm 1 as `if/else` instead of an early `break` | arm 1 | arm 1 |
| same, the non-debug paths `continue` instead of `break` (c2 threads them there anyway) | arm 1 | arm 1 |
| print, print, copy, print with nothing after the last print arm | arm 1 | arm 1 |

So the rule observed: **a copy that falls into the join at `final` keeps the code. Otherwise the
earliest copy does, and code motion pulls the join's head behind it.** The probe confirms this,
and it explains ours.

The original's arrangement (survivor STRING, join after ENDLINK) needs a third case, where the
survivor is the last print copy and is still not the one the join is pulled behind. None of the
forms tried gives that:

* FONT and SOUND as early-break arms: 0.8270;
* STRING before ENDLINK: 0.8424, kind +0.003;
* STRING before FONT: 0.8226;
* a local index per print arm, so the tails differ until register allocation: 0.8267, survivor
  still FONT.

It stays open. The next thing to read is `FgTryCommonTailMerge`'s jump-list order on a probe whose
join is fed by a `wcscpy` arm *and* print arms.

### Commuted operands defeat CSE: making c2 recompute what the original recomputes

When the original evaluates the same expression twice and ours reuses the first result, write the second
occurrence with the operands of a commutative operator swapped. c2's common-subexpression matching compares the
operand trees as written, so `y + half` and `half + y` are different expressions to it. The value is then computed
again, and nothing else changes: no `volatile`, no extra local, no change in behaviour.

`updateGatePassagePathLinkage` (0x00499FA0) looks up `translationMatrix[row].addXgetTile` with `row = y + half`
for both tile pairs of the horizontal gate. The original reloads the row start for the second pair and keeps only
`row` live; ours kept the loaded row start. With the second lookup written `translationMatrix[half + y]` the
reload comes back, the instruction count matches (144/144) and reccmp goes 92.9 -> 95.8. A volatile read of the
row start also forces the reload, but it CSEs `row * 3` and folds `xEnd` into the load addresses (0.934 against
0.958); a volatile read of `row` itself turns it into a memory operand (0.869).

It needs an operator to commute. A load whose index is a plain variable is merged however the access is spelled:
in `chooseHusbandAndWife` the second `unitType` read written `unitID[this->units]`, `(this->units + unitID)->` or
`(unitID + this->units)->` compiles identically to the first, and in `traceAndCommitPathPlan` swapping the operands of
`BitFlagHelperForPathLinkage[dir] & PathLinkageLayer[tileUnk]` does not change which one is loaded into a register.

Use it wherever a status note says "the original reloads / recomputes X". Check that the two spellings really are
the same value (integer `+`, `*`, `&`, `|`, `^` only), and leave a comment, because a reader will want to undo it.

## Triage of every sub-100 function in AICState + FontSizeClass, and what it turned up

The point of decoding the allocator was never to fix functions one at a time; it was to know
which ones *can* be fixed before spending an afternoon on one that cannot. This is that pass,
run over all 21 functions below normalized 100 in the 207-file build (not the 51 the status file
suggested - see "Four stale 100s" below). Per function: `structural_diff.py`, then
`reg_scores.py --whyreg` for who holds which register, then `--invocation N` for the
first-round `+0x0c` keys of the two candidates in each swapped register pair.

**One rule fell out of it that is worth more than the list.** When two candidates are swapped
between two registers and their first-round keys are within a few units, one statement reorder
can flip them. When the gap is tens of units, nothing can. The gap is the triage.

### Fixed during the pass

**`decideOnTribeAttackLocation`: 68.8 -> 91.6 raw, 68.2 -> 85.7 normalized, one line moved.**
The swapped pair was `destinationX` (key 42, in `ebp`) against `targetPlayer` (key 40, in `ebx`)
- the original has them the other way round, and 2 units is one depth-1 reference. The source
had a store sandwiched between the two campground reads:

```cpp
int destinationX = ...playerDataArray[targetPlayer].campground.xEntry;
tribes[tribeID].targetBuildingID = 0;                       // <- between the two reads
int destinationY = ...playerDataArray[targetPlayer].campground.yEntry;
```

Moving the store above both reads: quick_diff 0.748 -> 0.960, register operand differences
58 -> 6. Two further variants (inlining the reads, a `tile` local before the call) were both
worse, so it stays there. The residue is `delta 2` - the `this` reload scheduled before the
argument computation in the original and after it in ours - and a volatile `eax/ecx/edx` chain.

### The work-list: reachable, in order

| function | now | signal | the lever |
| --- | --- | --- | --- |
| `recruitHarrassingSiegeEngines` | 73.2 / 64.5 | delta 0, `ebx<->edi` 14/11 = `tribeID` (36) vs `unitID` (44) | key gap 8; `unitID` is served first and takes `edi`. One or two depth-1 references moved would flip it. Untested. |
| `aiShouldAttackOrWaitForTeamCoordination` | 83.2 / 78.1 | delta 2, first structural difference at instruction 8, 5 register operands | small and structural-first; read the two mismatched instructions before anything else |
| `computeAttackPossibilities` | 89.7 / 85.7 | delta 0, different ORDER, a DUPLICATION report | statement order, untested |
| `updateAIStrengthState` | 97.2 / 83.3 | `kind 1.000`, same order, 12 register operands | pure register permutation, not yet analysed - `--whyreg _aicIndex` and read the gap |
| `smallestTribeOfUnitType` | 96.2 / 93.4 | same instructions, 3 register operands | tiny; same recipe |

### The stop-list, with the reason each time

| function | now | why no source edit reaches it |
| --- | --- | --- |
| `aiRecruitUnits` | 50.0 | settled earlier: zero-register idiom plus the recruitCount increment; both forms measured |
| `renderMultilineTextUnk` | 58.7 | settled: `_runXPos` (135) vs `this$GSCopy` (first-round -65); 200 units |
| `addUnitToSmallestBehaviourTypeTribe` | 80.1 / 59.1 | settled: frame +4, loop-depth lever measured and refuted |
| `sellExcessGoods` | 62.4 | two 2-cycles (`edi<->esi`, `ebp<->ebx`), each a named local against a *temp*; the named keys are -4 / -26 / -34 against `j` 88 and `amount` 104 - the temps are what win the callee-saved registers |
| `aiGiveRaidInstructions` | 62.0 / 63.3 | `this` (93, `ebp`) swapped with a temp in `ebx`; the polarity lever here is already spent (+3.5) |
| `chooseRandomBuildingID...` | 66.0 | delta 0, but the original computes the `buildings` pointer in the loop preheader *after* the `jle` guard and we hoist it above, which frees `ecx` and moves the tracker from `esi` to `ecx`; `[i]` indexing (0.83 -> 0.47) and a `for(...; i++, buildings++)` clause (-> 0.66) both worse |
| `playNervous2BikFromPlayer` | 76.0 / 75.0 | 25 instructions, delta 0; the original loads `aiType` before the countdown store, we sink it past the team compare. Three orderings of the source (early `aiIndex`, `currentPlayerID` first, load after the store) all **byte-identical** - the scheduler decides, not the declaration order. `structural_diff`'s "statement order, reachable" label is wrong for this one. |
| `sendWallPatrolUnitTribesToAIVLocations` | 77.2 / 69.4 | settled earlier: slot permutation, declaration order already optimal |
| `updateAIPlayerState` | 81.7 / 79.9 | settled: which constant gets the callee-saved register |
| `planToBuyWhenLowOnResource...` | 90.3 / 86.5 | settled: slot permutation |
| `renderDebugDataAiInfo` | 98.4 / 96.3 | settled; the cookie fix gave it the last +1.2 |

### Four stale 100s: header drift, not source

`countSiegeEngineUnits` (now 53.8), `teamIsWeakRelativeToEnemy` (90.1), `setTribe0x11...` (96.7)
and `someChatMessageSelection` (99.2) are all recorded as **100%** in the status file, all
committed as such on 2026-10-18 in #261, and all have **source identical** to that commit.
`countSiegeEngineUnits` is the clean case: `kind 1.000`, same instructions in the same order, a
pure `ecx<->edx` swap of two temps - and it calls nothing, so no resolver flip can be the cause.
Measured directly: data resolvers on or off, quick_diff 0.5385 either way. What *has* changed
since that commit is 22 struct headers under `Game/` and `Map/Units/` (909 lines, the upstream
Ghidra imports). A field that changes type or offset changes the address arithmetic, the
address arithmetic is the temps, and the temps are what swapped.

Two consequences. The status file's recorded percentages are only valid for the headers they
were measured against, and nothing re-measures a function once it reads 100 - so a Ghidra import
can silently regress any number of "done" functions. And the count of sub-100 functions I started
this pass with (51, from the status file) was wrong in the other direction too: with resolvers
on and the current headers, it is 21. **Re-measure the 100s after every upstream import.**

### Two tool verdicts to distrust

`structural_diff.py`'s "same instructions in a different ORDER - that is statement order, and it
is reachable" fired on five functions here. It was right for `decideOnTribeAttackLocation` and
wrong for `playNervous2BikFromPlayer` and `chooseRandomBuildingID`, where the reorder is the
scheduler's and no declaration order reaches it. The label should say *may be*. And its
DUPLICATION report pointed the wrong way on `countOccupiedPlayerSlots` (repetition from unrolling
read as repetition from branch arms). Both are counts without a cause attached; the cause is
what the second step - the register picks and their keys - is for.

## The work-list, worked: one fix, four measured stops

The triage above left five functions ranked by how reachable they looked. All five were taken to
the point of a measured verdict. One moved; the other four each refuted a specific, plausible
lever, and the refutations are worth more than the labels that sent us to them.

### `recruitHarrassingSiegeEngines`: 73.2 / 64.5 -> 85.0 / 84.7

The swapped pair was `tribeID` (key 36, ours `ebx`) against `unitID` (key 44, ours `edi`). Two
things had to be read correctly first. There are *two* `unitID`s in the source, and the one in
the pair is the `nonEuroRecruit` result, not the loop variable - the loop is byte-identical on
both sides, with its counter in the volatile `edx` and `edi` holding the constant `0x15` for a
16-bit compare. And the original assigns `tribeID` at instruction 31, before `unitID` exists, and
gives it `edi` - so the original *served* `tribeID` first.

The lever that worked was live range, not reference count. Moving the two tribe stores to after
the `addUnitToTribe` call:

```
ST1 ST2 call BEH   (as written)        0.7317
call ST1 ST2 BEH                       0.9358
ST1 call ST2 BEH   <- committed        0.9419
BEH call ST1 ST2                       0.8232
call ST2 ST1 BEH                       0.7317
uid read into a local before the call  0.8354
```

`tribeID` referenced after the call gains a region, outranks `unitID`, is served first, takes
`edi`. The residue is one instruction (the uid reload moved past the call) and a volatile
`eax/ecx/edx` rotation. Normalized went up twenty points.

### `aiShouldAttackOrWaitForTeamCoordination`: 83.2 / 78.1, stop

The original pushes `ebp`/`esi` at entry and `ebx`/`edi` only just before the loop, so its early
exits pop two registers fewer - that is the `pop +2`. Ours keeps the constant `1` in `edi` from
instruction 10 and reuses it for the early `cmp ..., edi` and `mov eax, edi`, which forces the
early save. The original uses immediates there and materialises `mov edi, 1` at the loop.

The obvious lever is to stop `int otherPlayerID = 1;` from being the first statement. Four
placements, all worse: in the `for` header **0.51**, assigned just before the loop **0.51**, after
the `aiType` check **0.81**, after the `requestState` check **0.61**. The side-by-side of the 0.51
variants shows why: with the shared constant gone the compiler moved the `playerID` *base* from
`esi` to `ebx` and still put the constant `1` in a register (`esi`) for the two early uses. The
constant is materialised because it has two nearby uses regardless of the loop; where the
declaration sits only decides which other value gets displaced.

### `computeAttackPossibilities`: 89.7 / 85.7, stop

The original takes the address of the `attackedPlayerID` field once (`lea edi, [eax+0x115e9d0]`)
before the first call and reloads `[edi]` four times; we fold the first use and share the other
three. `int* attackedPlayerID = &...;` reproduces the shape exactly - four `[edi]` reloads,
duplication count 4 = 4 - and scores **79.3 / 80.4**, ten points *down*. The pointer is formed
with `mov edi, esi; imul edi; add edi, G` where the original keeps the product in `eax` and
`lea`s, and the four reloads rotate through `eax/ecx/edx` differently. Matching the duplication
count is not the same as matching the code, and `quick_diff` had already said so (0.90 -> 0.79)
before the build confirmed it.

### `updateAIStrengthState`: 97.2 / 83.3, stop - with the mechanism named

Twelve operands `ebp` where the original has `ebx`, one value, same instructions, same order.
`--whycost` names the cause exactly:

```
_recruitProbDefensive -> ebp
    ebx   total   +6500   PIN +700 by (temp); PIN +800 by (temp); PIN +400 by (temp) ...
_totalRecruitProb -> ecx
    ebx   total   +2300   ... PIN +800 by aiRecruitUnitChoicePreference
```

The parameter is used three times: `(char)x == 0` at the top, `= x` as an int after the random
call, `(char)x == 0` again near the end. The two byte tests CSE into one byte-class temp that
lives across the call, and a byte-class value that must survive a call has exactly one legal
register on x86 - `ebx`. It pins `ebx` with `benefit x 100`, `_recruitProbDefensive` takes
`ebp`, and every later `ebp`/`ebx` choice follows.

Seven variants. Changing the casts (`unsigned char`, `!(char)x`, both tests, one test) -
**byte-identical**, four times. Reading the byte through `*(char*)&x` to take the address and
force memory residence - **byte-identical**, three forms; MSVC folds it straight back. The one
form that dissolves the pin, casting the *assignment* too so all three uses are the same byte
expression, scores 0.969 -> 0.994 on quick_diff and 83.3 -> 86.4 normalized, and is **wrong**: the
original assigns with `mov ebp, dword ptr [esp+0x20]`, a dword load, and the variant emits a byte
load that is one byte longer, shifting every later branch target by one. Raw stayed at 97.2 for
exactly that reason. Rejected. The original's compiler did not create the cross-call byte temp
from the same source, and no spelling of ours stops it.

### `smallestTribeOfUnitType`: 96.2 / 93.4, stop

Three operands, one visible difference: we store `smallestTribeID = 0` before the `aiType`
check, the original stores both zeros after it. Moving the initialiser below the check:
**0.961 -> 0.517**. Left alone.

### What the five say together

* **Live range beats reference count as a lever.** `recruitHarrassingSiegeEngines` moved on a
  statement reorder that gave a value a region after a call; `decideOnTribeAttackLocation` moved
  on a store moved out from between two reads. Neither changed what was computed.
* **A reorder that fixes the pair can displace a third value.** Three of the four stops failed
  because the compiler re-spent the freed register elsewhere (`esi` -> `ebx` for the base in
  `aiShouldAttack`, the frame in `smallestTribeOfUnitType`). Check the whole side-by-side, not the
  pair.
* **Matching a detector's count is not matching the code**, twice now (`computeAttackPossibilities`
  here, `countOccupiedPlayerSlots`' DUPLICATION earlier).
* **A byte-class value live across a call pins `ebx`.** New, named, and the first allocator
  mechanism found here that a source `(char)` cast creates directly. When `--whycost` shows a
  PIN by a parameter or a `(char)`-typed local, look for a second use across a call.

## The three branches: UnitsState, AIVState-leftover, PathFindingState-development

The same workflow applied to three branches outside AICState, with the measurement done fresh
(resolvers on, the namespace's own files as the build list) rather than taken from the status
file. These namespaces are in a different regime from AICState: `Map/Units/UnitsState` has 82 of
114 functions below normalized 100, averaging 76, with 29 under 60. The AICState pass was a
clean-up of a nearly finished namespace; this is triage of an unfinished one, and the useful
tools change accordingly - `structural_diff.py --all` for the ranking, a frame scan over every
sub-100 function, and the Ghidra decompile for the frame cases, because a missing local is
usually a *named* thing the decompiler already shows.

### `reimpl/UnitsState` - four commits

| function | before | after | what it was |
| --- | --- | --- | --- |
| `queueDisbandAndAttackCommand5Params` | 57.1 | **100.0** | store order |
| `selectionContainsCombatUnit` | 88.8 | **98.5 / 92.0** | a `bool` flag that the original keeps as `int` |
| `recomputeTroopValuesForPlayer` | 51.7 / 50.3 | 54.1 / 52.0 | `this->units` vs the global `units` split |
| `setDestinationForUnit` | 44.3 / 44.6 | 44.5 / 44.9 | word stores re-read the field |

**Store order, and a detector that cannot see it.** The five parameter-to-global stores were in
the wrong order. `quick_diff` reports 1.0000 for *every* ordering, because it collapses globals
to `G`; only reccmp's raw diff shows the displacements. But `quick_diff -s` keeps the `[esp+N]`
*load* offsets, and the loads follow the stores, so it does see the order - an exhaustive search
over all 120 permutations took eight minutes and found the plain `Param0..Param4` order at 1.0000.
Confirmed 100.0 by reccmp. Worth knowing: a first, hand-read ordering of the stores scored
*worse* (57.1 -> 28.6), because the scheduler reorders independent stores and the emitted order
is not the source order. Search it, do not reason it.

**`bool` vs `int`.** The original holds the flag in `esi` as a dword; ours was `bool`, which put it
in `bl` and changed every test and set of it. 88.8 -> 98.5 on the type alone. The residue is the
320-byte array sitting at the other end of the frame, which is slot ordering of a `/GS` buffer.

**`this->` vs global.** `recomputeTroopValuesForPlayer` had a frame 12 bytes short. The decompile
shows why: the original walks the unit array with *two* pointers, one relative to `this` for
`logicalState/dying/owner/isSelectable/unitType/...` and one absolute into the global for
`x/y/unitType-as-value/owner-as-index/uid`, plus the counter in a slot. Ours used the global for
everything, so there was one pointer and nothing to split. Routing the accesses the way the
decompile shows recovered two of the three slots (-12 -> -4). The third is the original spilling
its `this`-relative pointer, and writing the pointers explicitly as locals is byte-identical to
the indexed form - the compiler strength-reduces either way. Allocator; left at 54.1.

**Re-reading a field for a 16-bit store.** `setDestinationForUnit`'s original loads `units[].x`
with `movzx` and sign-extends from `ax` because it also stores that same load as a word
(`ladderExitXPosition = units[].x`); ours routed every use through an `int` local. Re-reading the
field for the word stores is the "share only what the original shares" rule and is correct, but
it is worth +0.2 here against a 0x14-vs-0x8 frame and a tail-merged early exit, and the
`(short)(ushort)` double cast - the type-based guess - is byte-identical to baseline. Ghidra and
our header agree `x` is `short`.

**Not taken, with the reason.** `processEntityDamageToUnit` (+12, three *extra* slots) and
`acquireShootTarget` (-4) are 300-line functions where the slots in question are real locals the
two compilers chose to spill differently - pressure class. `selectionContainsCombatUnit`'s array
placement, `createTribeFromSelectedUnits`' zero register, `changeDestinationByAmount`'s one copy
and `getFirstSelectedSiegeEngineID`'s one `jle` are all single-instruction scheduling or
allocation residues.

### `reimpl/AIVState-leftover` - nothing to commit, and one measurement artefact

38 functions, 7 below normalized 100, every frame exact. Four of the seven are a single
scheduling residue: one `mov ebp, [esp+0x10]` one position away (`findAppropriateGridLocation-
ForBuilding`, 99.3), two `lea`s swapped (`rotateAIV`, 97.2), a store moved across a `jle`
(`aiDecideOnNewBuildings`, 99.0). Nothing in the source reaches those.

**`aiPlaceFlag` (98.2 / 94.7) is done and the tool does not know it.** Its one differing line is

```
-mov ebx, dword ptr [ecx + I<EntityState>::instance+705348 (OFFSET)]
+mov ebx, dword ptr [ecx + cached+24 (OFFSET)]
```

Same instruction, a resolver address on both sides - with the data resolver on, `instance` is
our own `Instance<EntityState>::instance` object, 700 KB of it, and reccmp labels an address
705348 bytes into it by the nearest symbol it can find, which turns out to be some unrelated
`cached` static. The original's side gets the proper `instance+705348` label from our GLOBAL
marker, the two labels differ, and the normalized score - which forgives resolver addresses
only when it recognises them - docks it 5 points. Checked at the byte level: the original's
encoding is in the exe once and in our DLL not at all, so the displacement really is a DLL
address, exactly as every other resolved global is; this one is just mislabelled. A tooling
fix (label addresses inside a known instance object by that object) would reclaim it and any
other large-struct access like it.

`executeDefaultCastleAIV` (53.6, 971 instructions, delta 39, a `/GL` file) is the only real
work in the namespace and is a project on its own; not started.


### `reimpl/PathFindingState-development` - one commit, and the richest frame signal of the three

114 functions, 97 below normalized 100, average 71 - the least finished of the three - and
**13 frame mismatches**, nine of them +-4 or +-8, which is one or two locals each and the most
mechanical case the workflow has. The slot tables name them; the decompile usually says what they
are.

| function | before | after | what it was |
| --- | --- | --- | --- |
| `setWalkabilityBorderLogicLayerForSmallerMapSizes` | 99.2 / 92.3 | **100.0** | three zero-stores moved *before* the increment |

The original compares `searchGeneration` in memory (`cmp dword ptr [esi+4], 0x7d00`) straight
after incrementing it; ours loaded it into `eax` first because three stores to other `this`
fields sat between the increment and the compare in the source. Moving the stores *after* the
`if` made it worse (0.987 -> 0.971); moving them *before* the increment made it exact. The
scheduler places them between the compare and the branch either way; what the source order
decides is whether the compare can read memory.

**`findNextTileInExistingSearchThatIsModuloDistanceAway` (56.5, frame -8): the hoist is right
and not yet enough.** The original's two missing slots are `WalkLayer[tilesQueue[0]]` hoisted out
of the loop (compared against the current tile's `WalkLayer` each iteration) and `abs(dx)` held
across `abs(dy)`. Hoisting the first into a local recovers one slot (-8 -> -4), takes `delta`
7 -> 5 and the instruction count 60 -> 62 of 63 - every cause metric improves - and reccmp falls
56.5 -> 45.2 because the allocation reshuffles around it. The second local did not come from
reordering the `abs` terms. Not committed, because the frame is still not exact and the drop is
eleven points, but this is the function's next step and the hoist should be the first edit of it.

**Byte-identical levers, recorded so they are not retried.** `igniteFireAtTilesDistanceAway`
(+4: `_tile` appears as both a local and a temp) - declaring `_tile` inside the loop instead of
in a comma-assignment condition changes nothing. `pathPlanningForTribe` (-4) - the clamped
`unitCount` is a parameter overwritten in place, and giving it a local changes nothing either; the
missing slot is something else. `updatePathLinkageTileMapRelatedToSiegeTower`'s one moved `or`
is scheduling; so are `isTileInRangeOfKeepRange`'s `mov edi, imm` and
`updateWalkLayerAndAIPathCostLayer`'s `add edi`.

**Ranked but not opened:** `updatePathLinkageLayerAtTileForSomeLogicalReason` (-8: the original
holds the loop counter and one of the `BitFlagHelper` pointer temps in slots; the source is still
decompiler-shaped), `pathFindingWithBuildingsIncluded` (the original's `push ecx` frame is 4 bytes,
not 0 - slot_map does not count a `push ecx` frame - so the real difference is +4, one extra local
of ours), `commitUnitPathPlanUsingWalkLayer` (+4 at 19.9%, `__direction` is the extra),
`findBuildingAccessPoint` (+8: `__accessibleIndex` and `__validAccessPointsCount` where the
original has one counter), `setClimbBasedOnClosestClimbData` (75.7: the walking pointer is biased
to the field 4 bytes before the original's, `lea esi,[ebx+0x1288]` against `+0x128c`, and the loop
shape differs with it).

### What the three branches say together

* **The frame scan earns its place in unfinished namespaces.** In AICState every frame was exact
  and the scan was a formality; here 13 of 97 were off, nine by one or two locals, and the slot
  table plus the decompile named the local in every case that was opened.
* **Fresh measurement, not the status file.** UnitsState's 82 and PathFindingState's 97 sub-100
  counts are measured with resolvers on; the recorded numbers were taken under other
  configurations and are only comparable to themselves.
* **The near-done tail is almost all scheduling.** Of the functions above 95 on all three
  branches, one in five had a source lever (`bool` vs `int`, store order, a store moved across an
  increment); the rest are a single instruction one position away, and nothing in the source
  reaches that.


## The deep work: four PathFindingState functions, and the inline-assembly discovery

The branch pass left the sub-60 functions as "big, multi-defect, take them one at a time with
the frame signal first". This is that pass. Four functions moved, three of them by a mechanism
that no amount of C++ tuning could ever have reached.

| function | before | after | what it was |
| --- | --- | --- | --- |
| `tracePathPlanToDestinationViaUnoccupiedTiles` | 12.5 | **85.7 / 83.6** | the whole walk is handwritten assembly |
| `findSuitableSpawnLocationUnk` | 52.6 | **82.5 / 81.3** | the loop head is assembly too, and the indices live in parameter slots |
| `findLinkageBasedPathOrWalkRadius` | 50.5 | **79.7** | same |
| `findNextTileInExistingSearchThatIsModuloDistanceAway` | 56.5 | **66.1 / 65.6** | two source defects: a global written every iteration, and a result routed through a temp |

### `findNextTileInExistingSearch...`: the two missing slots were two source defects

The hoisted `WalkLayer[tilesQueue[0]]` recovered one slot (recorded in the branch pass). The
side-by-side of the result showed the other two differences were not allocation at all. Ours
stored the global `ALG_ResultTileIndex` on *every iteration* (`mov [G], ebx` inside the loop,
ours only) and compared it unsigned (`ja` against the original's `jg`); the original keeps the
counter in a signed local and writes the global once at the end. And the missing slot was
`local_10`: the original stores `0` to it at entry and the index into it on the found path
(`mov [esp+0x10], ebx`); ours routed the result through `iVar2` and assigned `local_10` after
the loop, so the compiler folded it into a register and materialised the zero late. A local
counter and a direct assignment on the found path: frame exact, 63 = 63 instructions, `delta 0`,
reccmp 56.5 -> 66.1. The remainder is an `ebx`/`ebp` 2-cycle between `_index` (key 34) and
`_dist` (key 38) - a 4-unit gap that four spellings did not move - plus epilogue volatiles.

### The inline-assembly discovery

`tracePathPlanToDestinationViaUnoccupiedTiles` sat at 12.5% with a frame of 0x18 against the
original's 0x3c - nine locals short - and the original's prologue was `push ebp / mov ebp, esp /
sub esp, 0x3c`. The file already carried `#pragma optimize("y", off)` with the comment "original
keeps an ebp frame", which got the frame pointer and nothing else. The body told the rest:

```
mov  ax, word ptr [ebp-0x30]        ; a 16-bit load no compiler writes for an int local
mov  dword ptr [ebp-0xc], 6         ; the direction stored as a constant...
mov  eax, dword ptr [ebp-0xc]       ; ...and read back three instructions later
add  dword ptr [ebp-8], 1           ; the step budget counted in memory
cmp  dword ptr [ebp-8], 0x190
mov  esi, dword ptr [ebp-0x24]      ; every layer base reloaded from its slot before each use
```

Every optimisation level was tried first - `("g", off)`, `("", off)`, `("gt", off)` - and all
made it *worse* (0.13 -> 0.05): the surrounding code (bounds checks, the `searchGeneration`
bump) is plainly optimised, so this is not a function compiled at `/Od`. It is a function whose
loop is an `__asm` block, exactly as `LinkageNeighbourAsm.hpp` already documents for three
siblings: MSVC keeps an `ebp` frame in any function containing inline assembly, and every local
the block names has to live in memory. The nine missing locals *were* the asm's operands.

Rewriting the loop as an `__asm` block mirroring the original instruction for instruction - x, y,
the tile and the walk layer kept in `ebx/ecx/edx/edi` across iterations, everything else
reloaded, the direction stored as a constant, the three-way compare on y then x - gave frame
0x3c = 0x3c, 182 = 182 instructions and 85.7%. The residue is two things: `_budget` and
`_direction` occupy each other's slots (`-8`/`-0xc`), which neither declaration nor
initialisation order moves, so it is weight-driven and the original's weights came from a shape
not reproduced; and the second early-return epilogue is laid out at the end instead of inline. A
mixed form - the budget loop in C with the asm as its body, to give the budget a depth-1 weight -
costs nine instructions and scrambles the slots (0.43). The pure-asm form is right.

**A scanner for the signature.** Over every sub-100 PathFindingState original: an `ebp` frame
without `and esp` alignment, `mov eax, 0` followed by `mov ax, ...`, 16-bit compares, and bases
reloaded from `[ebp-N]`. Exactly four functions carry it: `tracePathPlan...` and the three
`LinkageNeighbourAsm.hpp` users. The other 93 low scores on the branch are ordinary C++ problems.
It also corrected a mistake in the branch write-up above: those three macro users are **not** at
100 - a lookup had defaulted to it - they were at 50.5, 52.6 and 66.7.

### The two macro users: the loop head is assembly too

`findLinkageBasedPathOrWalkRadius` and `findSuitableSpawnLocationUnk` use the push macros for
the eight-neighbour expansion but had the loop *head* in C. The original's head is in the same
hand as the pushes:

```
mov  ecx, [ebp+0x10]        ; the read index - in the x2 PARAMETER's slot
cmp  ecx, [ebp+0xc]         ; the write index - in y's slot
mov  eax, [ebp+0x1c]        ; the depth - in continuePreviousSearch's slot
cmp  eax, [ebp+0x18]        ; maxIterations
mov  bx, word ptr [esi+edx*2]
add  bx, 1                   ; the distance kept in bx (and in findLinkage..., cmp bx, 0x320)
mov  eax, 0
mov  ax, word ptr [esi+ecx*2]   ; the row, zero-extended the asm way
mov  edi, _walkLayer / mov edx, _tile / mov esi, _linkage / mov bl, byte ptr [esi+edx]
```

Three consequences for the source. The read index is the `x2` parameter, so our `_readIndex`
local was the extra frame slot (+4 on both). There is no `_cLink` local - the original loads `bl`
straight from the layer - so the shared `MACRO_LINKAGE_EXPAND_NEIGHBOURS`, whose first three
instructions load `_cLink`, is not what these two functions do before the pushes; the pushes
themselves (`MACRO_LINKAGE_PUSH` / `_FREE`) match exactly and are reused. And `_curGen` and
`_cCardinalDistance` are dword slots written as words, so they are `int`s in C with `word ptr`
in the asm. With a function-specific asm head wrapped around the push macros and the indices
back in the parameters, both frames are exact and **every slot of both functions sits at the
original's offset** - twelve in one, thirteen in the other - without any ordering work: the
asm-named locals come out in declaration order. 50.5 -> 79.7 and 52.6 -> 82.5.

What remains in both is the C prologue around the `fillMemory` call: the original keeps `y` in
`edi` and `x2` in `ebx` across it and rematerialises the constant `1` in `eax`; ours parks the
`1` in `edi` and reloads the parameters. That follows from the original pushing `edi` at entry
and ours delaying the push past the first bounds check, which is the same early-exit layout
difference as the two functions above, and the same wall.

**`updateSeparateAreaTileMap` (66.7)** is the third macro user and is frame-exact, but its slot
layout is not: the original has *two* copies each of the `yQueue` and `tilesQueue` pointers
(`lea eax, [esi+0x6a380]` stored to both `[ebp-0x24]` and `[ebp-0x34]`), one per loop, where
ours has one local and two compiler temps. Its residue is ~55 slot stores and `esi`/`eax` renames
on top of a zero/one-register prologue (`xor ecx,ecx; lea ebx,[ecx+1]`). The duplicate pointer
locals are the next step for it; not started.

### What the deep work says

* **A function stuck below ~20% with an `ebp` frame and no `and esp` is probably inline
  assembly**, and the pragma that gets the frame pointer gets nothing else. The scanner above
  finds the rest in a minute; the LinkageNeighbourAsm header already said how to write them.
* **For asm-bound functions the frame is not a signal, it is the specification.** Every named
  local is a slot, in declaration order; getting the local set right got all 25 slots across two
  functions to the exact offsets with no tuning.
* **The remaining residues are all one class** - early-exit layout, which decides where `push
  edi` lands, which decides which value gets a callee-saved register across the first call.
  Four functions on this branch stop at the same wall, 80-86%.

### `updateSeparateAreaTileMap`: 66.7 -> 68.0, and the slot tiebreak the model does not have

The third macro user's residue was predicted above to be the duplicate queue pointers. Reading
the original properly, both sides have them: the asm-named `_tilesQueue`/`_yQueue` in slots, and
a second copy of each address that the C loop uses for `tilesQueue[0] = first` / `yQueue[0] = row`
and that gets spilled across the asm block (the block clobbers every register, so anything live
across it is spilled - which is also why `_first`, `_row`, `_rowEnd` and `_areaID` are all slots).
Ours has exactly the same sixteen slots. What differs is the *order* of two adjacent pairs:

```
                 original              ours
  -0x14 / -0x18  _cY  / _tile          _tile / _cY
  -0x28 / -0x24  queue-start copies    (ours puts them at -0x3c / -0x40, below everything)
```

Six source edits brought the other three ordering differences into line (`_readIndex` zeroed in
the prologue at function scope like the original, `forceUpdate = 1` set before the loop as well
as inside it, the row test as `_first >= *_rowEnd`, the cap as `>= 1000`): `row/rowEnd/readIndex`
now sit at `-0xc/-8/-4` exactly, instruction count 284 vs 281. 66.7 -> 68.0. The two pairs did not
move, and the reccmp diff is 182 lines of nothing but those four slots' displacements through the
asm block.

**What the pairs are not.** Not weight: the original references `_tile` 3 times and `_cY` 11,
identical to ours, and places them the other way round. Not declaration order: swapping the
declarations changes nothing (also tested on `_budget`/`_direction` in `tracePathPlan...`, where
neither declaration nor initialisation order moved them). Not first mention in the asm text: both
originals store `_tile` before `_cY` and still disagree with each other about which goes higher.
Not alphabetical (the layer pointers rule that out). Across the three asm functions, every slot
landed at the original's offset except exactly one adjacent pair per function plus, here, the
two compiler temps - so the frame model in `slot_map.py` (class byte, then `weight*1000/size`,
then declaration order) is right about everything except a final tiebreak among equal-weight
asm-referenced locals, and that tiebreak is what decides the last 10-15 points of all three.
Finding it is a c2.dll question (`StackPacking` / `ColorStackElements`, already located) rather
than a source one, and it is the single most valuable open item on this branch.

### The slot tiebreak, decoded: for small frames there is no sort, and the asm's def-set is name-hashed

`slot_probe.py` (tools/compiler-internals) traces the three c2.dll routines that decide a frame
and prints their state for one GlobalRegAlloc invocation. What it showed on
`tracePathPlanToDestinationViaUnoccupiedTiles` (invocation 204) rewrites the frame model for the
inline-assembly functions:

**1. `QSortColors` is conditional, and does not run for these functions.** `ColorStackElements`
(0x10beaef0) only sorts when the frame is larger than 0x80 bytes, or the function has a /GS buffer
(`Function+0xAC & 1`, or `Function+0x5c` with module flag 0x20000). A 0x3c-byte frame with no
array is handed out **unsorted**: slot order is purely the order of the element list, head at the
highest address (`-4`) and tail at the lowest. The `(class, weight*1000/size)` key of
`StkColorCmp` never enters. That is why `slot_map.py`'s key column explained the large frames and
the /GS functions and was silent on these.

**2. The element list is built by `AddStackElement` (0x10be9190), once per operand reference,
in tuple order.** `CollectStackElements` walks the final tuple stream, block by block, dst
operands then src operands, and calls `AddStackElement` for every stack symbol it meets. The first
call inserts the element after every element of smaller-or-equal size (so the list is size
ascending, FIFO among equals) with weight 1. Every later call adds 1 to the weight and moves the
element forward past the same-size elements whose weight is *strictly* lower, stopping behind the
first with weight >= the new one. Net effect: size ascending, weight descending, and among equal
weights **the element that reached its final weight first comes first**, i.e. gets the higher
address. Declaration order and initialisation order are nowhere in it (both re-tested: no change).

**3. An `__asm` block is one tuple whose operand sets supply the references, so each symbol counts
once per set, not once per mention.** The asm tuple (opcode 0x2ce) carries a points-at list that
`CollectStackElements` flattens as: the *def-set* as a nested set, then the *use-list* (every local
the block reads, in reverse order of first mention), then the def-set again. The def-set is not only
what the block itself writes: it holds every local that *any* `__asm` block of the function writes,
as long as that local is declared in a block that contains this one, wherever in that block the
declaration stands (see "A block scope moves an asm-written local" below). For the walk in
`tracePathPlan...` that is 4 + 17 + 4 = 25 references for 18 symbols. A local in the def-set
therefore gets +3 from the block if the block also reads it and +2 if not, whether the block writes
it or only another block does; a local the block only reads, and no asm block writes, gets +1. A
local's C-side references add 1 each before and after.

**4. The def-set is iterated in hash order of the symbol name.** The second def-set pass is the
*last* reference of every asm-written local that the C code does not touch afterwards, so their
relative order in it is the tiebreak among equal weights - and that order is not textual. Renaming
`_direction` to `_dirn` with no other change moved it from first to last in the set and flipped the
`_budget`/`_direction` pair into the original's order; swapping declarations or initialisations
did nothing. A synthetic file with one block writing 39 candidate names
(`scratchpad/var/nameRank.cpp`) gives the whole ranking in one probe run, and it is consistent
with every real function traced so far:

    _best _direction _count _found _distance _dir _cTile _tileIndex _facing _first _step
    _ppIndex _result _budget _links _link _dist _tileNo _areaID _cY _tile _way _course _walk
    _tilePos _dirIndex _readIndex _octant _dirn _heading _curTile _rowEnd _turn _radius _cX
    _moveDir _n _cLink _row

Earlier in this list = earlier last-bump = earlier in the element list = higher address, for
asm-written locals of equal weight whose last reference is the asm block. So the "tiebreak" is
our own choice of variable names, and the original's layout is recovered by picking names in the
right hash order - `_budget` before the direction local here, which `_heading` (or `_dirn`,
`_octant`, `_course`) satisfies and `_direction`/`_dir` do not.

Caveats: the ranking only orders *these* names against each other (a different name may land
anywhere, and two names can share a bucket), so a new name is confirmed with one `slot_probe.py`
run on the real function, not assumed. And this only governs equal-weight ties: a pair with
different weights is still a reference-count problem, and the trace shows exactly which references
each side has.

How to use it: `slot_probe.py FILE.cpp --find LOCAL` prints the invocation(s) whose frame holds
LOCAL; `slot_probe.py FILE.cpp --invocation N` prints the AddStackElement sequence with names,
tuple and nested-set markers, the final element list, whether the sort ran, and the colour records.

**Applied to the four functions (one build each, declaration swaps and a rename only):**

| function | before | after | what moved |
|---|---|---|---|
| tracePathPlanToDestinationViaUnoccupiedTiles | 85.7 | 94.5 | `_direction` -> `_heading`: def-set order now `_budget` first |
| findSuitableSpawnLocationUnk | 82.5 | 86.6 | `_tile`/`_cY` declared the other way round (they share a bucket, so the chain keeps declaration order) |
| findLinkageBasedPathOrWalkRadius | 79.7 | 84.3 | same swap |
| updateSeparateAreaTileMap | 68.0 | 91.9 | the swap the other way (its original has `_cY` higher), plus the asm locals initialised *before* the fillMemory calls so the two queue-pointer copies die in registers and are reloaded at the loop head - their second reference then precedes the asm's use-list and they land at `-0x24/-0x28` as in the original; `*_yQueueStart` stored before `*_tilesQueueStart` |

Every frame of the four is now at the original's offsets. What remains is the early-exit epilogue
layout in the first three (the known wall) and register choice for the constant 1 in the fourth.
The `_tile`/`_cY` case is the warning about the ranking: in the three macro users the pair's order
followed declaration order, which only happens when two names hash to the same bucket - the
`name_rank.cpp` ranking puts them adjacent for that reason, and the probe on the real function is
what settled each one.

**A block scope moves an asm-written local.** A local that any asm block writes goes into the
def-set of every asm block inside the block that declares it, so a local written by only some of
the blocks weighs more than its own references suggest, and moving its declaration within the same
block changes nothing. Declaring it in an inner block that holds only the asm that uses it does. In
`TextureRenderCore::renderUnitAnimationWithBlendingUnk` (`0x00451E00`: four asm blocks, a 0x1c
frame, so no sort) only the last two blocks write `columnOffset`. Declared at the top it weighs 10
(+2 from each of the four def-sets, +1 from each of its two use-lists) and takes `-4`, pushing the
three locals the original has above it (weights 7, 7 and 6) down one slot each. Declared at
function level after the `if` that holds the first two blocks, or just before the third, it still
weighs 10. Declared inside the `else` that holds the last two blocks it weighs 6, lands behind the
other three, and every local sits at the original's offset. This function is the only one the rule
has been traced on so far. One `slot_probe.py` run shows the weight; a build confirms the layout.

### The rule, as code: `simulate()`, `regime()`, and the regression tests

`slot_probe.simulate(adds)` replays `AddStackElement` over a recorded reference sequence and
`slot_probe.regime(frame, gs)` says whether `QSortColors` runs. `tests/test_slot_rules.py` holds
nine recorded c2.dll traces as fixtures (the four asm functions, the rename / declaration-swap /
split-block variants of tracePathPlan, and the 39-local name_rank run where the sort did run) and
checks that the simulation reproduces every recorded list element for element, that the rename
and not the declaration swap moves the pair, that list order maps onto `-4, -8, ...` when the
sort is skipped, and that the two `regime()` copies agree. No compiler needed:
`python tools/compiler-internals/tests/test_slot_rules.py`. If the rule is ever refined, a
recorded compile that stops replaying is the regression.

`slot_map.py` now prints the regime for the function and, in the list-order regime, shows the
bare reference count as the key and says that ties go by the position of the last reference.

**Sweep of the 60 AICState files (reimpl/AICState-leftover), same build A/B against a saved
baseline:** every sub-100 function with a frame already has the original's slot count, order
and reference counts (`aiRecruitUnits`, `sellExcessGoods`, `smallestTribeOfUnitType`,
`sendWallPatrolUnitTribesToAIVLocations`, `aiShouldAttackOrWaitForTeamCoordination`) - their
residue is register allocation, and `diff_triage.py` already said so (`alloc-only`). The one
FRAME mismatch, `addUnitToSmallestBehaviourTypeTribe` (0xc vs 8), is not an ordering problem:
the original keeps two locals in dead *parameter* homes (`[esp+0x1c]` a pointer iterator over
the tribe-ID row, `[esp+0x24]` the running minimum), which is `ColorStackElements` phase 2
sharing a local into a parameter colour. Rewriting the loop with the pointer iterator made it
worse (80.1 -> 77.3) and was reverted; what decides the sharing is liveness of the parameter,
i.e. where the last read of each argument sits, and that is the next thing to look at there.

### The early-exit epilogue wall: what it is and is not (first probes)

The residue left in `tracePathPlan...` (94.5), both `find*` asm functions and earlier
`decideOnTribe`/`aiShouldAttack`: the original's second guard pair has its `pop edi / pop esi /
xor eax, eax / ... / ret` inline as the fallthrough of its last test; ours appends that block at
the end and reaches it by three jumps. Everything else in the prologue is identical, including
the lazily placed `push edi` between the two pairs.

**Not `FgEarlyTailDup`.** It is called first thing in `GlobalRegAlloc` (0x10c0738c) under /O2
and copies the block *immediately before the exit block* into its predecessors when that block
starts with a label, holds at most two real tuples, none a call/asm, and `preds x tuples <= 8`.
`taildup_probe.py` shows it entering and finding `TAIL 0` on every function tried: the block
before the exit is an empty landing pad (label plus one pseudo tuple, kind 0x17 opcode 0x2f9),
so there is never anything to duplicate. The inline epilogues come from elsewhere.

**What the listing experiments say** (20 s each, `/FA` of the file alone, no debugger):

| guards written as | instructions | FALSE epilogues |
|---|---|---|
| 2 + 2 statements (ours, `tppA`) | 182 | pair 1 inline, pair 2 at the end |
| the pairs swapped (`tppI`) | 182 | first pair inline, second at the end - positional |
| `goto fail` to one `return FALSE` at the end | 176 | one, at the end; `push edi` moves to entry |
| either or both pairs as one `a \|\| b \|\| c` statement | 176 | one, at the end; `push edi` at entry |

So only the 2+2 shape keeps `push edi` between the pairs like the original, and in that shape
`merge_probe.py` counts exactly two post-allocation `FgDoCommonTailMerge` folds (R1+R2, R3+R4)
and nothing pairwise. The fold of the first pair keeps the fallthrough block in place; the fold
of the second pair ends up at the end of the function. `FgDoCommonTailMerge` does not create
blocks (it calls `FgTailMergeWithoutCheck` from two sites, 0x10b30ac7 / 0x10b30ae5, or inserts
a `newlabel` and retargets), so the second pair's survivor must already have been at the end
before the fold - i.e. the last guard's return block is placed after the body by something
earlier than GlobalRegAlloc, and the original's was not.

Next probes, in order: (1) the condition choosing between the two `FgTailMergeWithoutCheck`
sites (which of the pair survives); (2) a block-order dump at GlobalRegAlloc entry for tppA to
see whether the fourth return block is already last; (3) the front end's handling of a
`return` whose fallthrough successor is the main body - the one thing that differs between the
third and fourth guards is that the fourth is followed by the body.

### The early-exit epilogue wall, second session: the mechanism, down to the two folds

Tools: `blocks_probe.py` dumps the function's block list / tuple stream (kind/opcode per tuple,
tuple addresses) at chosen points; `--name FUNC` gates on the function's mangled name read at
`GlobalRegAlloc` entry (`poi(poi(eax)+4)` = "?name@Class@..."), because **GlobalRegAlloc
invocation numbers are not stable across runs** (433 and 425 for the same file: function order
depends on pointer values) - every earlier `--invocation N` probe risked landing on a neighbour.
`--passes` dumps at the entry of each late pass; `--scan` dumps every invocation.

Tuple legend read off the dumps: kind 0x18/0x2f4 OPENTRY, 0x19/0x2f5 OPEXIT, 0x1a/0x2f3 block
boundary, 0x1b/0x2f2 label, 0x12/0xf conditional branch, 0x12/0x10 goto, 0xf/0xe call,
0x16/0x2ce the `__asm` block (one opaque tuple), 0xd/* ordinary instructions (0x34 = the
materialised `xor eax, eax`, 0xba/0xb9 push/pop), 0x15/0x2d9 and 0x17/0x2f7-0x2f9 pseudo.

What happens to `tracePathPlan...`'s four `return FALSE` (2+2 guard shape, the only shape that
keeps `push edi` between the pairs like the original):

1. **The front end makes two kinds of return block.** `if (map == 0) return FALSE;` gives an
   inline block (fallthrough of the test). `if (399 < x || 399 < y) return FALSE;` gives a
   *labelled block at the end of the function*, the shared short-circuit target of both `ja`s.
   At GlobalRegAlloc entry the function has 16 blocks: BLK 4 (pair 1 inline), BLK 8 (pair 2
   inline), BLK 12 and BLK 13 (the two `||` blocks, after the body). `FgEarlyTailDup` sees only
   the empty landing pad before OPEXIT and does nothing.
2. **Prologue/epilogue insertion** (between `MscFixOpexitGoto` and the first
   `FgDoLateFlowOpts`) linearises the stream, places `push edi` lazily after pair 1, and adds a
   pop-edi exit stub (`label; pop edi; goto EXIT`) for the paths that pushed it. The gotos'
   16-bit field at +0x1c (what the merge code compares and propagates) is this exit-depth.
3. **`FgDoLateFlowOptsOnce` materialises `xor eax, eax` and `FgTryCommonTailMerge` folds
   identical `xor eax, eax; goto EXIT` tails**, pairing the exit block's predecessors in
   predecessor-list order, outer first: the earlier predecessor survives, the later one is cut
   to a jump (`newlabel` into the survivor, `TupReplaceBranchTarget`, `TupRemoveRange`).
   Observed, with tuple addresses: fold #1 cut pair 2's *inline* copy and pointed it at pair 1's
   *end* block; fold #2 removed pair 2's *end* block and moved its label onto pair 1's *inline*
   copy. The depth-1 predecessors are then re-routed to a pop-edi epilogue that is emitted at
   the end - which is exactly our `$LN3` and the 3 jumps to it.
4. The original's layout is what you get if pair 2's inline copy survives its fold. Same
   source shape, same compiler: so the input that differs is the exit block's predecessor
   order (or the weights `FgWeightFlowGraph` gives the copies), not the statements.

Listing experiments (20 s each, in `scratchpad/var/tpp*.cpp`, all against A = committed):
`[x||y],[map]` + `[destX],[destY||map2]` (M2) = A's layout; six simple `if`s (L), or any
pair-1 split (M1, M3): the pushes shrink-wrap per guard (`push esi` before test 1) - not the
original; `goto fail` (B) and `||`-collapsed pairs (C, D, E): one epilogue at the end and
`push edi` at entry. So the guard statements are A's; what is left is the predecessor order.

Next, if resumed: print the exit block's predecessor list (block+0x28 chain, `[edge+0xc]` the
branch tuple) at `FgTryCommonTailMerge` entry for A, and look at what `FgWeightFlowGraph`
(`FgTryEpilogMerge+0x55`) writes into the two copies' +0x1c words; then look for the source
property that reorders them (candidates: the order the front end emits the `||` block versus
the inline block, i.e. whether the `||` statement comes first or second in the pair).

### The early-exit epilogue wall, third session: an else-if chain with empty arms gets past it

Source shape, not predecessor order, turned out to be reachable. `findClosestEnemyByAreaAndRange`
and `findClosestAnimalStoreResult` (Map::Units::UnitsState) have the textbook guard pair
`if (x > 399 || y > 399) return 0; if (map[y * 400 + x] == 0) return 0;`. `blocks_probe.py` showed
the documented layout at GlobalRegAlloc entry: the map test's `return 0` inline (BLK 4) and the
`||` return as a labelled block after the body (BLK 21), with the end copy surviving the fold.
Every guard spelling tried (`||` merged into one statement, `goto`, nested `if`s, negated
conditions, `return _bestUnitID`) produced exactly that layout. What did not was moving the
body into the last arm of an else-if chain whose guard arms are empty:

```cpp
if (x > 399) {
} else if (y > 399) {
} else if (map[y * 400 + x] == 0) {
} else {
    /* body */
    return _bestUnitID;
}
return 0;
```

This gives the original's single inline `xor eax, eax` epilogue that both `ja`s and the map test
reach: 85.9 -> 98.8 and 72.1 -> 82.0 in reccmp. `x > 399 || y > 399` as the first arm does not
work (the `||` block goes to the end again); each test has to be its own arm.

The same shape fixes the related case where the original places a value-returning fall-out block
*last*: `if (A || B || C) { ... } return -1;` laid out with `return -1` in front of the body is
`if (A) {} else if (B) {} else if (C) {} else { return -1; }` followed by the body
(`handleUnitMovementWhenTargetingBuildings` 86.2 -> 100, `stopUnitIfNextToTarget` +1). Two
arms ending in the same `return 0` may also need that return written out in *both* arms: the
merge then keeps the copy the original keeps, rather than every path jumping back to the first
`return 0` epilogue of the function. Check jump *direction* with `quick_diff.py -d` /
`quick_gl.py -d`, which write `Lf`/`Lb` instead of `L`: a layout that differs only there scores
1.000 without the flag and ~97% in reccmp.

### Applying the workflow to a 1300-instruction function: `processHelpRichTextTokens` (70.2%, not solved)

What the c2 workflow gave in six builds, and where it stopped.

**Frame (`slot_probe.py --name`, `slot_map.py --end=0x46137c`).** Sorted regime (0x13c frame, /GS
cookie). `orig_body` stops this function 0x140 bytes early (its main switch's cases sit after the
first `ret` path, the jump table at 0x46137c), hence `--end`. With it the original has 30 slots
and we had 37 symbols for the same 28 dword colours. Mapping the original's slots from the
prologue stores and the reference sites gave the original's local set exactly:

* textMemIndex -316, leftPosition -312, local_134 -308, currentFontLineHeight -304,
  local_12c -300, textToRender -296, charColor -292, centerCurrentLine -288, local_11c -284,
  **one `i` for both character loops** -280 (14 refs; ours had two), local_114 -276,
  currentFontClass -272, local_10c -268, lineEndY -264, **a loop-1 `charIndex`
  (= local_114 + i, incremented) sharing its slot with loop-2's charYPos** -260, local_100 -256,
  centreActive -252, **local_f8 sharing with a hoisted `local_114 - local_11c`** -248, **one
  `width` for the PIC-HERE width, the TAB advance (30), the word width and the char width,
  sharing with positionToken** -244, local_f0 -240, currentLinkId -236, lineStartY -232,
  local_e4 -228, charXPos -224, imageCount -220, color -216, **one `wordLength`** -212,
  linkColor -208, wideTextBuffer -204, cookie -4.
* Our `textToRender` had c2 weight 22 (rank 4) where the original's rank is 6 (between 19 and
  17). Hoisting the five identical `textToRender.text = wideTextBuffer` of the PIC debug
  sub-switch to one after it gave exactly 18 and rank 6; the original keeps `textMemIndex += 2`
  per branch (each has its own `add ebx, 2`), hoisting that too cost 4 points (build 5).

**What did not work.** A shared debug tail after the main switch (one `textToRender =
wideTextBuffer`, normal paths `continue`) is what the original's *code* looks like (every debug
case jumps to 0x460777, every normal case to the loop head) - but it is c2's late tail merge
doing that, not the source: written that way, textToRender leaves the frame entirely and the
function drops to 41%. The shape that keeps the original's frame is per-case assignments.

**Where it ended.** Build 6 (`examples-processHelpRichTextTokens-frame-variant.cpp`): frame
identical to the original through rank 9, structural `kind` 0.835 -> 0.868, instruction count
+63, reccmp 67.9 against the committed 70.2 - the five weight-11 locals (i, local_114,
currentFontClass, local_10c, lineEndY) land in quicksort tie order and the loop-1/loop-2
temporaries take the -280 colour the original gives `i`; the rest is register allocation across
1300 instructions. Not committed. Next: break the weight-11 ties the way the original has them
(i above local_114: the original references `i` 14 times, ours 11), then the allocation.

## Tuples and operands, as the listing writer reads them - and `tuple_dump.py`

Everything above reads c2's state through a few fields at a few breakpoints. The retail
`c2.dll` turns out to carry the whole vocabulary needed to print its intermediate code the way
the `/FA` listing does, because the listing writer *is* in the retail build: `LiPrintInstr` ->
`MdPrintInstr` -> `MdPrintOpcode` / `MdPrintOperand` (`P2/x86/mdlist.c`). Reading those three
with the PDB names gave the layouts below, and `tools/compiler-internals/tuple_dump.py` uses
them to print one named function after every phase of the pipeline. The earlier claim in this
file that the retail build has "no internal dump switch" stands; what it has is the listing
writer plus its name tables, which is enough.

**Name tables in c2.dll.** `_Opcode_name` (0x10cdf220) is `char*[0x274]`, one mnemonic per x86
tuple opcode (`0xf _jcc`, `0x34 xor`, `0xb9 _epop`, `0xba _epush`, `0xc3 _movzxw`...).
`_Opcode_oprnum` (0x10cdfbf0) is the printed operand count per opcode and `_Opcode_dope`
(0x10ce1e60) a flag word, bit 0x800 meaning "print the src list before the dst list". The IL
opcodes start right after the x86 ones: `OPILLEGAL = 0x274`, `OPICONST 0x275` ... `OPADD 0x2a5`,
`OPCALL 0x2be`, `OPASM 0x2ce`, `OPLABEL 0x2f2`, `OPBLOCK 0x2f3`, `OPENTRY 0x2f4`, `OPEXIT 0x2f5`,
`OPPROLOGEND 0x2f7`, `OPEPILOGSTART 0x2f9`, `OP_LIMIT_ 0x314`, named by a 161-entry pointer
table at 0x10cebda8 (labelled `IlOpcodeName` in the Ghidra project; the strings sit in reverse
order in `.rdata`, `OP_LIMIT_` at 0x10cfcd00 up to `OPILLEGAL` at 0x10cfd47c, and nothing in the
retail code references the table). `_RegName` (0x10cec7b8) is 1-based: `eax ecx edx ebx esp ebp
esi edi`, then `ax..di`, `al cl dl bl ah ch dh bh`, segment registers, `GF0..` for x87.
`_CondCodeName` (0x10ce2b68) is in x86 encoding order. `tuple_dump.py --tables` reads all of
these out of a running compile into `tools/compiler-internals/c2_tables.json` (committed).

**The tuple** (struct `c2_Tuple` in Ghidra): `+0` next, `+4` opcode, `+8` kind byte (`0xd`
instruction, `0xf` call, `0x12` conditional branch, `0x14` switch, `0x15` side effect, `0x16`
`__asm`, `0x17..0x1b` pseudo/entry/exit/block/label), `+9` flags (bit 0: a real instruction -
`LiPrintBlock` counts only those), `+0xa` a word whose low 12 bits are the operand size and
whose low nibble, for `_jcc`, is the condition, `+0x10` prev, `+0x24` the label symbol of an
`OPLABEL`, `+0x28` the dst operand list, `+0x2c` the src list. A pseudo tuple's `+0x28/+0x2c`
hold other things; following them aborts a cdb script, which is why the dumper walks operands
only when flag bit 0 is set.

**The condition number is internal until the encoder.** The nibble in a `_jcc` tuple is *not*
the x86 condition code: `1 e, 2 ne, 3 l, 4 g, 5 le, 6 ge, 7 b, 8 a, 9 be, 10 ae, 11 s, 12 ns,
13 p, 14 np`. `EncCondCodes` (0x10b24d70) rewrites it through `_TupCCEncode` (0x10cec6e0)
inside `dop2_EncodeAndRelated`, after every phase a probe can stop at, so a dump showing `w=2`
is a `jne` and the 0x100 bit above it (`0x103`) is a flag, not part of the condition. The
siblings `_TupCCInverse`, `_TupCCChain`, `_TupCCExclude`, `_TupCCReverse`, `_TupCCUnsigned` are
the tables the optimiser uses to invert and combine conditions.

**The operand** (struct `c2_TupleOperand`) is a leaf tuple: `+0` next, `+4` opcode (`0x275
OPICONST`: value at `+0x18`; `0x276 OPSCONST`: symbol at `+0x18`, value at sym+0x24; `0x279
OPREG`: register symbol at `+0x1c`, its number at sym+0x1c; `0x27a OPLOCAL`: symbol at `+0x18`,
printed as `name[frame+off]`; `0x27b OPGLOBAL`: symbol at `+0x18`, a memory reference when the
byte at `+8` is 2 and `OFFSET name` otherwise; `0x27c OPBASED`: symbol `+0x24`, base operand
`+0x2c`, displacement `+0x28`; `0x27d OPINDEXED`: base `+0x2c`, index `+0x30`, scale `1 <<
(byte +0x14 & 0xf)`, displacement `+0x28` minus `+0x10`; `0x27e OPLOCALSCALED`, `0x27f
OPSCALED`, `0x280 OPSYMOFF`, `0x281 OPSYMSEG`, `0x282 OPSEGOFF`, `0x283 OPEXTERNAL` / `0x284
OPINTERNAL`: symbol at `+0x18`, a branch target's label symbol for INTERNAL, `0x286 OPPCREL`).
The printer's jump table is at 0x10c50cd8, indexed by `opcode - 0x275`.

**The symbol** (struct `c2_Symbol`): `+0` a name record (the string is at `poi(namerec+4)+1`),
`+4` the kind byte (1 register, 2 global register, 3 temporary, 6, 9, 0xe complex), `+8` an alias
that `LiPrintBeSym` follows first, `+0x1c` the register number or the temporary's id, `+0x24`
the frame offset. Function symbols differ: their name pointer is at `+4` directly. A symbol with
no name record prints as `tv<n>`.

**What `tuple_dump.py` prints.** One run compiles the file under cdb, gates on the function's
mangled name at `dop2_InitialOptsAndSetup` (the first phase that has the Function in `eax`), and
at the entry of each requested phase runs a script file (`$$>a<`, which has no quoting or length
problems) that walks the block list and prints every tuple and operand as raw fields; the Python
side renders them with the tables. Phases: `initial`, `prelower`, `codegen` (still IL, after the
global optimiser), `postlower` (x86 tuples, pseudo-registers), `regalloc`, `update` (registers
assigned), `postcodegen`, `finish`, `final` (before tail merge and code motion), `preencode` (the
final order) and `color` (stack layout). `--diff A B` prints a unified diff of two phases, which
is the question "which pass made this choice" answered in six seconds:

```
$ python tools/compiler-internals/tuple_dump.py src/.../RenderNoRushDisplayElementUnk.cpp --name RenderNoRushDisplayElementUnk --diff final preencode
-      cmp       ecx, 4
-      jne       L5
-      sub       esi, 240
-      jmp       L4
+      cmp       ecx, 4
+      je        L6a
...
```

Three cdb facts cost most of a session and are now encoded in `slot_probe.name_test()`, which
every name-gated probe shares: the default radix is 16, so `poi(@$t7+12)` reads at `+0x12`;
`.if` evaluates to false, silently, once more than three comparisons are joined in one
expression; and MASM expressions have no logical not. The gate therefore multiplies one
comparison per `r` command into a flag. The old 8-byte gate also matched the wrong function
(`?UpdateU` is the prefix of both `UpdateUnitLossSpeechFeedback` and its `_RelativeValueForGenie`
helper), and `blocks_probe.py` now uses the full-name gate too.

## The compiler the original was built with, from its Rich header

The linker version in the original's PE header is 8.0 and the Rich header lists the tools that
produced its objects (product id, build, object count). `tools/compiler-internals/rich_header.py`
decodes it:

```
0x6d  build 50727  x170   0x6e  build 50727  x100   0x7d  build 50727  x38
0x7c  build 50727  x1     0x7e  build 50327  x1     0x78  build 50727  x1
0x5f  build  4035  x18    0x5d  build  4035  x27    0x69  build  2067  x15
0x04  build  8447  x48    0x30  build  9044  x1     0x01  (imports)    x149
```

What the 14.00 ids mean was **measured with the bundled toolchain**, not taken from a published
table: a one-line `t.c` / `t.cpp` compiled with and without `/GL`, a one-line `g.asm` through
`ml.exe`, each linked alone into a DLL whose Rich header was then read back (and `@comp.id` in the
plain objects with `dumpbin /symbols`):

| id | produced by | in the original |
|---|---|---|
| 0x6d | `cl` on a `.c` file (C, no `/GL`) | x170 |
| 0x6e | `cl` on a `.cpp` file (C++, no `/GL`) | x100 |
| 0x71 | `cl /GL` on a `.c` file | - |
| 0x72 | `cl /GL` on a `.cpp` file | - |
| 0x7d | `ml.exe` (MASM 8.00) | x38 |
| 0x78 | `link.exe` itself | x1 |
| 0x7a | the `.exp` object `/export` creates | - |
| 0x7c | one object, almost certainly `cvtres` (the resource section); not tested | x1 |

So the original's compiler is exactly this project's (14.00 build 50727; SP1 is 50727.762, the
header carries only the major build), and **no object in it carries the `/GL` ids** - every one
of the 270 C and C++ objects was compiled without link-time code generation. The 38 objects at
0x7d are assembler output, which is what the statically linked CRT contributes (`memcpy`,
`strlen`, `_alldiv`, `_chkstk`, `_ftol2` and the rest of `libcmt`'s `.asm` sources); the 170 C
objects are mostly the CRT too. The 13.10 objects at build 4035 and the older ids are
third-party libraries.

This contradicts the earlier reading, reported in the session that wrote this section, that 0x7d
was the LTCG C++ compiler and that one object in six was `/GL`. That reading came from a published
product-id table and the table was wrong for this id. The consequence for matching: the `ecx`
reuse that `AGENTS.md` and the cheat sheet attribute to LTCG cannot come from `/GL` at the
translation-unit level. The cause is that caller and callee were compiled in the same translation
unit - measured, with the c2 routine that does it, under "The /GL conundrum" at the end of this
file. `cmake/compiler-flags-gl.txt` is a workaround that reproduces that layout's effect, not
evidence of how the original was built.

## The eleven functions `origin/main` records below 100%

The status file on `main` lists eleven entries below 100%. Measured fresh (resolvers on, the ten
`.cpp` files plus `paths.cpp` as the build list - `discoverMapFiles` does not link without it),
with the phase dumper and the probes on each. The eleventh, 0x584026, is `_WinMainCRTStartup`,
the CRT's own entry rather than a game function, and is out of scope with `REIMPLEMENTED_CRT=0`.

| function | raw / norm | class | verdict |
|---|---|---|---|
| `parseHlp` | 99.3 / 95.5 | allocation | two `[edx+ecx]` vs `[ecx+edx]` base/index flips in the `intArray1[textIndex][i]` loop; `*(i + p)`, `i[p]` and the committed `p[i]` compile byte-identical (quick_diff 0.9708), so the lowerer decides it, not the source. The normalized score is also docked by the cookie *label* (`Instance<unsigned int,12141088>` vs `__security_cookie`) - a reporting artefact, the bytes are right. Stop. |
| `playRandomBackgroundMusicUnk` | 97.5 / 78.0 | RET | one early-return block placed inline where the original has it at the end; the source already carries the measured trade-off note. Not retried. |
| `playUnitSelectSpeech` | 94.1 / 93.8 | order | the original pops `esi` *before* the last call's two pushes (`call; pop esi; push 0xb; push eax; mov ecx; call; ret 4`). That byte shape occurs exactly once in the whole executable - in this function. Four source forms (`return` of the call, nested call, a direct method call that bypasses the resolver helper, committed) are byte-identical at 0.9412; building caller and callee with `/GL` leaves it at 94.1; forcing `_PogoFlag=2` across `MdmInsertEntryExit` (so `PogoMdOptSuperBlock` could shrink-wrap) changes nothing; and `PpCallRetToJmp`, the only pass that hoists pops past a call, refuses at its size check (callee 8 bytes, caller 4) and only ever produces a `jmp`. Unexplained, with every lever this file knows measured. Stop. |
| `discoverMapFiles` | 89.7 / 89.7 | mix 15 | two extra `text$x` entries and two extra `xor; call` runs - the EH funclets and destructor paths of the `std::string` returned by value from `paths_getDocumentsMapsFolderString`, whose own file must be in the build list (LNK2001 otherwise). The status remark already names the RVO dependency. Not opened. |
| `RenderNoRushDisplayElementUnk` | 88.5 / 69.1 | order | `delta 0`; the four pairs of equal-bodied `else if` arms (`4`/`3` both `-240`, `10`/`11` `-560`, `12`/`13` `-880`, `8`/`7` `-400`) are folded by `FgDoCommonTailMerge` in `dop2_FinalFlowOpts` - the dumper shows all eight arms separate at `final` and merged at `preencode`. Ours keeps the **later** arm's copy and the earlier jumps forward; the original keeps the earlier and the later jumps back (`cmp ecx, 7; je -0x5d`). `optimize("t")` is identical (0.9054), `optimize("s")` 0.531, `optimize("y", off)` 0.777, a `switch` 0.853. The fold direction is the predecessor order at merge time, and no source form found reverses it. Stop. |
| `updateAmbientSoundStream` | 86.2 / 82.4 | mix 1 | before this session the tools reported two false duplicates here (x87 operand spelling and indexed local-array slots, see below); with those fixed it is one missing `jmp` plus an `edi`/`ebp` two-cycle, ratio 0.8945. The `jmp` is the loop shape the source comment at line 193 already describes as unreproduced. |
| `UpdateUnitLossSpeechFeedback` | 84.4 / 64.7 | mix 1 | one `jmp` fewer; the first structural difference is at instruction 12 (the four guards' shared far exit) and the first register difference at 226 - a closed six-register cycle covering 36 of 37 operands, so the registers are the symptom. The original also sums `hist[4]+[5]+...+[9]+[3]` where ours goes `[3]+[4]+...`, a loop-unrolling association order. Untested. |
| `getCurrentResourceCoreNameUnk` | 83.0 / 80.9 | mix 4 | an `esi`/`edi` swap that moves `push edi`. `reg_scores.py` shows an **exact key tie**: `basenameLength` 44 (id 0x2f) against the `G - basenameStart` pointer temporary 44 (id 0x2d), broken by symbol id in our favour and the other way in the original. A counted loop (0.556), `do/while` (0.815 = baseline), an explicit destination pointer (0.815) and declaring the length before the increment (0.815) move nothing. The tie-by-id class is the one this file calls unreachable. Stop. |
| `processHelpRichTextTokens` | 69.4 / 70.3 | mix 77 | settled on this branch, see the case study above. |
| `renderMultilineTextUnk` | 58.7 / 59.6 | mix 8 | settled above: `_runXPos` outranks `this$GSCopy` by 200 key units. |
| `_DllMainCRTStartup` | 0.0 | - | not a game function. |

So none of the ten moved, and that is the finding: every one of them is already at the point
where the remaining difference is decided inside c2 by something the source does not state -
a predecessor order, a symbol-id tiebreak, a base/index convention, an epilogue placement this
compiler build cannot be made to produce. The two that are structurally open
(`UpdateUnitLossSpeechFeedback`, `discoverMapFiles`) are also the two not opened here.

## Tool defects found along the way, now fixed

Measuring the functions above exposed defects in the measuring tools themselves, each of which
had been producing confident wrong signals:

* **`quick_diff.py` x87 operands.** MASM writes `fmulp ST(2), ST(0)` and `fmul QWORD PTR
  __real@3fb0000000000000`; capstone writes `fmulp st(2)` and `fmul qword ptr [0x5b1234]`. Our
  side was never normalised, so every floating-point instruction mismatched and
  `structural_diff.py` reported "the original computes `fmulp; fdivp` twice, we compute it 0
  times" for `updateAmbientSoundStream` - the code was identical. The replacement order also
  mattered: `WORD PTR` before `QWORD PTR` leaves `Qword ptr` behind. Ratio 0.8201 -> 0.8663.
* **`quick_diff.py` indexed local-array slots.** `_arr$[esp+edi*8+112]` was stripped to
  `[esp+edi*8+112]` instead of adding the slot's `_arr$ = -84`, so every element access of a
  local array carried a wrong displacement and read as a duplicate the original "does 3 times
  and we 0". Ratio 0.8663 -> 0.8945, and the false DUPLICATION reports vanished. Any function
  with a local array indexed in a loop was affected.
* **Free functions.** `quick_diff.py`, `slot_map.py` and `pogo_probe.py` required
  `Class::name(` after the marker; `RenderNoRushDisplayElementUnk` and
  `UpdateUnitLossSpeechFeedback` were skipped by `structural_diff.py --all` with an
  `AttributeError`. The scope is now the innermost enclosing namespace.
* **`quick_styles.py` ties.** The committed source was not a candidate, so a variant that
  merely tied it was copied over the source and left there. It is now scored as `_original`
  and kept on a tie.
* **`pogo_probe.py`** had the worktree root hard-coded to `OpenSHC-2` and so measured a
  different checkout; it derives the root from its own path now and takes `--around ENTRY RET`
  to bracket any routine, not only `Spillcosts`.
* **Name gating** in the probes compared 8 bytes (see the cdb facts above).

`diagnose.py` (in the batch directory) runs the measuring tools in the order this file argues
for - switches, frame, instruction mix, triage flags, detectors - and ends with a verdict and
the next command, so the first step on an unknown function no longer needs this file open.

## The /GL conundrum: how the original's compiler knew a callee's registers, and the file layout it implies

The project has carried a list of files compiled with `/GL` (`cmake/compiler-flags-gl.txt`) because some
callers keep `ecx` live across a call in the original where ours reloads it: ours compiles `this` into
`esi` around the call (`push esi; mov esi, ecx; call; ... mov ecx, esi`), the original just calls. `/GL` on
caller and callee reproduces the original. The CMake comment asks the right question - "perhaps they had
multiple implementations per cpp file, but we need more cases to prove this" - and the Rich header (above)
removes the LTCG explanation outright: no object in the original was compiled with `/GL`. This section is
the proof, the mechanism in c2, and the layout that follows.

### The mechanism in c2

`LoAddCallScratchRegs` (0x10c3f5f0, lowering) appends to every call tuple the registers the call kills. For a
direct call it looks the callee symbol up: if the symbol is a function defined in this module (flag 0x4000 at
sym+0x37), has a function record (sym+0x88) that is its own, and that record carries a register set at +0x60,
then only the *volatile registers in that set* are killed; otherwise every volatile register is. The set at
+0x60 is what `MscCollectUsedRegs` (0x10ba2030) gathers after the callee has been through register
allocation: every register any real instruction of it writes. Three things follow and all three measure:

- The callee must be compiled **in the same translation unit**. Our one-function-per-file layout can never
  satisfy that; `/GL` does, because under LTCG the whole program is one module at link time.
- Source order inside the unit does not matter: c2 compiles a unit **bottom-up**, every function after the
  functions it calls (`order_probe.py`: a unit written as `A::top B::top C::top A::mid ... C::leaf` is emitted
  as `A::leaf B::leaf C::leaf A::mid B::mid C::mid A::top B::top C::top` under `/O2`, and in source order
  under `/Od`). So the record of the callee always exists when the caller is lowered.
- An `inline`-declared callee (a body in a header, in-class or `inline` out of class) does **not** qualify
  even when the compiler decides not to inline it; the flag test above excludes it.

### Measured

`tu_merge.py CALLER.cpp CALLEE.cpp` writes three scratch files - the caller alone, the callee's body pasted
above it, the callee's body pasted below it - and runs `quick_diff.py` on the caller in each (no `/GL`
anywhere; the callee's resolver on, so the call is direct):

| caller -> callee | callee in another file | same file, callee first | same file, callee after | callee `inline`, same file |
|---|---|---|---|---|
| `copyData` -> `copyData_0x100/0x010/0x001` (asm bodies) | 0.4615 | 1.0000 | 1.0000 | - |
| `updateMoatCountdownTimers` -> `recountTotalOwnedMoats` (plain C++) | 0.5128 | 1.0000 | 1.0000 | 0.5128 |

`copyData.cpp` on `main` already holds its three callees after the caller, which is why it was in the `/GL`
list *and* matched: the list entry was never doing anything for it. The remaining 0.0385 of the
`updateMoatCountdownTimers` baseline was two `quick_diff` artefacts, fixed in passing: a struct offset
above 0x400000 (`TileMapState::moats` at +0x50087f) was collapsed to `G` on the original side only, and MASM
spells a plain `ret` as `ret 0`.

### The layout of the original, read off the image

Bottom-up emission has a fingerprint: inside one unit every callee sits at a **lower address** than its
caller. The linker then keeps objects in command-line order (`order_probe.py` links three objects and the
map file shows each object's functions contiguous, in the order the compiler emitted them). So:

- `tu_layout.py calls` takes every `MACRO_CALL` in the reimplemented sources with a resolved callee: 1349
  pairs, 952 with the callee below the caller. Within 64 KB of each other the split is **595 below against
  36 above**; chance would be even. The 36 are the unit boundaries (help/menu code at 0x45d000-0x465000
  calling the string helpers at 0x46b000; everything calling `SoundSystem` at 0x47a000; AIV placement at
  0x4ed000 calling `TileMapState` at 0x4f9000).
- `tu_layout.py units` stabs every upward interval with the fewest cuts: the reimplemented part of the
  image needs **at least 11 units**, and the segments are large and mixed - 0x4f9980-0x5369f0 holds
  `TileMapState`, `UnitsState`, `TribesState` and `TroopValueState` (543 functions, 10 classes);
  0x4680c0-0x479a60 holds `ResourceManager`, `PencilRenderCore`, `UserTextHandler`, `TextManager`,
  `GameCore`, `LowLevelMemory` and more (242 functions, 25 classes). The cuts are lower bounds: a downward
  call says nothing, so a printed segment may still be several files.
- `tu_layout.py runs` shows the same thing as repetition: around 0x466000-0x475000 the sequence
  WindowAndDirectDraw, MouseState, PencilRenderCore, UserTextHandler, FontSizeClass, TextManager, RNG,
  LowLevelMemory, GameCore, ResourceManager, BitMapState, DecoderState repeats three to four times. Each
  repetition is one call-depth level of one unit: `copyData_0x100` (leaf) at 0x46aba0, `copyData` at
  0x471830, `encodeData` (calls `copyData` and `doImplode` at 0x4724c0) at 0x473c10.
- `tu_layout.py pairs` applies this to the `/GL` list: every callee that is itself in the list sits below
  its caller; the callees that sit *above* a caller (`updateBuildingGraphicsLayer` from `addResourceToStockpile`,
  `playWAVSFX` and `nextRandomNumber2` from `lightUpBuilding`, `fillMemory_ByteValue` from `clearBuildings`)
  are exactly the ones nobody needed `/GL` for - the original did not know them either.

So the original was **not** one function per file and **not** method bodies in headers: it was a modest
number of large source files, each holding several classes, compiled as ordinary translation units. The
`/GL` list is a faithful workaround for that layout, not evidence of LTCG, and `tu_merge.py` is the test to
run before adding a file to it: if the callee-in-same-file variant does not move the caller, `/GL` will not
either.

### Measured over the whole `/GL` list (`tu_merge.py --batch`)

Every file of `cmake/compiler-flags-gl.txt` against each of its resolvable callees, no `/GL` anywhere, all
function resolvers on. `only` is the caller as committed, `first`/`after` the callee's body pasted into the
caller's file before/after it (always equal, as the bottom-up order predicts). Pairs that moved:

| caller | callee pasted into the file | only | merged | note |
|---|---|---|---|---|
| `processSyncPacket` | `translateMultiplayerIDsIntoPlayerIDs` | 0.2667 | **1.0000** | the 26.2% -> 79.2% case of AGENTS.md, finished |
| `updateMoatCountdownTimers` | `recountTotalOwnedMoats` | 0.5128 | **1.0000** | |
| `updateNeededEmployeeCount` | `hasWorker` | 0.5965 | **1.0000** | |
| `buildingIsAccessible` | `getBuildingHeightForBuildingID` | 0.6079 | **1.0000** | |
| `canUnitReachBuildingPerimeter` | `getBuildingHeightForBuildingID` | 0.7731 | **1.0000** | |
| `encodeData` / `decodeData` / `swapMapDataWithNextMap` | `copyData` | 0.9756 / 0.9913 / 0.9867 | **1.0000** | |
| `readFirst/NextPartOfCurrentResourceIntoMemory` | `putFileNameAndAppendFileExtension` | 0.9800 / 0.9821 | **1.0000** | |
| `UpdateArmorersWorkshop` .. `UpdateBakery` (5) | `updateVisuallyActiveState` | 0.35-0.43 | **0.9945-0.9979** | cross-namespace paste |
| `UpdateStables` | `validateBuildingTetheredUnits` | 0.6642 | **1.0000** | |
| the same `Update*` callers | `playSFXAtLocation` | 0.35-0.44 | 0.57-0.82 | a second unit-mate; needs both |
| `destroyBuildingAndLinkedDuplicates` | `destroySignpostData` | 0.6875 | 0.9375 | |
| `lightUpBuilding` | `getBuildingFlammabilityFactor` | 0.8988 | 0.9268 | |

Pairs that got **worse** when merged - `addBuildingToTargetableBuildings` into every `Update*` function,
`selectionContainsOnlyArabAssassins` into `canUnitReachBuildingPerimeter`, `getFireEntityIDAtTile` into
`lightUpBuilding` - are the converse proof: once the compiler knows that callee's registers it allocates the
caller differently (an extra slot, `ebx`/`ebp` swapped), and the original did *not*, so that callee was in
another unit. The first two also sit *above* their caller in the image. 53 pairs did not move at all; those
callers' remaining differences are not about this call.

`tu_merge.py --batch` prints a final `ALL n callees below` row per caller, because `this` has to survive
every call in a sequence before the spill disappears; `getFireEntityIDAtTile` shows the address rule is a
necessary condition, not a sufficient one (below `lightUpBuilding`, yet in another unit), so read that row
with the per-callee rows.

Two more `quick_diff.py` artefacts came out of this batch and are fixed: a `switch`'s byte and jump tables
(`$LN38@f[edi]`, `jmp dword ptr [ecx*4 + 0x41c9d0]`) were not collapsed to `G` on either side, which alone
held `lightUpBuilding` at 0.8988 where it is 0.9312; and the original's indirect jumps were skipping
normalisation entirely.

## The TU symbol count decides some register choices (`shift_sweep.py`, `color_probe.py`)

`placeDefensiveStructureTile` (TileMapState, PR #366) was 100% before a merge of `main` and 96.3% after it, with
the `.cpp` byte-identical and the IL identical up to `regalloc`. The merge had only added three enums to headers
the file includes. None of them is used by the function; what they changed is **how many symbols the front end
had numbered before the function**, and that number reaches the register allocator through a hash.

### The chain, in c2.dll

1. **`GrgImmedTupleHash`** (0x10b5c050) files every constant operand into the 64-bucket `_ImmedHashTable`
   (0x10d12170). An address constant (tuple kind 3, the `&Instance<...>::instance` of a resolver global) hashes
   by `[[[tuple+0x18]+8]]+0x28 & 0x3f` - a symbol number counted over the whole translation unit. Measured: an
   `enum` with one enumerator adds 2 to it, a `typedef` 1, a `#define` 0, and only declarations *before* the
   function count (four dummy enums after the last `#include` moved the result; the same four after the body
   did not).
2. **`CreateGlobregs`** (0x10b5abe0) walks that table bucket by bucket and frees every immediate candidate that
   turned out worthless (`ColRemoveGlobregFromHashTable`, 0x10b18790, called from 0x10b5ac39). The bucket
   decides where each one lands in the free order.
3. **`GrgNewGlobreg`** (0x10b5b7b0) reuses `_FreeGlobs` last-in-first-out and **keeps the freed record's number**
   (`+0x1c`). The same `CreateGlobregs` call then creates the candidates for the real symbols (`this`, `tile`,
   `x`, temporaries), so they receive a permutation of the freed numbers.
4. What the number does **not** change: the colouring key `+0x0c`, the benefit `+0x40`, the symbol id `+0x44`,
   and therefore `InsertInList`'s serve order, whose tie-break is the id. `color_probe.py --compare` on a bad
   and a good shift shows all of them equal right up to the pass that diverges.
5. What it does change: any **greedy** pass that visits candidates in number order - walking `_GlobregHash`
   (0x10d15090, bucket `number & 0x3ff`, chained through `+0x30`) or `bsf` over a bitset of numbers - where
   acting on one candidate changes what the pass can do with a later one. Two were caught doing it.

### Pass 1: `FoldTooCheapDefs` (0x10b0da80) - `placeDefensiveStructureTile`

Phase 2 of `FoldTooCheapDefs` walks `_GlobregHash` and folds each cheap single-definition candidate back into its
uses (`ComponentKilled` 0x10b19fe0 as the veto, then `DoFoldDef` 0x10b195e0 -> `CmdDoFoldDef`). This function
has two such candidates, one built on the other (`tuple_dump.py` at `FoldTooCheapDefs` entry; the `t` numbers
are the candidate numbers):

```
shift 0 (bad)                              shift 46 (good)
lea  t8,  dword ptr [this + tile]          lea  t11, dword ptr [this + tile]
mov  byte ptr [t8 + 3313824], t1           mov  byte ptr [t11 + 3313824], t1
lea  t21, dword ptr [t8 + 2751024]         lea  t8,  dword ptr [t11 + 2751024]     ; &HeightLayer[tile]
mov  t3,  byte ptr [t8 + 2831424]          mov  t21, byte ptr [t11 + 2831424]
mov  byte ptr [t21], t3                    mov  byte ptr [t8], t21                 ; ... and ~16 more uses
```

With the inner `lea` (A) numbered lower, it is folded first: every `[A + d]` becomes `[this + tile + d]`, which
turns the outer `lea` (B) from a based address (`0x27c`) into an indexed one (`0x27d`). `CmdDoFoldDef`'s end
block notices and sets B's never-fold bit (byte `+5 |= 4`, the write at 0x10c248f5, caught with `--watch 0x1b`),
so B is skipped when the walk reaches it. With B numbered lower, B folds first (into `[A + 2751024]`) and A
after it, and both disappear:

```
color_probe.py ... --compare                       (A = shift 0, B = shift 46)
FOLD    A: 46#2 34#6 1d#8 5c#f 62#17 75#1a 68#1e 6d#25 56#26
        B: 56#2 34#3 46#6 1b#8 1d#b 5c#f 62#17 6d#1a 68#1e 75#23
CK 4.0  id=1e tile   A [key 385, refs 0x26, benefit 76]    B [key 451, refs 0x38, benefit 112]
        id=e  this   A [key 311, refs 0x25, benefit 74]    B [key 383, refs 0x37, benefit 110]
```

The surviving B is gone again before colouring proper, but it is still there when `Spillcosts` counts
references, so 18 uses each of `tile` and `this` are booked against B instead. The lower keys reorder the tail
of the serve list, the `x & 1` temporaries tie with `x` and take `eax` instead of `ecx` (`CPRDONE` in the same
comparison), a `mov eax, ecx` copy survives, and `FgDoCommonTailMerge` can no longer merge the two crenel arms'
identical tails - seven instructions more:

```
shift 0 (ours, 96.3%)                      shift 46 (= original)
add  byte ptr [esi+edi+2751024], 98        add  byte ptr [esi+edi+2751024], 98
mov  eax, ecx                            $LN54:
and  eax, 1                                and  ecx, 1
je   $LN18                                 je   $LN18
test bl, 1                                 test bl, 1
jne  $LN18                                 jne  $LN18
or   dword ptr [edi+esi*4+1462624], 0x400000   or   dword ptr [edi+esi*4+1462624], 0x400000
jmp  $LN52                                 jmp  $LN52
...                                        ...
add  byte ptr [esi+edi+2751024], 68        add  byte ptr [esi+edi+2751024], 68
mov  eax, ecx                              jmp  $LN54          ; the second arm reuses the first's tail
and  eax, 1
... (the whole tail again)
```

### Pass 2: `SpillObvious` (0x10b11560) - the sliders and `DisplayMapDescriptionAndAllocatePlayersToSlots`

`SpillObvious` spills every candidate with fewer than two references (`+0x24 < 2`) in `bsf` order (the `Spill`
call at 0x10b115d6, `CmdSubstDef` at 0x10b11630; `eax` is the candidate at both). Each spill inserts its reload
right before the use, so the spill order is the order of the loads. In
`MenuItemRenderFunction_GameplayOptions_SpeedSlider`, `thumbX = thumbXPos + DAT_ButtonX::instance`:

```
SPILL   A: 7(thumbXPos)#3 29(thumbWidth)#6 8(DAT_ButtonX)#7 ...          shift 0  (= original)
        B: 29(thumbWidth)#6 8(DAT_ButtonX)#7 7(thumbXPos)#8 ...          shift 30

shift 0                                    shift 30
mov  ecx, dword ptr [DAT_ButtonX]          mov  ecx, dword ptr [thumbXPos]
mov  eax, dword ptr [thumbXPos]            mov  eax, dword ptr [DAT_ButtonX]
add  eax, ecx                              add  eax, ecx
```

Serve order, `ChoosePhysReg` costs and chosen registers are identical in both runs; only the load order flips,
so the two operands trade registers.

### Pass 3: `GrgAirlockEnterloads` (0x10b59320) - `spawnInvasionEventAttackWave`

Here colouring decides nothing. `color_probe.py --compare` at shift 0 and shift 44 (where the function matches)
shows every candidate equal at every checkpoint, and the same FOLD, SPILL, SUBST, SERVE and CPRDONE order. The only
difference in the code is the order of the two reloads in front of the slider loop's latch:

```
shift 0 (ours)                             shift 44 (= original)
slider  #20,  this  #28                    this  #20,  slider  #28
mov  ecx, dword ptr [esp+slider]           mov  ecx, dword ptr [esp+this]
mov  edx, dword ptr [esp+this]             mov  edx, dword ptr [esp+slider]
```

Both are spilled across the loop, so each edge into the latch needs an enter-load. `GrgAirlockEnterloads` walks
the edge's live-in spilled set with `SbvNext`, which is ascending bit order, i.e. **ascending candidate number**,
looks each number up in `_GlobregHash`, and calls `CmdInsertEnter` (0x10c235c0) once per candidate
(`enter_probe.py` breaks there: the two loads come from 0x10b59681 in number order at both shifts). The colours
are unchanged, but the reloads come out in a different order, and with them the registers each one lands in.
That is the whole 0.46% (`now 0.9954`, `best 1.0000` at shifts 31 and 44-54, `real_shift_sweep.py`).

So the TU symbol count reaches a third greedy walk, one that runs after allocation: any function with two or more
values spilled across the same edge can have its reload order flipped by an unrelated header edit.
`enter_probe.py FILE --name FUNC [--shift N]` prints the enter-loads with their candidate numbers and callers.
Ghidra (c2.dll) carries plate comments on `GrgAirlockEnterloads` and `CmdInsertEnter`.

### Periodic in 64, and how many functions it reaches

Because the only path is `number & 0x3f`, the outcome repeats every 64 symbols - predicted and confirmed for
nine combinations of dummy enums and typedefs on `placeDefensiveStructureTile`, including 32 enums = 64
typedefs = 128 typedefs = no change. `shift_sweep.py --all` screened all 2469 marked functions at shifts
0/17/34/51 (no compile errors), then swept the six that varied over the full period:

| function | shift 0 | best | shifts at best (of 64) |
|---|---|---|---|
| `placeDefensiveStructureTile` | 0.9630 | **1.0000** | 39: 13-23, 25-52 |
| `MenuItemRenderFunction_GameplayOptions_SpeedSlider` | 1.0000 | 1.0000 | 21: 0-14, 16-19, 62-63 |
| `MenuItemRenderFunction_SoundOptions_VolumeSlider` | 1.0000 | 1.0000 | 21: 0-10, 12-15, 58-63 |
| `MenuItemActionHandler_UnusedChooseAvailableKeeps_Main` | 1.0000 | 1.0000 | 50: 0-48, 63 |
| `DisplayMapDescriptionAndAllocatePlayersToSlots` | 0.9507 | 0.9686 | 45 |
| `UpdateFireBallistaBuilding` | 0.9936 | 0.9936 | 55 |

About 0.25% of functions, and only one is held below a reachable 100% today; three sit at 100% by luck and an
unrelated header edit can knock them down (the two sliders hardest). A function whose sensitive window is
narrower than 17 shifts can slip between the screen's four points, so six is a lower bound.

### What to do with it

- A header-only change that moves one function's match is a candidate for this. Check with
  `shift_sweep.py OUT.jsonl FILE.cpp --name FUNC` (0-63 by default, about 30 s at `-j 12`).
- If any shift reaches 1.0, the source is right: record the function as "matches modulo TU symbol count" in the
  commit remark, like "only call targets differ". Do **not** pad the translation unit with dummy declarations
  in the source or steer the enum/typedef count by hand - the next header edit anywhere above the function moves it
  again. Converting enums to `#define`s does not fix it either; it only removes symbols, which helps or hurts by luck.
- To make the build reach it anyway, give the member a line in `cmake/unit-padding.txt`, found with
  `real_shift_sweep.py OUT.jsonl --unit FILE --before` (docs/wiki/matching-tricks.md, 14). shift_sweep.py's copies
  compiled alone are only a screen: in the real wrapper the deciding symbols can all lie before the pad, and then no
  padding moves the function.
- To see which pass decides it for a new case: `color_probe.py FILE.cpp --name FUNC` and again with
  `--shift N` for a good N, then `color_probe.py --compare A.txt B.txt`. The first checkpoint where a
  candidate differs by more than its number, and the first event list that differs, name the pass. `--watch ID`
  puts a hardware breakpoint on that candidate's flag byte and prints the stack of every write.
## Decoded on the TileMapState last mile (2026-11-15)

Eight more c2 decisions, traced with Ghidra on `c2.dll` and the cdb probes while finishing
`Map::TileMapState`. Each entry says what decides, what feeds it from the source, and whether a lever was found.
Addresses are for the unrebased load at `0x10b00000`.

### Inlining is gated on `_Globopt_flag`: only `__forceinline` callees inline in an `/Od` function

`InlCallTupleIsCandidate` (`0x10b69bd0`) ends at `0x10b69d48` with

```
test edi, edi            ; edi = _Globopt_flag (0x10d0d708)
jnz  accept
test ecx, 0x2080         ; ecx = callee function record flags (+0x50)
jz   reject
```

so with global optimisation off a callee is an inline candidate only with bit `0x2000` (`__forceinline`, which
also skips the `_MaxInlineeSize` test at `0x10b69d26`) or `0x80` (not decoded). Plain `inline` is bit `0x40` and
is not enough. The module gate in `Inline` (`0x10b69110`) is the `/Ob` level (`DAT_10d127d0`, written by
`MscProcessSwitches`), nonzero under `/O2`, so passing `/Ob` changes nothing. `#pragma inline_depth`,
`inline_recursion` and `auto_inline` are not honoured either.

`_Globopt_flag` is cleared two ways: the `g` letter of `#pragma optimize` (`MscProcessPragstat`), and
`dop2_GetInitialTuples` (`0x10c06670`, at `0x10c06834`-`0x10c06879`), which calls `MscCheckAsm` (`0x10b9d6a0`)
on any function with inline asm (func `+0xac` bit `0x10`) and, if control flows into or out of an `__asm` block,
raises C4740 and clears `_Globopt_flag` and `0x10d0d714` for that function. That is the whole of the `/Od` look:
`optimize("g", off)` alone gives byte-identical code to `optimize("", off)`; `y` does nothing once `g` is off;
`t` off switches to favour-size and is much worse.

Consequence for this project: every `MACRO_CALL` in an `/Od` function (pragma or C4740) compiled to
`call Resolver::get` + `call eax` where the original has one direct `call`, two bytes longer per call, so every
jump displacement after the first call shifted too. PR #396 makes `get()` in
`src/precomp/FunctionResolver.h` `__forceinline` (all five definitions - the implemented, the game-function and the wrapper unifiers, `GameFunction`
and the member `GameFunction` macro; one alone leaves calls to disabled callees indirect). Optimised functions are
unaffected because they inlined `get()` already. Measured with reccmp: `setBitFlagBasedOnWallTowerGatehouseOrKeep`,
`setTerrain`, `updateGFXLayers`, `updateMacroLayerRelated` and `updateGfxLayer` (C4740) went from 92.8-98.1% to
100%, and nothing else in the TileMapState build list moved. A build of all 2515 sources under `src/OpenSHC`
with each header (2533 functions) agreed: those five better, and the only two "worse" functions
(`UI::Menu::Constructor_Menu`, `handleMenuItems`) differ solely in a `cmp .., 0x11000000` immediate that reccmp
now prints as a symbol name, because the layout shift put a compiler-generated destructor of our DLL at that VA.
The bytes are unchanged.

### Loop unrolling: `!=` is not a counted loop, and loads == stores vetoes the unroll

`LurClassifyNests` -> `LurClassifyLoop` (`0x10b90650`) -> `LurClassifyDo` (`0x10b8f4f0`) ->
`LurDetermineDoUnrollAmount` (`0x10b91160`, body counted by `LurCountTuples` `0x10b8e090`). A `!=` bound is
classified 5 (not counted) and never reaches the unroller - that is why `!=` suppresses unrolling. A `<` bound is
classified 1, and the amount is 0 (no unroll, `jl` back-edge) when

- the body has more than 128 tuples, or
- it stores to memory but never loads, or
- **it has no calls and its memory loads equal its memory stores**, or
- it has more than 15 blocks, unless call-free with more than 50 tuples.

Otherwise the factor is the largest of 6..2 (5..2 above 50 tuples) dividing the trip count. The counts are taken
before CSE and store-to-load forwarding, but after dead loads are removed, so a duplicated read before any store
counts and a dead read does not. `placeStockpile` keeps `!=` (one store more than loads; a `<` gives x3 unroll).

### Post-allocation scheduler: address-taken locals add store -> load edges

`SchSelectInstrs` (`0x10c722c0`) with `SchComputeStaticPriority` (`0x10c71f00`): priority =
branch/compare flag << 23 + memory-source flag << 15 + (height + field `+0x26`) << 10, ties by IL order, one
instruction per cycle on these functions. A store to an address-taken local (`(int*)&y` passed to
`getTileForBrush`), or through a `T&` that may alias one, orders every later load after it, so the IL position of
such a store relative to a test decides the issue order (`placeTree`, `processEntityDamageToBuildingCollateral`).
Conversely a store through a `byte&` keeps it ahead of a following read-modify-write on another layer
(`useTerrainHeightBrush`).

### The scheduler runs after the last phase a dump can show: `sched_probe.py`

`tuple_dump.py --at preencode` still shows a block in IL (source) order. The order in the listing is made
after it, inside the encoding phase, so an order difference is never visible in a phase dump.
`sched_probe.py FILE.cpp --name FUNC` reads the scheduler's own graph instead: at the end of
`SchComputeStaticPriority` it walks the node list at `[0x10d0fb88]` (node: `+0x1c` tuple, `+0x2c` priority,
`+0x38` height, `+0x40` flags, `+0x0c` successor edges; edge: `+0x0c` target, `+0x14` latency) and at
`0x10c723c8` in `SchSelectInstrs` it logs each node as it is issued. Per reordered block it prints every
instruction with its IL position, the position it was issued at, priority, height, and the instructions it
had to wait for, each marked `reg`, `mem`, `stack/call` or `flags`.

What the first cases showed:

| function | what differs | the edge behind it | source-reachable |
| --- | --- | --- | --- |
| `UpdateTower2` (99.4 -> 100) | ours issues the `x` load before the `animationFrame = 0` store | the load waits for the `displayOwnerFlag` store, which goes through an `int*`, but not for the plain member store after it | yes: the member store through an `int*` local too |
| `processEntityDamageToBuildingCollateral` | ours issues the height store before the `y` load and the pushes | `mem` edge from the store through `byte& height` to the load of the address-taken `y` | partly: a direct store removes the edge, but then the `y` load (height 8) also overtakes the `DefaultHeightLayer` load, which the original keeps first; open |
| `createAnimal` | the original loads `x` and `y` before the `herdMaxSize` store, ours loads `x` after it | `reg ecx`: ours loads `x` into ecx, which the store still reads; the original uses eax | no: it follows from the register choice |
| `playUnitSelectSpeech` | the original pops esi before the last call's pushes | ours: `_epop esi` waits for the call (`stack/call`); no source form found | open |

The other functions `regmatch.py` lists as `(order only)`, each read against its probe output (for a member of
a unit, run the probe on the unit wrapper `build-RelWithDebInfo/function-visibility-units/unit_NNN.cpp`: the
standalone compile can pick other registers):

| function | what differs | cause |
| --- | --- | --- |
| `placeBuilding` | `lowest = 1000` and `highest = 0` stores swapped | the two stores tie on priority, so IL order decides; fixed by declaring `lowest` first (the slot number on that line still differs) |
| `spawnCrowFromNearbyTree` | a stack store before `mov eax, 3` | `reg eax`: ours loads the value into eax, the original into ecx |
| `MenuItemRenderFunction_Chat_MostButtons` | push/pop positions | ebx and ebp swapped; a callee-saved register is loaded after its own push |
| `findNextTileInExistingSearchThatIsModuloDistanceAway` | a load one line later | same: ebx and ebp swapped, with that swap the two sides are equal |
| `playAiLordMessage` | the text pointer loaded right after the measure call in the original, late in ours | `reg eax`: ours loads it into eax, which still holds the call's result; the original uses edx |
| `spawnQueuedReinforcementWaves` | `xor esi, esi` before `push edi` | ours zeroes both stack locals from esi, the original from esi and ebx, which changes that xor's height |
| `predictUnitInterceptPosition` | loads and pushes around the two speed lookups | follows the esi/edx swap |
| `UpdateMaceman` | `pop edi` before the first of two closing stores | not registers (the same on both sides): ours gives `_epop edi` height 7 against the store's 5; what raises the store in the original is open |
| `MenuItemActionHandler_MapEditorLandscaping_QueueCommandCallback` | orientation loaded last of four loads, second in the original | the four loads tie, IL order decides; reading the orientation right after `snap` gives that IL order but 99.5 -> 94.7 in the build (the zero register and the arms change), so the original read it in both arms and something else orders it |
| `rotateAIV` | order of the four loop-pointer `lea`s | they tie, IL order decides, and that order is the strength reduction's: statement order in the original, both sources first in ours; references, four index forms and swapped statements change nothing |
| `determineBuildingEntranceFromCustomArea`, `MenuItemActionHandler_UnusedChooseAvailableKeeps_Main` | order of the terms of a sum | not the scheduler: c2 reassociates the sum; five (four) source orders compile to the same code |
| `smallestTribeOfUnitType` | the zero store of `smallestTribeID` sits before the early return | not the scheduler: the store is in another block; declaring it after the return is far worse (0.96 -> 0.49..0.58) |
| `renderOrMeasureMultilineText` | loads in the function head | inside the known frame difference; not traced |

Two rules follow. A `mem` edge from a store to a later load is the alias rule above, and the source decides
it (pointer, reference or address-taken local against a plain member). A `reg` edge where the later
instruction overwrites a register the earlier one still reads exists only because of the register
assignment, and the scheduler runs after allocation: with another register the same source is issued in
another order. An order difference of that kind is part of the register difference
(`regmatch.py` lists such functions as `(order only)` once registers are folded), not a separate defect.

### Where a callee-saved `pop` lands: shrink-wrapping, then the scheduler, then the late merges

Three passes decide it, in this order (`shrinkwrap_probe.py`, `sched_probe.py`):

1. **`MscShrinkWrap` (0x10b9fdc0)**, called from `MdmGenProlog` when `MdmCanShrinkWrap` allows it. It rebuilds
   the basic blocks (`FgBuildFlowGraphMinimal`), gathers per-block liveness of ebx/ebp/esi/edi (mask at
   0x10d19458: 0x10 ebx, 0x40 ebp, 0x80 esi, 0x100 edi) and places each restore at the **end of a block**
   (`MscSWRestoreAtEndOfBlock` 0x10ba1ef0, before a closing branch), never inside one. A block ends only at a
   branch, a label, a return or an EH marker (`FgBuildBasicBlocks` 0x10b272c0); a call does not end one.
2. **The scheduler.** `SchmdAdjustProEpi` makes the pops ordinary instructions of the last region. A pop waits
   for the last use of its register and, through esp, for every push and call before it, so it cannot move
   above a call. Regions are the blocks as they are *at that moment*.
3. **`FgDoLateFlowOpts`** (tail merge, head merge, redundant-jcc removal, epilogue duplication) runs after
   both. It removes block boundaries that the first two passes still saw.

So a `pop` in the middle of straight-line code, or an instruction order that the scheduler would not pick for
the block as it stands in the listing, means there was a boundary there that a late merge removed. Two cases
found:

- **Identical arms (playUnitSelectSpeech, 94.1 -> 100).** The original has `call; pop esi; push 11; push eax;
  mov ecx; call; ret 4`: the restore of esi between two calls and no branch at all. `call; pop esi; push 0xb`
  occurs once in the whole binary. The source is an `if / else if / else` whose three arms hold the same call.
  The tests are still there when the restore is placed (after the block that last uses esi), and the late
  passes then merge the arms and delete both the jumps and the compares. Notes:
  - the tests must be range tests on a value in a register. After `==` the tested constant is propagated into
    its arm (`push 0`), the arms differ and the test stays;
  - two arms also lose the test but head-merge in another order (`push 11; mov ecx; push eax`); three arms give
    the original's order;
  - merges done early do not work this way: identical stores in two arms are merged by the global optimiser
    before the prologue exists.
- **Which copy a tail is merged into (UpdateMaceman).** The original has `mov [eax+G], ebp; pop edi; pop esi;
  mov word [eax+G], bp; pop ebp`, ours had `pop edi` first. The diff hides the cause, because it folds every
  label to `L`: a `jle` 900 bytes earlier (`if (building <= 0) { state = 0; return; }`) lands on the `pop edi`
  in the original and on an identical tail of another state in ours. The label splits the block, so the
  first store is scheduled in the region before it. `FgTryCommonTailMerge` (0x10b306c0) walks the exit label's
  reference list and merges the first pair that matches, so the order of the jumps to the exit decides the
  partner. A `break` that reaches the function end and a `return` are the same code but enter that list at
  different times: turning one `return` of the wanted partner into `break` moved the merge. When an order
  difference sits next to an epilogue, compare the jump targets of the two listings first.

- **Arms that count twice for a constant (UpdateGranary, 59.6 -> 85.9).** The same late merge is a lever on
  register allocation. Statements written in both arms of an `if`/`else` on a range test are still two copies when
  `Color` runs, so a constant used in them has twice the uses and a higher benefit; afterwards the arms are merged
  and the test deleted. In UpdateGranary the bread block and the last two statements of the cheese block are
  written that way: the constant 1 then gets ebx as one piece from the cheese block on, the meat and apple amounts
  lose their register and `owner` stays on the stack, as in the original. Which statements go into the arms
  matters (bread `[C S B D G]` in the arms, cheese `S C B [D G]`, the other two plain). The arbitrary test adds
  two references to its operand until the merge, and stack slots are laid out before that: with `owner > 4` the
  local `owner` had weight 7 instead of 5 and took the slot below the food counts. Test a global the function
  does not use nearby (`currentPlayerSlotID > 4`; `DAT_CurrentBuildingID` and `mapTimeInTicks` swapped ebx and
  ebp, a short left its `cmp` behind). It does not work inside a loop: every extra block
  the range crosses lowers the key, and it lowered the zero's key faster than `i`'s in the siege workshops
  (status/open/0x004205B0_UpdateShieldBuilding.md). Whole loops in two arms are not merged back.

- **Where the saves go (TriggerPlaceBuildingCommand, 0x004451C0).** The same mechanism places the `push`es. The
  original has `cmp [leftClickStart], ebx; push ebp; push edi; jne L; cmp [isScrolling], ebx; jne exit; L: mov edi,
  [mouseTileY]; mov ebp, [mouseTileX]; push esi; ...` and the scrolling return lands on `pop edi; pop ebp`. A save
  goes to the end of the block that dominates every block using the register, so ebp and edi were used in two
  blocks when the prologue was placed: `if (leftClickStart) { x = mouseTileX; y = mouseTileY; } else { if
  (isScrolling) return; x = mouseTileX; y = mouseTileY; }`. With `if (!leftClickStart && isScrolling) return;` and
  the reads after it, all three pushes sit in the join block. Arms with two statements stay apart until the late
  merge; esi, first used after the join, is still pushed there. It also fixed the push order (ebp, edi, esi), and
  with it every epilogue of the function.

Ruled out for both: `PpCallRetToJmp`, `SchmdRestoreProEpi` (puts the markers back only), `OPEMPTYBLOCK` and
`OPSEGMENT` (never produced by a C++ compile without PGO), empty statements, labels, `do/while(0)`, inlined
helpers, empty destructors with `/EHsc` or `/EHa`.

### Copy preferences go only to partners that are not coloured yet

`InsertSplitPoints` (`0x10b13460`) fills `_UpdatePrefsBv` (`0x10d15088`) at `0x10b139b3` (candidate defined by a
copy from an uncoloured globreg) and `0x10b14047` (candidate's first use in a block is the source of a copy into a
globreg). At the end of `ChoosePhysReg` (`0x10b14b70`) each uncoloured member gets +1 for the chosen register in
its `+0x38` list. So of two copy partners the one coloured first takes a register without preference and the copy
survives. Lever: when copy propagation rewrote a call argument to the source variable (a separate, higher-keyed
candidate that then wins), `T const v = *(T volatile*)&src;` stops the propagation (`useEraserBrush` -> 1.0).

### Spill reload on a new edge block: the latch's first predecessor decides

`RewriteSplitGlobregs` (`0x10b12d20`, from `ColProcessSplitGlobregs` `0x10b11b20`) picks the piece of a split
counter at the loop latch from the latch's **first** predecessor. If that predecessor holds it in memory,
`GrgAirlockEnterloads` (`0x10b59320`) must reload on the latch -> head edge and, the edge source having several
successors, `FgInsertAirlockBlock` adds a block: a stray `jmp` + reload and every later displacement 4 bytes off.
`do { ... } while (++i < N);` instead of `i++; if (i >= N) break;` changes the first predecessor
(`updateBuildingGraphicsLayer`).

### Branch-free `?:` is refused for a volatile arm

`BuildQuestion` (`0x10b9e5c0`, via `MscBuildQuestion` `0x10b9dfe0` from `dop2_PreLowerGlobalOpts`) ->
`MscIsQuestionable` (`0x10b9e0e0`) -> `QuesNoJumpsNeeded` (`0x10c5dc60`, `FindSbbPattern` / `FindSetccPattern`
against `DAT_10cdf0a0[_Speed == 0]`). An arm is refused when `MscUnsafeQuestionArmLeaf` (`0x10b9e970`) is set -
bit 6 of the leaf's byte `+0x14`, which a volatile symbol has - or when the else label has a second reference.
If the original has `neg/sbb/and` or `setcc` on a value we made volatile, copy it into a plain local just before
the `?:` (`processDamageToBuilding`). The converse also holds: explicit branches in the original where we get
`setcc`/`lea` mean the original's arm failed one of these checks.

### Code motion past a `ret` needs a non-falling-through predecessor

`FgCodeMotion` (`0x10b312c0`, called only from `dop2_FinalFlowOpts` after `FgDoLateFlowOpts(2)`) replaces a
`goto L` (or a `jcc A; goto L` pair, trying A after `FgInvertAndSwapBranches`) with the code range at L.
`FgCanMoveCode` (`0x10b319b0`) allows it only if L is forward, the tuple after the jump is another label, the range
ends at the first non-falling-through instruction without reaching `OPSEGMENT`, and **the last real instruction
before L does not fall through** (`FgSafeLocation` `0x10b31aa0`; exit gotos count as not falling through). An
original with arms placed after the `ret` that jump back therefore had a goto target preceded by a jump - usually
a cross-jump that retargeted a then-arm into the else chain's last block. The input order comes from
`FgDFOReorderLoopRecog`: `GrInitDFOWalk` (`0x10b5cd30`) follows successor lists that `FgAddAllArcs`
(`0x10b28910`) builds by pushing each arc to the front, so the physically later successor is explored first and
`FgChangeNextToDFOEx` (`0x10b281e0`) keeps source order in reverse post-order. Any if/else-if chain thus puts its
last arm right before the join; `useTerrainHeightBrush` is still open on this.

### Stack slots: weights are counted before cross-jumping, and small frames are not sorted

`ColorStackElements` (`0x10beaef0`, with `colorElemental` `0x10beb760`): parameter homes become colours first, in
element-list order; every other element takes the first parameter colour it does not interfere with, else an
existing local colour from the newest backwards, else a new colour (first created = lowest address). The list is
size ascending then weight descending (`AddStackElement` `0x10be9190`), and for a frame of 0x80 bytes or less
without a /GS buffer `QSortColors` never runs, so first reference in `CollectStackElements`' block walk
(`0x10be8f10`, via `EnumerateStackElements` `0x10be92d0`) decides ties. The weight counts references **before**
tail merging: two identical stores that later fold into one still count twice. That explains an original calling
`isAIPlayer` and discarding the result - both arms assigned the same `distance`/`range` - and is a lever: writing
the duplicated stores back raises a local's weight without changing the code (`checkBuildingCanBePlacedHere`).
Reusing a parameter for a later coordinate moves that value's spills into the parameter's home.

### Smaller notes

- c2 packs locals into dead parameter home slots, including a 4-byte local into a 2-byte parameter's slot, so a
  dword store to a parameter's slot does not prove the parameter is a dword (`placeRock`).
- A trailing `+ret N` on our side of a reccmp diff, when ours is shorter in bytes, is reccmp clipping the
  original's stream at our length, not a tail difference.
- `quick_diff.py` mishandles `/Od` and asm-heavy listings (`_x$[ebp]` slots, `DB`-encoded jcc, `global+offset`),
  and cannot measure a header change while the PCH is used - the header is baked in. Compile such variants
  without the PCH.
- `QD_OUT` is a folder name under `build-RelWithDebInfo/batch/`, not a path.
- Editing a header under `src/precomp/` does **not** rebuild the PCH: `cmake_pch.cxx.obj.d` is empty, so the
  build reports `BUILD_OK`, recompiles nothing that matters and reccmp shows the old code. Delete
  `build-RelWithDebInfo/CMakeFiles/OpenSHC.exe.dir/cmake_pch.cxx.obj` and `cmake_pch.cxx.pch` first.

## The colouring key, block by block (`color_probe.py --spill`, updateTribeUnitAssignments)

`color_probe.py FILE --name FUNC --spill` adds breakpoints inside `Spillcosts` (`0x10b11489`, `0x10b1149b`,
`0x10b114ca`, `0x10b114db`, `0x10b114e0`) and prints, per basic block, `R ... nw=<n*w> w=<w>` followed by one line
per candidate: `A`/`B id +x` when the block references it, `S id -x` when it is live across the block unused. Summed
over the first round (between `CK 3` and `CK 4`) the lines reproduce every `+0x0c` key `reg_scores.py` prints.
What they show:

- **`n` is the number of candidates the block references**: named locals, compiler temporaries and constants alike
  (a constant contributes `+0` to its own key but still counts in `n`). `w` is `1 << loop depth`.
- **A candidate used in the block gains `refs x n x w`**, where `refs` is its `+0x18` multiplier: 2 for each
  instruction that names it (a def, a push and a compare each counted 2; `add i, 1` counted 2). **A candidate live
  across the block but unused loses `n x w`.**
- So a key depends on *what else* a block uses. One more value used in a hot block raises every candidate used
  there, each in proportion to its own uses, and charges every candidate that only passes through. That is a lever
  that leaves the instruction stream alone when the extra value is a constant already present elsewhere.

### Worked: updateTribeUnitAssignments (0x00527330)

The original gives `this`, `_tribeID` and `_tribeUnitIndex` esi, edi and ebx. All three live across calls, so they
take the callee-saved registers in key order (tie order esi, edi, ebx). The original therefore needs
`this > _tribeID > _tribeUnitIndex`; the committed `<= 0` form has 93 / 84 / 112.

The inner loop's call block (depth 2, `n` 8: the index, the tribe id, `this`, the unit id, the unit offset, the
state, and the constants 0 and 1) contributes 128 to the index (4 refs x 32) and 64 to each of the other two.
**The 0 is there only because of `_unitLogicalState <= 0`.** The 1 is already there from `_tribeUnitIndex++`. With
`< 1` the block uses 7 values: the index loses 16, `this` and `_tribeID` lose 8 each. With `_tribeID` and
`_tribeUnitIndex` declared at the top of the loop body (below), that gives a 86 / 86 tie, which the `+0x44`
symbol-id tie-break settles in the original's favour. The registers then match (quick_diff 0.9512). But
`cmp edx, 1; jl` is a byte longer than `test edx, edx; jle`, so reccmp scores it 88.0, the same as the kept best-raw
form. The original must have reached `test; jle` without a constant 0 in that block, or with one value fewer in it.

Declaration and access placement moves the keys without touching the code (kind 1.0000 unless noted).
Rows are (`this`, `_tribeID`, `_tribeUnitIndex`):

| form | keys | code |
| --- | --- | --- |
| committed: `_tribeID` in `if (_state)`, index in the size block | 93 / 84 / 112 | kind 1.0 |
| index declared with `_state` | 99 / 86 / 94 | prologue `push edi` moves (0.9878) |
| `_tribeID` and index at the top, accesses via the global (W2) | 107 / 94 / 102 | 0.9878 |
| the same, state/size/time read through `this->tribes[_tribeID]` (W1) | 107 / 122 / 102 | kind 1.0 |
| W1 with the index in `if (_state)` / `if (_state != 3)` | 99 / 110 / 94, 101 / 112 / 100 | kind 1.0 |
| size read through `_tribeID`, state through the global | 121 / 108 / 92 (right order) | breaks the tribe-pointer CSE, 84 instructions |
| `_tribeID` assigned per path just before use | 85 / 144 / 120 | 0.9878 |
| increment at the loop end (moves the `add` to the latch) | 81 / 72 / 72 | 0.9756 |

Measured with no effect on any key: the loop as `for`/`while` instead of guard plus do-while; a `self` copy of
`this` (copies are subsumed); a named local for the unit's tribe id (folded); `!(x > 0)` / `0 >= x` for `x <= 0`;
`short` state; the post-increment argument; `_keptUnitCount`/`_tribeSize`/`_unitID` placement (a 48-variant grid on
W1, nothing better); `pressure_search --auto --target this=esi,_tribeID=edi,_tribeUnitIndex=ebx` on W1 (22
variants). The original reloads `DAT_CurrentTribeID` after `removeUnitFromTribe` but not after
`getSpecificUnitFromTribe`, which suggests it used the global throughout and its /GL-era compiler knew the first
call leaves it alone. Then the tribe id and the loop counter are one candidate. Our build cannot say that without
`__declspec(noalias)`, which would be false: the callee writes other globals.

The per-block arithmetic gives the gap to close from W2: `_tribeID` needs 9 more than the index without passing
`this`. Each of these alone would do it, and none has a source form yet:
- one value fewer in the call block;
- one more value used in the remove arm (`_tribeID` gains 16, `this` 8, the index loses 4);
- one more value used in the tribe-id compare block.

## Which value is which candidate (`color_probe.py --uses`, `tuple_dump.py --lines`)

`reg_scores.py` and `color_probe.py` name a candidate only when it has a symbol name, so most of a large function's
candidates print as `tmp` and the rest as a mangled global or a constant. `color_probe.py FILE --name FUNC --uses`
ties each of them to the instructions and source lines that use it. When `Spillcosts` finishes for the first
time, it runs `tuple_dump.py`'s walker over the whole tuple stream. It then prints one line per candidate in
colouring order:

    id   key  reg       name                       | lines        | first uses
    2b0  272  ebp       DAT_CurrentUnitSlotID@Open | 445-446,448,469,474,488-489,507,510,513,516 | ...
     14 -195  -/edx     owner                      | 50-51,516,583,588,609 | _movsxw c14(owner), dword ptr ...

`reg` is the register from the first colouring round, then `/` and the last one it got if a re-split round changed
it. `--uses-full` adds the whole stream, with each candidate operand written as `c<id>(name)` and each tuple's line.
`--uses-from SAVED.txt` prints the report again from a saved probe output without compiling.

How the operands are matched:

- **Register operand.** Its symbol (`[opr+0x1c]`) is the candidate record itself, the `_GlobregHash` entry whose
  `+0x44` is the id. That is why `tuple_dump.py` prints most enregistered values as `t0`: the record has no
  temp number at its `+0x1c`.
- **Local or global operand.** Its symbol (`[opr+0x18]`) is the candidate's symbol (the record's `+0`). A
  global's candidate is named after that symbol, for example `DAT_PathFindingState` for the `ALG_ResultX` field.
  Each distinct field read gets its own candidate.
- **Source line.** A tuple's line is the word at `+0x14` plus the Function's `+0x44`. That sum is a *virtual*
  line, and `LinVirtualToPhysicalExtended` (`0x10b03ff0`) maps it to a physical one. The mapping uses a list of
  `{next, prev, vfirst, vlast, pfirst, file}` ranges whose current node is at `0x10d0eee8` and whose head is at
  `0x10d0eeec`. The dump prints the ranges near the function as `LIN` lines. `tuple_dump.py --lines` puts the
  same line on every tuple. Lines in the function's own file print bare; others print as `file:line`, for example
  through a unit wrapper.

Checked on two functions:

- **findBuildingAccessPoint.** In the pointer-free form (every access through
  `DAT_BuildingsState.buildings[buildingID]`), the first round goes:
  - `c47`, key 84: not a temporary but the global `DAT_BuildingsState.DAT_TempXOffset` (read at the three
    tile sums). It takes ebp; the original reads it from memory every time.
  - `c18`, key 75: `buildingID*0x32c`, used at the top and in the terrain-height test. It is spilled in the first
    round and only gets eax later; the original keeps exactly this value in ebx through the loop.

  So the form needs `c18` above `c47`: 10 more for the offset or 10 less for the global. In the committed form
  `building` (`c17`, key 131, edi) is that value plus the array base, which is why the original's base-free
  `[ebx+G]` addressing does not appear.
- **UpdateSiegeTower.** The status note's "owner" is the named local `owner` (`c14`). It is not one of the
  temporaries. Its key is -195 in the first round, because it is live across almost the whole function and used
  at only six lines. So it is coloured only as re-split pieces:
  - in round 6 the piece at lines 50-51 (key 27, legal edx/ebp/edi) takes edx, because ebp still costs 3500 as
    an unused callee-saved register;
  - in round 8 the slot-ID piece `c321` (line 50; key 19, legal ebp only) gets ebp.

  The original has the slot ID in edx and `owner` in ebp at the top. Its slot piece must therefore have been
  coloured before the owner piece, which then took the next legal register.

`--uses-stage 1` takes the snapshot before `FoldTooCheapDefs`, while cheap definitions such as `this + offset`
are still candidates of their own. It showed where an `[esi + edi + field]` against `[edi + esi + field]` flip comes
from in findNearestEnemyAndHeadTowardsIt (91.5 -> 98.6):
- the unit offset `unitID*0x490` is shared with a later `DAT_UnitsState.units[unitID]` read, so it is a candidate;
- when the first access is `this->units[unitID]`, the address is defined as `lea [this + off]`, and every folded
  use keeps that order;
- when the first access goes through the global, the offset is computed on its own first, and the later sums
  become `lea [off + this]`, the original's order.

Where only one function in a pair of otherwise identical accesses gets the order wrong, look for which form of
the shared offset comes first. finding-mismatches.md says no operand order *within* an expression changes
`[edx+ecx]` against `[ecx+edx]`, which is still true: what changes it is which expression defines the shared
part.

### Jump threading: GoptConstantFoldCompareBlk, and what stops it (UpdateGranary, 85.9 -> 100)

`cmpfold_probe.py FILE.cpp --name FUNC` traces it. At the end of every block P it optimises, the global optimiser
calls `GoptConstantFoldCompareBlk` (0x10b55460; from `GoptOptimizeBlock` with last argument 1, and once per block
beforehand from `GlobalOptimize` with 0). For each successor S it asks `GoptFindNextCompareInstr` (0x10b55fe0) for
the next compare on that path and, when the outcome is known at the end of P, `GoptRedirectConstantCompareJump`
(0x10b55b20) points P's edge past the compare. It then repeats on the new edge, so one P can skip a whole
`else if` chain.

- **What is known at the end of P.** (a) Everything in the optimiser's value table there (`GoptCopyPropagation`
  on a temporary copy of the compare, `GoptIntCmpEval` decides): constants assigned in P, and the equality of a
  dominating `if (x == c)` - inside the arm `x` is `c`. This also works for a P that ends in a conditional branch
  (both of its edges are tried), for `&&` chains, for separate `if`s, `?:`, `while`, a `goto`, inlined helpers:
  twenty spellings of the same chain gave the same code. (b) Only with last argument 0, or when (a) fails: P ends
  in a compare with the same two operands as the next one.
- **What the search walks through.** Empty blocks, up to ten unconditional gotos, and exactly one assignment
  (opcode 0x28f) - but only if that assignment's destination is the compare's first operand (then the source is
  compared instead). Any other instruction ends the search: **an assignment to another variable between P and
  the compare blocks the threading of that edge.** No-ops do not count, they are folded before this pass
  (`x = x`, `x |= 0`, `~~x`, a dead store, an empty `if`).
- **The case.** The original's pile loop tests the food type twice: once to clamp the amount, once to take it
  from the right count. Only the clamped paths had their own copy of the second chain's arm; the unclamped ones
  (`jle`) and the last `jne` landed on a generic second chain. Our compile threaded every path and the generic
  chain was gone (17 instructions, and with them two references each to `cheese` and `meat`). The source that
  gives the original: the clamped size is a second variable, `if (type == 1 && amount > 32) pile = 32; else if
  ... else pile = amount;`. The clamp blocks end in `pile = K; goto` and are threaded; the false edges of the
  tests are threaded through the remaining tests of the first chain (same variable, known value) and stop at
  `pile = amount`. That copy costs no instruction, both variables share a register. So: where the original
  re-tests a value it has just tested and only some paths skip the test, look for an assignment on the others.

Two smaller findings from the same function:

- `a[s] == x && b[s] != 0` with `s` a short field read from memory: the compiler shares the scaled index
  (`add eax, eax` twice, then `[eax + a]`, `[eax + b]`). With the index as an `int` parameter of an inlined helper
  (or any int local assigned inside the condition) each access scales in its address, `[eax*4 + a]`. Casts on the
  index change nothing; a local declared before the `if` moves the load.
- Stack slot order in a small frame follows the reference counts at `ColorStackElements`, which runs before the
  late merges and before the late copies of a block exist. Count with `slot_probe.py`, and find the references
  with `tuple_dump.py --at color --lines`; the final listing shows fewer.

### The colouring key counts the other candidates in the block: block boundaries move it (siege workshops)

`Spillcosts` (0x10b10420) adds to a candidate's key, per basic block,
`cost of its references in the block x N x weight`, and subtracts `N x weight` for a block where the candidate is
live but not referenced. `weight` is `1 << loop depth`. **N is the number of candidates referenced in that
block.** So one reference is worth more in a block full of other values than in a small one, and what counts as
a block is the flow graph at allocation time: an `if`, a label that is jumped to, identical arms that are merged
only later. Not a boundary: a call, the `% 16` sign fix-up (`jns`; it is one intrinsic tuple until later), an
inlined helper, a `continue` at the end of the body, a block scope.

Measured on `UpdateShieldBuilding` (`color_probe.py ... --uses --postspill`; worker loop body = one block of
about 21 candidates, so a reference there is worth 42):

| variant | key of `i` | key of the zero | ebx in the loop |
| --- | --- | --- | --- |
| committed | 258 | 94 | `i` |
| a zero store moved across the call or the `% 16` | 258 | 94 | `i` |
| `++i` in identical arms (boundary before the increment) | 122 | 82 | `i` |
| the same, and the `workerID[i]` read in identical arms | 13 | 53 | the zero |
| `x` computed in identical arms | 182 | 75 | `i` |
| `x` in arms and `resetUnitMovementState(workerID)` in arms | 18 | 29 | the zero |
| the two zero stores, or a larger part of the body with them, in arms | 118-134 | 17-19 | `i` |
| one store in arms (`targetedUnit = unitID`, `currentEmployeeCount = 0`) | 258 | 94 | `i` (merged before allocation) |

So the references of `i` have to sit in small blocks and those of the zero in the big one. Arms that hold a single
store are merged before allocation and change nothing; arms with two different stores of a spilled value may not
merge at all (the two copies get different scratch registers). With the zero in ebx the frame is the original's
(0xc) and `i` gets the original's load, `add`, `cmp`, store at the loop end, but unitID then loses ebp and the
variants score lower in structure (kind 0.9496 against 0.9631), so none is committed. The original's loop has no
branch besides the `jns`, so what made its blocks is still unknown.

### A local with its address taken in dead code keeps a memory home (siege workshops, 72 -> 84)

What finally took `i` out of ebx is not a block boundary. In one block the model above leaves no room: a
reference of a variable costs 2 and a constant stored to memory 1 (`CmdLoadCost` 0x10c23740, `CmdSubCost`
0x10c237c0, speed build; a compare of memory with 0 costs nothing), so `i` has 6 units in the loop against 3
for the zero, whatever N is. And blocks are merged reliably before allocation (a folded `if`, `do/while(0)`,
a one-trip `for`, `while (true) ... break`, `switch (1)`, nested scopes: keys unchanged).

The original's `i` is written exactly like a local the compiler must keep in memory: `xor ecx, ecx; mov
[esp+0x10], ecx` at the start, used from ecx until the first call, reloaded after the last call of the body,
`add ecx, 1; cmp; mov [esp+0x10], ecx`. A probe that really passes `&i` to a function reproduces that code line
for line. Such a local is a candidate with load and save tuples around calls (`OPENTERLOAD` / `OPEXITSAVE`), so its
range never crosses a call, it fits a scratch register (ecx) and does not compete for ebx at all.

The address does not have to be used:

```cpp
int i;
if (false) {
    void keepInMemory(int* value);
    keepInMemory(&i);
}
for (i = 0; ...
```

The call is dropped, the symbol keeps its "address taken" state. What does **not** work (the compiler sees
through it and `i` is an ordinary register candidate again): `(void)&i`, a pointer or reference local, a struct
or array that holds the address, an inlined helper that takes `int&` or `int*`, `volatile` (different code).
`if (unitID == 0)` instead of `if (false)` works as well, any call that is removed as unreachable does.

So: **a loop counter or other local that the original reloads after every call and stores after every change,
while a callee-saved register is free for it, had its address taken somewhere** - a debug call compiled out, an
`if (0)`. Check with a real `&x` probe first: if the code then matches, use the dead form.

### One crowded instruction decides a whole allocation (siege workshops, 84 -> 100)

After `i` had its memory home, three differences were left: unitID did not keep ebp after the loop, the copy
loop's counter sat in a register instead of on the stack, and the height temp used dx instead of bx. They were
one difference. `InitialSplitPoints` (0x10b0ded0) makes a split point where the values that need a register
reach the number of registers, and candidates are cut there *before* the first colouring round. The original
has such a point in the loop body: tile, X and Y are all live when the height byte is read, so the height's
temp finds eax, ecx and edx taken and borrows ebx from the constant 0 (`movzx bx, ...`, `xor ebx, ebx` later).
With that split unitID's second half is a candidate of its own, takes ebp in the first round, and the count
conversion and the counter that had taken ebp before find no register (`movsx` from the slot, `sub dword ptr
[esp+0x10], 1`).

The source that gives the crowded spot: the three results in locals first, and the tile stores **after** the
height store, so that tile is still needed when the height is read:

```cpp
int const x = ALG_ResultX; int const y = ALG_ResultY; int const tile = ALG_ResultTile;
unit.x = x; unit.mimicX = x;
unit.terrainOrClimbHeight = HeightLayer[tile];
unit.y = y; unit.mimicY = y;
unit.tile = tile; unit.nextTile = tile;
unit.microX = x * 8 + 4; unit.microY = y * 8 + 4;
```

The scheduler still emits the tile stores first, so the listing does not show this order. A single-use local for
the height does not work (it is substituted into its store and read where a register is free).

Lessons:

- A scratch temp in a callee-saved register that is reloaded with a constant right after (`movzx bx` ...
  `xor ebx, ebx`) marks the instruction where all scratch registers were taken at allocation time. Make the
  source keep that many values live there; differences far away (which value keeps a register after a loop,
  what goes to the stack) can follow from it.
- `quick_diff.py` folds field offsets to `G`, so it scored X and Y swapped between eax and ecx as equal (0.98
  against reccmp 96.9). For a block of stores print the listing with offsets and compare with the original's.

## How a `switch` is split: `SwChooseMethod` counts case groups (TriggerPlaceBuildingCommand 0x004451C0)

`tools/compiler-internals/switch_split.py GROUP...` models it; its docstring has the rules. In short
(`SwChooseMethod` 0x10bed470, `SwSelectType` 0x10beda70, `SwJumpTableSplit` 0x10beea00, parameters at 0x10cd97c0):

- `SwTidyCases` (0x10bedb20) turns the cases into a sorted list of *groups*: a value, or a run of consecutive
  values with the same target label. Cases that only `break` are dropped.
- Fewer than 4 compares (a run counts 2): compare chain. Range below 255 or at most 4 x compares: one jump table.
- Otherwise a binary split at a pivot group (`cmp pivot; jg; je`, or `cmp hi; jg; cmp lo; jge` for a run), and both
  sides again. The pivot comes from clustering the groups; when everything left of some point clusters into more
  than 9 groups within a range of 254, the pivot is the group after that cluster, otherwise the middle group.

**Identical bodies written as separate case groups are separate groups here** and are merged only by the late
tail merge, so they change the tree and leave no other trace. The original's final switch has the pivot 324
(`cmp eax, 0x144; jg; je`), then `cmp 0xc2; jg; cmp 0xbe; jge` and tables 66..177, 301..322, 325..358; one group
per body gives `cmp 0xab; jg; cmp 0xa0; jge; cmp 0x42` and one table 175..358. The model says the left side needs
ten groups with five below 190, and 324 a group of its own: the gardens in two groups, statues and shrines in
two, the dancing bear alone. The compile agrees. Which run is cut cannot be recovered when both halves have the
same body (any cut of the gardens gives the same code), but the position of the first copy of a body decides
where the merged body is laid out: with gallows and stocks as the extra group the `push 3` body moved in front of
the second table.

When a decision tree differs: decode the original's tables into (value -> target), list the runs, and search
the cuts with the model before compiling anything.

## A global assigned from a named local: no register for the global afterwards (0x004451C0)

`DAT_ClickedTileX = mouseTileX - size / 2;` makes the stored value a temporary that *is* the global's register
copy from then on (`c39e = ...; c39e = OPEXITSAVE([global])`), reloaded after every call (`OPENTERLOAD`). With
nothing else wanting ecx and edx, the two clicked-tile globals stayed there for 200 source lines (keys 134 and
126, the highest after the mapper command), and every later use was `push ecx` where the original has
`mov ecx, [global]`.

`int const placeX = mouseTileX - size / 2; DAT_ClickedTileX = placeX;` with `placeX` passed to the first call
gives two candidates: the local (short, key 132, takes ecx) and the global's copy (long, key 58), which now
overlaps the local, the other local and the `size / 2` temporary in eax, finds no free register in the first
round and is cut into pieces. The pieces behave like the original's: loads at the uses, and one register piece
where a value is needed twice.

So when the original reloads a global that the function itself has just stored, and uses a register only for
the uses right after the store, write the stored value as a named local and use the local there. A constant
stored to a global has the same effect on the global's later reads (`xor ecx, ecx; mov [global], ecx` and the
value kept in ecx to a use 20 lines on); no plain spelling was found for that, `*(int volatile*)&global = 0`
gives the original's `mov [global], <zero register>` and a load at the use.

A value the original keeps in one register over an `if` that reads it on one side only (`mov eax, [Y]` inside the
`if`, and again on the edge that skips it) is one local assigned on both paths (`y = Y;` in the body and in an
`else`); the compiler does not build that register piece for the global by itself here.

## Which copy of a common tail survives, and where the code after a `switch` goes (processHelpRichTextTokens 0x0045FDC0)

`tailmerge_probe.py FILE --name FUNC --first-line N` prints every `FgDoCommonTailMerge` attempt with the source
lines of the two jumps, which one keeps its copy, and whether the two were swapped.

Thirteen arms of one `switch` end in `textToRender.text = wideTextBuffer; break;`, seven of them after the same
`PrintToDestination(...); textMemIndex += 2;`. The code after the switch (P) has no fall-through predecessor:
the last case returns. What the late flow passes then do, in this order:

1. **Common tail merge** (`FgTryCommonTailMerge` 0x10b306c0). The jumps to P are tried in the order of P's
   reference list: A is the first, every later one is B. That list is **the `break` statements in source order,
   followed by the jumps that were retargeted to P** (the end of a then-arm that jumps over its `else` to a
   `break`, the `break`s of an inner switch). A keeps its copy unless A's whole block is the matched tail and
   starts at a label, then the two are swapped and B keeps it (`MERGED SWAP`). A match shorter than 20 bytes is
   declined (speed build) unless the kept block already carries a credit from an earlier merge, so a two
   instruction tail merges only into a block that has merged before.
2. **Block placement.** P is moved behind the first block in layout order that still jumps to it directly.
3. **Pairwise tail merge** (`FgTryTailMerge` 0x10b2e1b0): every remaining jump to P is merged into the block
   that now falls through into P. That block ends up holding the shared `lea ebp, [buffer]; mov [text], ebp`.

In the original the print tail (`mov [charColor], 0xff; mov [isPlain], 0; call; add esp, 12; add ebx, 2; mov
[index], ebx`) is in the STRING arm, the last print arm, and the text code follows the ENDLINK arm, the first
arm that has no print. Both follow from the rules if the six print arms before ENDLINK reach P through a
retargeted jump (debug view as the then-arm of an `if / else`, no `break` inside) and STRING through its own
`break`: A (the default of the PIC arm) swaps with STRING, the six earlier arms are cut into the tail of STRING,
and ENDLINK is the first block left that jumps to P.

Measured (quick_diff inside the unit; the committed form before this was kind 0.9032):

| form of the debug arms | where the tail and P end up | kind |
| --- | --- | --- |
| `break` inside the debug arm (COLOUR, LINKCOLOUR, LINK, INCLUDE) | COLOUR, the first such arm | 0.9032 |
| the same with an index local | FONT | 0.8351 |
| `if / else` in those four, index local | SOUND (its debug part is the `else`: a `break` of its own) | 0.9632 |
| the same, index read through a volatile cast (no register copy) | SOUND | 0.9654 |
| the debug part of SOUND as the then-arm as well | FONT: its tail is declined against the STRING tail, FONT stays the first direct jump | 0.8709 |

The last row is the original's shape on paper and the worst in practice: the scheduler puts the two flag stores
at different places in different arms (between `lea` and `push` in STRING, after the `push` in the others), so
the tails do not match where the original's do. What makes the scheduler agree across arms is not known.

Also from this function:

- The original caches the token index in ebx across the print although the variable has its address taken:
  the source has a local copy (`int index = textMemIndex; ...; textMemIndex = index + 2;`).
- `quick_diff.py` cut the original at the last `jmp` before a case block that is reached only through the jump
  table (74 instructions here). It now reads the table entries as targets.

## A tail call inside the scope of an address-taken local is refused (TriggerPlaceBuildingCommand 0x004451C0)

`PpCallRetToJmp` (0x10c5cef0, its only caller is `FgDoLateFlowOptsOnce` at 0x10b2d317) turns `call f; pops; ret`
into `jmp f`. Traced with cdb (breakpoints on its entry, on the return address 0x10b2d31c and on its helpers):
for the call that lost its tail call the helper `PpCallRetToJmpHelper` (0x10c5d7f0) ran once and the routine
returned 0 without reaching `PpLookForLocalRefs`. The test in between is
`PpCallTupleReferencesStack` (0x10c5d6f0): when the function has address-taken locals
(`_FHasAddressTakenLocals`), it walks the points-at sets attached to the call tuple and refuses if one of them
holds a frame local. A call carries the address-taken locals **that are in scope at the call**, whether or not
their address has been taken on any path to it.

So one pair of locals whose address is taken in one arm, declared at function level, costs every tail call of
the function; declared in a block, the tail calls inside that block. The original shares two stack slots between
the brazier arm (`getBuildingCost(..., &first, &second)`) and the flag arm (frame and animation, memory
variables there too), and still tail-calls from the heads arm, which is tested between the two. MSVC does not
share the slots of address-taken locals of sibling blocks (frame 16 instead of 8), so it is one pair, and the
heads arm is outside its scope:

```cpp
if (flag command) { goto placeFlag; }
if (heads) { ...; SEC_RNG.nextRandomNumber1(); return; }      // tail call
{
    int first; int second;
    if (brazier) { getBuildingCost(M_MAPPER_BRAZIER, &first, &second); ...; return; }
    goto afterFlag;
placeFlag:
    { ... first = 9; ... return; }
}
afterFlag:
```

The compare order and the layout are unchanged (the flag body was already laid out at the end of the function).

Other things the same session showed:

- **Uninitialised paths name the variable.** Where a `switch` without `default` leaves a local unset, the
  original reads its stack home (`mov edi, [esp+0x14]`). The second switch of the flag arm had no such read for
  the entity position: x and y there are the image offset locals of the first switch, reused.
- **Head merge of a `push`.** `FgTryHeadMerge` (0x10b2eb00) hoists an instruction that is a head node in both
  successors of a branch (order inside the block does not matter, it works on the block's DAG) when the target
  label has one path to it. Three arms written as `store; queueCommand(21); return;` got one `push 21` above the
  first test. Written as an else-if chain that only stores, followed by one call, the compiler duplicates the
  call into the arms itself and the pushes stay, as in the original.
- **An `else` block is a place for enter-loads.** `int y; if (c) { ...; y = G; ... } else { y = G; }` gave the
  original's two loads, and with the new block two unrelated globals (`buildingPlacementFail`, the last drag
  tile) were kept in registers across it (their webs gained a reference in that block: key 8, a free scratch
  register, coloured). `int y = G;` before the `if` and `y = G;` again inside has neither.
- reccmp counts every jump whose displacement differs. A function that is a few bytes off in the middle loses a
  line for each jump across that spot: 91.2 with six bytes too many, 97.6 size-exact with otherwise the same
  code.

## Scratch registers of small temporaries rotate, and the rotation runs through the blocks in layout order (LoadAndSaveGameButtonLogic 0x004950B0)

The temporaries of an argument load, a `lea` of a buffer that is pushed, or the dword and byte of an inlined
`strcat` extension are not colouring candidates (`color_probe.py --uses` does not list them). Each takes the next
scratch register after the last one handed out, in the order eax, ecx, edx, skipping the busy ones, and the
position in that cycle carries from one block to the next in layout order.

So one temporary more or less in an early arm shifts the registers of every arm after it. The function was four
instructions long with every instruction kind right: the `.msv` and the `.sav` arm each ended with the same
`resolveResourceFileName(FRT_SAVES, fileName)` call, the `.msv` arm's own `lea` for it took eax, and the `.sav`
and `.map` arms started one step on (ecx / edx / ecx + dl / eax where the original has eax / ecx / edx + cl /
edx). With the call written once after the if/else, its single `lea` is allocated after the `.sav` arm, the
`.map` arm starts on eax again, uses edx / cl like the `.tmp` arm, and the two merge as in the original.

Signature of a call shared after an if/else in the original: the same `lea r; push r; push c` in two arms, each
followed by a `jmp` to one `mov ecx, OFFSET; call`, with a preceding store sitting between the pushes (the label
at the join stops the late merge from sinking the store past them).

Lever: when a register cycle is off from some arm on, count the temporaries allocated before it; the count
differs by 1 or 2 modulo 3, and the cause is a call or an expression the original shares between arms.

## Three identical arms give a variable three definitions (BuildingWorkStatus 0x004476B0)

Two identical arms of an arbitrary test are merged back after allocation, but they do not always change the key:
`employees = ...; flag = TRUE;` in two arms left `employees` at 16. In **three** arms (two tests) each arm is a
block with a definition, the key was 24, and `employees` was served before `needed` (18). After allocation MSVC
merges the three arms and deletes both tests.

Conditions, each measured: the two tests are memory compares of different fields (one value tested twice stays
loaded in a register); the first is a field of the object the arms read, so that the address computation is
shared in front of the arms; the test constants are not used elsewhere in the function (a constant counts in a
block's N where its candidate is live, and a test on 4 lifted another candidate that used `+ 4`).

Related: a tail duplicated into both predecessor arms gives a constant enough benefit to keep a register
(RenderStatusMenu_Army: the two stores after the fear factor arms written in each arm, the 1 then takes edi);
a cheap definition hoisted in front of identical arms (`titleY = y + 467`) keeps a scratch register of its own
and its `lea` appears at the use, where a dying source would give `add src, k`.

## A named local does not advance the scratch rotation, a compare temporary does (WindowMsgProcessingFunc 0x004B2AE0)

Follow-up to the rotation rule above. The function was size-exact with every instruction kind right, and from one
statement on every scratch temporary was one step off (original eax, ecx, edx; ours edx, eax, ecx) through eight
cases. The cause sat in a block whose instructions were identical on both sides:

```
mov edx, [lordUID] ; imul ecx, 0x490 ; cmp edx, [uid] ; mov [lordID], ebx ; mov [lordUID], ebx ; jne
```

In ours the `mov edx` was a single-use named local (`_playerLordUID`), a colouring candidate (`color_probe.py
--uses` lists it, key 20, edx): it got edx by colouring and left the rotation where it was. In the original the
load is the temporary the compiler makes for a memory-to-memory compare, taken from the rotation, so the next
temporary starts one register further. Fix: compare the two fields directly (no locals) and write the two stores
at the head of both arms; MSVC hoists them to between the `cmp` and the `jne`, the original's sequence.

- Signature in the original: `mov r, [a]; cmp r, [b]; <plain stores>; jcc`. That is an if/else whose arms begin
  with the same stores. Statements in front of an `if` on two locals give the same instructions and one rotation
  step fewer.
- Finding the block: read off which register the original must have handed out last before the first
  disagreeing temporary, then look backwards in layout order for a definition of that register that is a named
  local in our source.
- Cheap test of a suspect block: add one throwaway scratch temporary there (a `bool` of the compare). If every
  later register lines up, that block is the cause.
- `if (a == (store1, store2, b))` also fixes the rotation but evaluates the right side first, so the left read
  sees the stored value: a logic change, not usable.

## Named values against rotating temporaries: three more cases (RenderGreatestLordScreen, CrusadeMap_DoEveryFrame)

The rule of the two sections above, seen from the other side: an argument that is a single-use expression takes
the next scratch register of the rotation; the same argument held in a named value is a colouring candidate,
takes the lowest legal register and leaves the rotation alone.

- **An inlined wrapper makes its arguments named values.** RenderGreatestLordScreen has thirteen
  `renderTextToScreen(getTextStringInGroupAtOffset(section, index), x, y, ...)` calls. Through an inline helper
  with those parameters the unit ratio went from 0.92 to 0.985. Signature in the original: the x / y loads of a
  text call sit in front of the constant pushes and take eax / ecx whatever the rotation around them, or sit
  ahead of a branch that both arms share. The parameter order can be read from the allocation order (right to
  left).
- **A missing head merge can be a rotation offset far earlier.** `FgTryHeadMerge` hoists a load to between `cmp`
  and `jcc` only when both arms hold it in the same register. CrusadeMap_DoEveryFrame lacked the hoist in two
  loops because a block in front of them consumed two rotation steps (two single-use sums as call arguments);
  as named locals they consume none.
- **Three copies of one block with three different rotation states**, where the original's registers fit none
  of the three positions, mean the block's temporaries are candidates in the original.
- Offsets off a loop-stepped variable written at each use (`y - 20`, `y - 23`, `y - 18`, with `y += 45`) become
  one stepped register for the last-introduced offset and `lea`s off it for the others; a named local for the
  base stepped by hand turns the derived offsets into stepped slots of their own.
- An inlined `memset(p, 0, 32)` takes the lowest free scratch register for its zero at its position: a counter
  assigned in front of it moves the zero from eax to ecx.
- The operand order of `a + b + c` with two loads and a local is not set by the source order; it is
  reassociated before lowering and moved with the locals elsewhere in the function.

## The first arm of a chain falls into the code after it, the other arms sit behind the `ret` (useTerrainHeightBrush 0x00502680)

Closes the open case of "Code motion past a `ret`". The function had every instruction and the wrong layout: the
original puts the MAX / FLAT / SCALE arms of an if / else-if chain behind the function's `ret` and lets the
first (minimum) arm fall into the rest of the loop body; ours kept the chain inline and jumped over it.

Source: the first arm's last statement is written as a separate `if` on the same condition behind the chain.

```cpp
if (mode == THBM_MINIMUM) { height = 8; } else if (mode == THBM_MAXIMUM) { ... } else if ... { ... }
if (mode == THBM_MINIMUM) { this->Logic2Layer[brushTile] &= ~(L2_PLATEAU_MEDIUM | L2_PLATEAU_HIGH); }
```

At layout time the second `if` is the join of the chain. The optimiser threads the re-test away (the minimum arm
jumps straight to its block, the others past it), the block is then preceded by the last arm's `jmp`, and
`FgCodeMotion` moves it and everything up to the `ret` into the minimum arm's jump. The re-test leaves no
instruction. Without it the last arm falls into the join and nothing can be moved.

No effect: `goto` at the end of every arm, `do { } while (false)` with breaks, `for (;;) { chain; break; }`, a
`goto` out of the first arm, the arm written after the chain. A `switch` gives a jump table.

## A zero piece survives on its stores (renderGmOverlayBuilding 0x004E3980)

After the re-split rounds a constant's piece is kept by its benefit: a store of the constant to memory counts +1,
the enter-load -1, compares against it nothing; at 0 the piece is spilled and every use falls back to immediates
and `test`. A local initialised to the constant and given a memory home (dead address-taking) turns its
initialisation into a counted store. In this function that one store kept a zero piece of 48 references alive
across a jump-table dispatch (delta 90 -> 15). The initialisation has to stay where the piece starts; moved to
the loop that uses the local, the store comes from the local's own register.

A dead load: a value read into a local and tested by an if / else with identical arms survives as a load after
the late merge (renderMap 0x4E8F67, "inlined getter, result unused"); the test constant makes no difference.

## A statement duplicated into every arm of a long chain lifts a pointer temporary (executeDefaultCastleAIV 0x004F0060)

60.0 -> 99.7 with one form. The loop walks a chain of 21 `if / else if` arms that each pick a building type, and
then stored a status byte through `&aivs[aivID].aivBuildingSteps[step]` once after the chain. That address was a
compiler temporary with key -264 and was spilled; the original holds it in ebp across the whole loop. With the
store written in every arm the address has two references per arm (about +16 per arm: 2 refs x 3 candidates x
weight 2, against 1 ref x 2 candidates), outranks the competing locals, and MSVC merges the 21 stores back into
one behind the last arm, where the original has it.

Signature in the original: a CSE'd address in a callee-saved register across a whole loop, next to a variable
held as a register piece with a stack home (stored at each definition, reloaded at the loop head).

Related, from placeBuilding (0x005162D0, 97.3 -> 100):

- An identical-arms block placed after a competitor's last use penalises only the candidate still live across
  it. `command` (key 6) and a zero piece (key 8 after its store moved into a bigger block) were a near-tie for
  ebx; arms around a later call, after `push command`, cost only the zero its crossing penalty.
- A constant store moved into a block with more candidates raises the piece's key with the reference count
  unchanged (+2 here). At equal keys the named local was served before the constant's piece.
- A local that takes over a parameter's stack home when the weights say another local should get it is the
  parameter reassigned in the source (`cbt = (MappersEnum)(ushort)convert...(command);`). Locals take the first
  free parameter colour in list order, heaviest first (`slot_probe.py`).

## A use in the block that stores through CSE'd addresses; a second variable from a re-read (sortAttackInfoTribeIDArrayBasedOn, processDamageToBuilding)

- **Per block a candidate is either referenced or live-unused.** A sort loop's swap block stored through the
  CSE'd `lea` addresses of `a[index]` and `a[index + 1]` only, so the index counted as live-unused there (-28)
  and ranked below the two loaded values (-168 against -144). `index++` written in both arms of the swap `if`
  (the `for` increment removed) references it in the swap block: it is served first and takes edi, and the
  compiler merges the two `add`. 94.5 -> 100 together with the next point.
- **Ties at equal key are served by descending candidate id**, so the later-declared of two equal values goes
  first: `current` declared in front of `next` gives current ebx, next ebp.
- **A store of a value that sits in eax just in front of a call, repeated in each arm, with a later reload from
  the stack**, is a second variable assigned in each arm from a re-read of the field. The re-read folds into the
  value already in eax, and the first variable no longer crosses a call, which takes it out of the callee-saved
  race (processDamageToBuilding: playerID then gets ebx).
- **Two stores of one constant at the end of several identical arms as immediates** in the original, where ours
  has `mov eax, K` and two register stores: one of the stores is written once after the switch behind a test of
  the other flag, which jump threading removes. One store per block has benefit 0; two have 1 and keep the
  register.
- Several values of one meaning sharing a dead parameter's home slot are one source variable reused, not a
  local per arm.

## The rotation follows the block order at allocation time, not the final layout (createAnimal 0x00525BA0)

The four tail arms of createAnimal reload the spilled `x` and `y` for a call each, and the original's registers
(lion edx / eax, deer eax / ecx, rabbit ecx / edx, camel eax / ecx) fit no rotation in layout order. They fit
exactly one in the order deer, lion, rabbit, camel: the source order of the arms. The source had the lion call
inside the lion arm of an earlier size test; written as its own chain after that test
(`if (deer) ... else if (lion) ... else if (rabbit) ... else if (camel) ...`) the lion re-test leaves no
instruction, the lion call block is laid out directly behind the lion size store (layout: lion first), and the
registers follow the source order. 96.5 -> 100.

When the registers of several arms fit no rotation in layout order, solve for the block order in which they do
chain; that is the source order. Signature of a chain split off from an earlier test on the same variable: a
plain store sitting between the argument loads and pushes of the first-laid-out arm, with that arm's registers
skipping one that is still busy.

Two more forms from the same batch:

- **A single initialisation of a memory-homed local in front of an `if`** gives a `mov [local], K` between the
  `cmp` and its `jcc` as well, where the jump target never reads the local (commandUnitsToLocation 0x00526F00,
  96.8 -> 100: `noneCommanded = TRUE;` once in front of `if (size > 0) { do ... }`, with a dead address-taking).
  The store in the entry block also moved the keys of `this`, the index and the constant 1 apart (-71 / -73 /
  -75) and broke their tie the original's way.
- **Identical arms as a sink blocker.** A single-use sign-extended load is sunk into the arm that uses it as a
  16-bit copy; used in two blocks it stays a `movsx` in front of the branch
  (applyUnitTopSpeedDelayBasedOnTribeSize 0x00524EF0, 94.2 -> 100: the four swap stores in two identical arms).
  This replaces a volatile read, which costs `mov r16` plus `movsx r, r16`. Which test to use: a `this` field
  leaves a dead `cmp mem, imm` behind; a register candidate is deleted but changes the colouring elsewhere; a
  stack-homed flag assigned a constant just before (`swapped = TRUE; if (swapped > 5)`) is deleted and changes
  nothing.
- A named `int` local whose last use is an index multiply gets the `imul` in place and counts three references
  in that block; a local that needs a conversion at the use leaves the multiply on a block-local temporary and
  counts one (predictUnitInterceptPosition: 44 against 20).

## The order of the terms of a reassociated sum; two arms against three (drawFlagsAndUnitDestinations 0x00523A30)

- **Sum order.** The original adds `x, frame, rallyIndex, y`; ours added `x, frame, y, rallyIndex`, whatever
  the source order of the operands. In this function the register terms of a reassociated sum come out in
  descending order of their variables' first reference: the latest-referenced variable is the accumulator, the
  memory term second, then the rest, the earliest last. `int y = 0;` at the top of the function (dead, no code)
  with `y` assigned later moved its term to the end. An uninitialised declaration changes nothing. Worth trying
  on the functions listed as open for operand order (`determineBuildingEntranceFromCustomArea`,
  `MenuItemActionHandler_UnusedChooseAvailableKeeps_Main`, CrusadeMap_DoEveryFrame's eight `lea`).
- **Two identical arms of one test are merged before allocation; three arms of two tests survive until after
  it** (the `--uses` listing of a two-arm form shows one store line and no test constant). Only the three-arm
  form changes which candidate keeps a register. Here it gave the constant 1 its register (edi) in a loop body
  where every callee-saved register was taken, and the loop index fell back to a short piece around the call.
  The first-round keys barely moved; the re-split piece's store count decided it.
- **`cmp mem, mem`**: the left operand is the one loaded (`mov r, [left]; cmp r, [right]`). `cmp [left], r` with
  the right side loaded came only from a volatile read of the right operand.
- A `self` local with a volatile cast for a call's `this` was not needed once the allocation around it was
  right: plain `this` gives the original's reloads (in the preheader and at the loop top that the entry `jmp`
  skips).

## A per-arm statement can also be what keeps `this` in a register (giveTribeMoveInstruction 0x005263A0)

53.9 -> 100. The reverse of the executeDefaultCastleAIV lever. The original keeps `this` in memory at entry and
in the second loop and reloads it; ours gave `this` edi for the whole function. First-round keys in ours:
`this` 280, x1 230, y1 228, the target unit's offset 138, targetUnitID 79; the original needs offset > x1 > y1
> targetUnitID > `this`. Almost all of `this`'s key came from `++this->ALG_ResultTileIndex` in every arm of the
first loop's chain (each arm at weight 2). Deleting one such statement as a test took the ratio from 0.67 to
0.97 in one step.

- The fallback search behind a re-test: `if (store == 0) { ...; if (!found) { store = 1; ALG = 0; } }
  if (store == 1) { find(N); ++ALG; }` in place of a call in the `!found` arm plus an `else if (store == 1)`
  arm. Same instructions, two arms fewer: `this` 240 -> 92.
- Two arms share one `++this->field` behind an inner if / else: `this` 92 -> -4.
- `defensive || climbing` as one arm: an `||` arm is laid out behind the rest of the chain, so the chain's last
  arm no longer falls into the join, and the join with everything up to the next unconditional jump moves behind
  the first arm that jumps to it. Signature: `cmp a; jne L; cmp b; jne L` to one block right behind the first
  arm.
- A named local read once per arm (`delayIndex`) is one more candidate in the block in front of the arms;
  removing it flipped a 4-point piece race in round two.
- `int const previousState = unitState;` after the first test, used for a later one: `movsx edi, cx` and
  `cmp edi, K` where a re-read of the short gives a 16-bit compare.

When the original keeps `this` (or any long-lived value) in memory and reloads it, look for a per-arm statement
on it that can be written once behind an inner if / else or a re-test; the late tail merge gives the same
instructions either way.

## Slot order through variable identity; one flag with a stack home; loop form (spawnQueuedReinforcementWaves 0x00527440)

95.7 -> 100 with three plain changes.

- **Two stack slots swapped with identical instructions.** On a small frame the heavier local gets the lower
  address (`slot_probe.py` prints the weights). A variable reused for two unrelated purposes sums both weights:
  `_unitType1Count` was also the siege loop's row offset (weight 13 against the tracker's 10). As its own
  variable (`siegeRowOffset`) the count is lighter than the tracker and the slots are the original's. The
  reverse case exists too: two of ours that are one variable in the original.
- **`xor r, r; mov [slot], r` at entry, with memory use in one path and register use in another**, is one
  variable held in a register piece with a stack home, not two flags (`anySpawned` for `siegeSpawned` +
  `goodsSpawned`). Where it is initialised relative to its neighbours sets the order of the entry stores.
- **A zero compare inside a loop taking another zero register than the code just in front of it**: try the other
  loop form. As `do { } while` the zero's piece was split at the loop and the loop piece took ebx; as a `for`
  (or `while`) it is the original's esi.

## Lessons of the agent passes of 2026-12-22

Twenty-eight functions were worked by one agent each in an afternoon; thirteen reached 100%, five more moved
above 96%. What made the difference, in the order it mattered:

1. **Rank by structure, not by the raw score.** Count differences per mnemonic (`delta`) first, then mnemonic
   similarity (`kind`), then instruction count and size, and only then registers. A register swap between two
   values with the same instructions around them is noise from close or tied keys; a variant must never be
   rejected for it. traceAndCommitPathPlan had been stuck because the structurally right variant scored lower
   raw; ranked this way it went 64 -> 70 in one pass and showed exactly one open item.
2. **Read the rows, not the ratio.** `quick_diff.py --sbs` with the register-anonymised filter turns a
   thousand-line diff into a list of real defects with source lines: signedness, a `switch` against a compare,
   a branch against `setcc`, a load in front of an operation, a call shared after an if / else, a missing call.
   Count calls per callee on both sides.
3. **The unit compile is not the last word.** It collapses jump targets and stack offsets. After the
   instructions are equal: compare every branch's target instruction index (`branch_targets.py`; an identical
   exit block has several copies), keep stack offsets (`-s`), and build. Three functions were "exact" in the unit
   compile and 97-99% in reccmp for these two reasons.
4. **Equal instructions with wrong scratch registers is the rotation**, and the cause sits in an earlier block
   whose instructions are equal: a single-use named local where the original has a compare temporary (or the
   reverse), a call not shared after an if / else, arms written in another order than the original's source.
5. **Who gets a callee-saved register is arithmetic**: references x 2 x candidates in the block, minus the
   candidates of every block crossed unused. The levers that came up again and again: a statement duplicated
   into (or taken out of) every arm of a chain; three identical arms of two tests (two arms are merged before
   allocation); a memory home through a dead address-taking; a store of a constant moved to where its piece
   starts; a variable split in two or two merged into one.
6. **The original's oddities are source forms, not compiler moods.** A load in front of a `sub` is a local used
   twice. Plain stores between `cmp` and `jcc` are the head of both arms, or one initialisation of a memory-homed
   local. A value stored to the stack just in front of a call in each arm is a second variable. Arms behind the
   `ret` are a re-test behind the chain. A dead load is a getter whose result an identical-arms test consumed.
7. **A structural gain can cost raw score** when it moves a long-lived value to another register
   (setTileSystemMemoryLookupArrays, setConstructionGFXLayerBasedOnPlacementChecks). Keep the status line, add
   the counted note, keep the old source in `status/best-raw`, and write down which key order the original
   needs; that is the next task, not a reason to revert.

How the work was organised (for the next session):

- One agent per function, a shared brief file with the rules, the tools and the pattern list; every new rule
  goes into the brief at once, so the next agent starts with it. Agents only compile variants in their own
  scratch folder (unit quick diff and the cdb probes); they never build, commit or edit the repository.
- The main session applies a variant, verifies it in one unit compile, carries it to a second worktree
  (`match103`, same path length, detached at the branch head) for the full build and reccmp, and commits from
  the first. Builds and agents then never write the same PDB.
- An agent that is cut off leaves its variants on disk without its ranking: score every `.cpp` in its folder
  (`recover.sh`: one structural line per variant) before anything else, and ask it for a hand-over when it
  can be resumed.
- A header type that the listing contradicts is reported with the evidence and measured with a local
  workaround; the main session changes the header in a commit of its own.

## The fold order in FoldTooCheapDefs decides which constant pieces exist; epilogue pops as successors (processEntityDamageToUnit 0x00531920)

96.3 -> 100. The function was the case the old status line called "one side of a tie that moves with the
declaration count". What moves is this:

- **Fold order.** `FoldTooCheapDefs` walks the candidates in number order and folds cheap definitions (`lea` of
  an address) into their uses. When the inner `lea` candidates have higher numbers than the outer address
  candidates (`&unitType`, `&health`), all of them fold. When the inner ones fold first, the outer ones get the
  never-fold bit (f5 = 5 in the `FV` lines of `color_probe.py`) and stay candidates through `Spillcosts`. That
  shifts every key, gives one re-split round fewer (9 against 10), and the zero is cut into other pieces: in
  the wrong cut one piece covers a compare block it should not and the other loses a store, so its benefit is
  0 and it is written as immediates.
- Candidate numbers are a permutation that moves with the set of locals in the function. One named local more
  or less flips the fold order; here `int const _attackerOwner = entity.owner;` passed to a call changes no
  instruction by itself and restores the two zero pieces. `typedef` padding behind the includes does nothing
  for it. When constant pieces flip with unrelated locals, compare the `FOLD` lists of two variants first.
  The form is fragile: a later added or removed local can flip it again.
- **A store scheduled on the wrong side of a neighbour just in front of an epilogue.** `sched_probe.py` showed
  the scheduler ranking by height plus successor count: a store through esi / edi had 8 successors against 6
  for the `movsx` beside it, two of them the epilogue's `pop edi` and `pop esi` in the same block. Written as
  `if (cond) { rest of the arm } return FALSE;` in place of `if (!cond) return FALSE;`, there is a label in
  front of the epilogue, the pops are no successors, and the `movsx` goes first. The early exit then also
  lands on the arm's own epilogue copy.
- A count read through a named index local in each test of a chain (`playerDataArray[_unitOwner].healerCount`
  three times, no local for the count) puts index and count in the same register (ecx), as the original has
  them.
- Height tests written on the fields (`terrain + building > entity.height`), no locals: the only form with the
  original's load order. Named locals in seven spellings, the dead early initialisation among them, did not
  move it.

## A rotation step that leaves no instruction is still missing a source form (shootProjectile 0x00532700)

Open case, recorded so that it is not rediscovered. One call's argument loads start one rotation step late
against the original. What was measured about steps:

- A memory-memory compare in front of **three** identical arms gives one rotation step; after the late merge
  the `cmp` is deleted but its load stays as a dead `mov`. With two arms both the `mov` and the `cmp` stay. With
  `cmp mem, imm` tests in three arms nothing stays and there is no step.
- A temporary in the same block right in front of the disputed one, with only one scratch register free, resets
  the rotation: the source order of the arms then cannot move it.
- Equality tests on a parameter propagate the constant into the arm and stop the arms from merging; tests
  through a global array element turn the row index into a candidate.

## RegAssign decoded: preference, then rotation, then first free (c2.dll 0x10bda7c0, regasg.c)

The "rotation" of the sections above is `RegAssign`, called for every block-local temporary from
`RegAssignDsts` (0x10bda5c0) while `RegSimpleAssignBody` walks the tuples in order. `regassign_probe.py` prints
one line per call: source line, temporary, opcode, preferred register, where the rotation pointer stands, the
register taken and by which path.

1. **Preference.** The temporary's record holds a preferred register at +0x30. It is preset for some temporaries
   (the copy of a register candidate prefers that candidate's register); when empty, RegAssign fills it for a
   copy-like tuple whose source is a register and for opcode 0x12 with a plain `[base]` operand. If that register
   is free and not in the temporary's conflict set the temporary takes it and **the rotation does not move**.
   This is the mechanism behind "a copy lands in the register it was copied from".
2. **Rotation.** `_NextIntPos` (0x10d0f854) points into `_IntPhysRegs`. The search starts at the pointer, runs over
   eax, ecx, edx with wrap-around, takes the first register that is free (`_RegMap`) and not in
   `_BvConflicts[reg]` for this temporary, and sets the pointer to the entry behind the one taken. RegAssign is
   the only caller of `CmdSetNextPos`, so the state is carried from block to block in tuple order.
3. Then the first free register in list order (pointer untouched), then a spill.

Consequences that were measured on shootProjectile:

- **A temporary that has only one register to go to resets the rotation.** With eax and ecx busy, the temporary
  takes edx from any starting state and leaves the pointer at eax. Whatever earlier blocks did is erased there, so
  the source order of earlier arms cannot move anything behind such a temporary.
- **`push [mem]` is split into `mov t, [mem]; push t` during allocation** (temporaries with the highest numbers);
  stack-homed parameters pushed once are these temporaries, not colouring candidates, and each takes one rotation
  step. The loads are hoisted over earlier pushes by the scheduler afterwards: read the order in
  `tuple_dump.py --at update`, not in the listing.
- An explicit multiply for an array row (`unitID * sizeof(Unit)`) is one common subexpression for the whole
  function where the subscripts were separate per arm; do not use it to name an index."

## Four source forms from giveTribeAnInstruction (0x00527C80)

- **A local takes over a parameter's home slot** while the parameter stays live in a register. The giveaway is a
  store to the home with the parameter's register still used as the parameter afterwards.
- `setne` + `lea r, [r + r + K]` is `cond ? K + 2 : K`; `cond * 2 + K` assigned to a short gives 16-bit `add`s.
- "The index is not advanced because the member leaves the group" is `++` after the call and `--` in that arm
  (`sub [counter], 1`); the decompiler shows a second index variable.
- `cmp [index], size; jl top` followed by the exit is `do { } while (index < size); return X;`, not an early
  return inside `while (true)`.

## Solving a block of plain stores from the scratch registers (spawnProjectileEntity 0x00404AE0)

98.4 -> 100. A block of a dozen `field = (short)parameter;` stores was instruction-exact but two stores were
issued in other places and with other registers. The scheduler issues loads early and plain stores late, so the
listing order says little about the source order; the registers say it exactly. Method:

1. `tuple_dump.py --at update --lines` for the block: which loads are temporaries (`tNNN`, one rotation step
   each) and which are colouring candidates (already a register; a parameter stored to two fields is one).
2. `regassign_probe.py`: where the rotation pointer stands at the block's first temporary.
3. Read the original's registers as a rotation sequence. Here: spawn time ecx, variant ax, owner cx, and unit ID,
   target x and target y all in dx. With the pointer arriving at ecx that is the order spawn time (ecx), one
   temporary (edx: the unit ID), variant (eax), owner (ecx); the two targets come after the candidates microX
   (ecx) and microY (eax) have started, which leaves them only edx, twice.
4. Write the statements in that order. One compile, every register and the issue order right.

Consecutive loads into the same register in the original (`mov dx, a; mov [..], dx; mov dx, b; mov [..], dx`)
mean both other scratch registers were busy at that point of the source, and the scheduler has to keep such a
chain in source order. A named local for a global read early (`spawnTime`) was not needed: the scheduler hoists
the load by itself, and as a named value it is a candidate that takes eax and shifts everything.

## A loop counter can share the slot of a dead local, if it is listed right behind it (processEntityHitBuildingOrUnit 0x00407190)

Two slot defects fixed with `slot_probe.py` and the side by side with stack offsets (`--sbs -s`):

- Two neighbours swapped at weights 10 and 9: count the references of the heavier one. An early `return x`
  inside an `if` plus the final `return x` are two loads; one `return x` behind an if / else is one.
- A value in the wrong slot although its weight order is right: slots are shared. An element takes an existing
  colour **from the newest backwards**, so it joins the last listed element it does not interfere with. The
  original's loop counters shared the slot of `result` (dead across the loops); ours joined a lighter local
  listed later. Making the two block-scoped counters one variable doubled the weight and put it right behind
  `result` in the list. When a slot is off by more than one, look for the element the original shares with.

## A named local for a block-local sum removes a rotation step (UpdateOutpostBuilding 0x00411540)

`int const centerX = b.x + half; xEnd = centerX + R; x = centerX - R;` makes centerX a colouring candidate whose
definition is the sign-extending load itself: no temporary, no rotation step. Written out twice
(`b.x + half + R`, `b.x + half - R`) the compiler shares the sum as a block-local value, the load is a temporary,
and the rotation is one step further for everything behind it. Signature in the original: the instructions of
the block are ours, and from one load on every scratch register alternates the other way (eax / edx swapped
with ecx busy). `regassign_probe.py` shows the missing step: list ours, mark the first temporary whose register
differs, and look for a load just in front of it that ours does not list (it is a candidate in ours).

The same block had the second sum built in the wrong register (`add esi, eax` for `add eax, esi`): as a named
local the result goes to the register of the load; as a shared expression it stays in the register of the
operand that dies (the half width).

## A constant initial value in its own stack slot (UpdateArmory 0x00412730)

Signature: `mov [slot], K` at function entry, the slot the lightest of the frame (two references), and one
`mov r, [slot]` far below in front of a loop whose variable starts with K, where plain source would give
`mov r, K`. A variable initialised at the top and used in the loop does not reproduce it: the whole web is
spilled and the loop works on memory. Two variables do: one set at entry that has a memory home
(`if (false) keepInMemory(&initial);`), and the loop variable initialised from it. The frame grows by the slot,
as the original's does. A volatile local gives the same two instructions but changes where constant pieces
start; prefer the dead address-taking.

## Raising a slot weight without code: three identical arms (processDamageToBuilding 0x00516B80)

99.1 -> 100. Two locals sat in each other's stack slot with weights 9 and 7 (`slot_probe.py`); the original
needs the lighter one to be the heavier. Stack weights are counted when the slots are laid out, before the late
merges. Statements written in **three identical arms behind two `cmp mem, imm` tests** are three sets of
references at that point; afterwards the arms are merged and both tests are deleted, so the code is unchanged:

```cpp
if (DAT_A.field == 23456) {
    replaced = TRUE;
    destroyNormally = FALSE;
} else if (DAT_B.field == 12345) {
    replaced = TRUE;
    destroyNormally = FALSE;
} else {
    replaced = TRUE;
    destroyNormally = FALSE;
}
```

Each such place adds two to the weight of every stack variable stored in the arms. Two identical arms do not
work (merged before the count, or the test stays). The tests must compare memory with an immediate; globals
that the surrounding code does not hold in a register are the safe choice. After the swap, the two
initialisation stores at entry were in the other order; declaring the two locals the other way round fixed it.

Use with the side by side that keeps stack offsets (`--sbs -s`): rows that differ only in `[esp + N]` are this
problem, and the pair of slots tells which two variables to compare in the probe's list.

## Raising a colouring key without code: the three identical arms again (UpdateKillingPit 0x0041E650)

52.9 -> 100. The function was instruction-exact with one permutation: the original holds DAT_CurrentBuildingID in
edx and everything else in ecx, ours the reverse. "ecx is refused to the ID" turned out to be plain colouring
order: a candidate takes the lowest register that no already-coloured overlapping candidate holds. Ours served
the ID (key 42) before the animation frame (key 34), so the ID took ecx and the frame edx. In the original the
frame is served first.

The three identical arms behind two `cmp mem, imm` tests are counted at colouring time as well as at slot
layout time: a statement that uses a register value, written three times, is three sets of references for that
candidate. One place around `animationFrame = frame;` put the frame in front of the ID; the arms and tests are
gone from the code.

So for a function that is exact except for a permutation of registers:

1. `color_probe.py` rounds: list who is served in which order with which legal set.
2. Read the original's registers as that list in another order (lowest legal register first: eax, ecx, edx for
   values that cross no call; esi, edi, ebx, ebp for the others).
3. Raise the candidate that has to be served earlier: a statement that uses it, in three identical arms.

Two smaller things in the same function: `cmp a, b` with the two registers the other way round is the source's
operand order; and a `push` hoisted in front of a branch (head merge of two arms that both begin with it)
disappeared with the `if` written the other way round (`>=` with the long arm inside).

## Keeping a value alive behind its last use: tests on the register that vanish (placeOilsmelter 0x00508030)

98.0 -> 100. The original computes a row offset in a copy (`mov edx, edi; imul edx, edx, 0x32c`) where ours
multiplied in place (`imul edi, edi, 0x32c`), one instruction fewer. A copy of a register candidate prefers the
candidate's register and takes it when the candidate is dead (RegAssign's preference path); the original's copy
did not, so its candidate was still alive there although nothing uses it afterwards.

Two tests on the value itself, in front of three identical arms that hold the next statement, keep it alive and
leave no code:

```cpp
buildings[smelterID].quarryStockpileID = tileBuildingID;   // the copy now goes to edx
int campIndex;
if (smelterID == 1234567) {
    campIndex = 0;
} else if (smelterID == 7654321) {
    campIndex = 0;
} else {
    campIndex = 0;
}
```

The arms are merged and both `cmp reg, imm` are deleted by the late flow passes. The arm body must be a real
statement (an initialisation that is needed anyway); arms that only hold `goto` are folded before allocation
and change nothing, and a `?:` with three equal values is folded by the front end. The same tests on a memory
operand of the value (`buildings[smelterID].field == K`) do not keep the register alive.

This is the third use of the three identical arms (slot weight, colouring key, liveness). Wherever the original
refuses a register to a temporary although its holder looks dead (a load that does not reuse its base
register, a copy in front of an in-place operation), try it first.

## Limits of the three-arm levers (measured 2026-12-23)

- **They favour short-lived candidates.** The arms are extra blocks. A candidate used in them gains references,
  but every candidate that is live across them pays for crossing them, the used one included. A value that lives
  a few blocks (the frame of UpdateKillingPit, the constant 1 of UpdateMaceman) rises; a value that lives through
  the function falls (the mission pointer of SetupSkirmishMode went from edi to ebp, the variance of
  sellExcessGoods from -4 to -8, both the wrong way). To move a long-lived candidate up, the short-lived one in
  front of it has to come down, which the arms cannot do.
- **The arm body must compile to the same registers in every arm.** A statement with one scratch temporary takes
  eax, ecx, edx in the three arms and the arms do not merge (SetupSkirmishMode: nine instructions more). Use a
  store from a register, a constant store, or a load into a named value.
- **The test globals must be untouched by the function.** Fields the function has just assigned are folded
  (tests stay or change the code). Arms with a call in them keep their tests.
- More than three arms give more weight (five flipped the tribe and unit IDs of recruitHarrassingSiegeEngines)
  but the load of the first test then stays behind as a dead instruction.
- Spilled register values have no plain stores: the slot-weight use needs a variable that is stored in source
  (budgetFloodFillOnCertainPathLayer, ParseCampaignMapHotspotBitmap: no gain).

## `movsx r, mem; test r, r` where ours folds to `cmp mem, 0` (computeAIZoneLayer 0x004A4470)

88.8 -> 97.8. A zero test of a short array element that the original does through a register. No spelling of
the test itself keeps the load (int local, `!x`, a one-case switch, casts; a volatile read gives a 16-bit
load). The liveness lever does: the int local, its zero test, then two tests on the local in front of three
identical copies of the block that follows, here a whole `if` with two `continue` inside. Blocks with
`continue` and nested conditions merge as well as single statements do. With the value a register candidate
the loop counter beside it takes the next register, which was the visible symptom (every scratch register of
the loop one off).

## A row index as a colouring candidate removes a rotation step (shootProjectile 0x00532700)

93.2 -> 99.7 after three passes. One call's argument loads started one scratch register late. No instruction
was missing: the original's row index (`mov edx, eax; imul edx, edx, 0x490`) is a colouring candidate there,
ours was a scratch temporary. A temporary takes a rotation step (and, with only one register free, resets the
pointer); a candidate is coloured before and leaves the pointer where the previous block left it.

A subscript value becomes a candidate when it crosses a block boundary: a test that reads the element through
another base (`DAT_UnitsState.units[unitID].x` where the rest uses `this->units[unitID]`) computes the index in
front of the branch, and the `lea` with `this` comes behind it. Written as vanishing tests in front of identical
copies of the statement, this costs no code. The candidate then has to be served after the value it must not
displace (here the unit ID in eax): count the keys in `color_probe.py --uses` and add tests that reference the
other value until it leads (relational tests, `unitID > K`; equality lets the compiler substitute the constant
in the arm).

Before assuming an invisible register holder, check whether the value in front of the disputed temporary is a
temporary or a candidate in ours, and which it would have to be for the original's rotation.

## A dead `lea` behind a byte compound assignment takes the base register only inside a block (UpdateMaceman 0x00560700)

99.9 -> 100. `moats[moat].diggerCrowding -= 20;` on a byte compiles to `add byte ptr [esi + G], 0xec` followed by
a dead `lea r, [esi + G]` (the address temporary of the compound assignment, left behind when the address is
folded into the `add`). `r` is the base register when another statement follows in the same block, and the
temporary's own colour (eax here) when the statement is the last one of its block and the next statement sits at
a join. The original had `lea esi, [esi + G]; jmp L` where ours had `lea eax`: the statement behind the `if`
(`targetingType = UIT_NO_TARGET;`) written in both arms (at the end of the block and in an `else`) gives the
same instructions, the stores are merged late, and the `lea` is the original's. The spelling of the assignment
(`-=`, `= x - 20`, `+= -20`), an `else` around it, three identical arms and one variable for both moat blocks
change nothing.

## A zero store per iteration becomes stores in front of the loop, behind the loop's own initialisations (RenderGreatestLordScreen 0x004D5810)

99.9 -> 100. The original's preheader read `mov eax, 1; mov edx, <matrix row>; eight zero stores; loop`. Any
zeroing written in front of the loop (`memset`, eight assignments, a loop of its own, three identical arms
around it) comes out in front of the strength-reduced row pointer: that pointer's initialisation is appended
to the end of the block in front of the loop, and the scheduler keeps IL order between instructions of equal
priority (`sched_probe.py --all` shows the block). `points[player] = 0;` inside the loop body gives the
original's order: with a constant trip count the compiler takes the store out of the loop as one store per
element and appends them behind the initialisations already there. A `memset` inside the loop stays inside.

Signature: N constant stores to consecutive array elements directly in front of a loop with N iterations and
behind the loop's pointer / counter initialisations. Write the store in the loop.

## Keeping a value alive past a product so that its store is not shared (executeDefaultCastleAIV 0x004F0060)

99.7 -> 100. At a join the original had `lea edx, [eax + eax*4]; lea ecx, [ecx + ecx*4]; store x; store y`: x
first, and x in a register of its own although its source (the grid X in eax) is not used again. Written
x first in plain form, the product is made in place in eax, `mov [x], eax` becomes identical to the x stores of
three earlier arms and is merged with them (968 instructions against 971). The old form (y first) avoided the
merge at the price of the order.

Form that matches: the grid X as a named local assigned in both search arms, `x = gridX * 5;`,
`int const y5 = gridY * 5;`, then two vanishing tests on the local around the y store
(`if (gridX > K1) { y = y5; } else if (gridX > K2) { y = y5; } else { y = y5; }`). The tests keep gridX alive
past the product, so the product cannot be made in place; the arm bodies are plain stores of a named value
(no temporaries), so the arms merge and the tests go. With the tests on the field (`this->...GridXPosition`)
the compiler stops keeping the field in a register across the join and reloads it; with the product inside the
arms each arm takes another scratch register and nothing merges.

Second item of the same function: six arms ended in `stables = 0; tunnelersGuilds = 0;` and the merged block
had the two stores in the other order than the original. Swapping one arm changes nothing, swapping all six
gives the original's order: the merged block takes its order from the arms only when they all agree.

## A load on every edge that skips a block: one arm per failed test (TriggerPlaceBuildingCommand 0x004451C0)

99.6 -> 100. The original loads the clicked Y at the tile inside `if (a && b && c) { ... }` and once more in a
block that all three false edges of the test jump to, in front of the code behind the `if`; the path through
the block jumps past that load. In the original this is the allocator's enter-load of the global on the three
edges (one airlock block per edge, identical, merged late).

- `int y = Y;` in front of the test and `y = Y;` at the tile: the first load sits between the `cmp` and the
  `je` of the first test (one instruction misplaced).
- One `else { y = Y; }`: the load is in the right place, but with one shared block on the false edges two other
  globals (`buildingPlacementFail`, the last drag tile) gain a register piece (three `cmp [mem], ebp` become
  `cmp edx, ebp` plus loads). Volatile reads of those globals disturb more than they repair.
- **One arm per failed test with the same statement:**
  `if (!a) { y = Y; } else if (!b) { y = Y; } else if (!c) { y = Y; } else { ...block... }`. At allocation time
  each false edge has its own block, as the original's airlocks, so no other web gains anything; the three
  identical blocks are merged afterwards. Exact.

Signature: an instruction that the original has at the head of a block reached only by the false edges of an
`&&` chain, where ours has it hoisted in front of the chain (or between a `cmp` and its `jcc`).

## One immediate zero among register zeros: the store sits where the zero has no register yet (findLinkageBasedPathThroughFreeTiles 0x00497B80)

99.4 -> 100. The original stores `mov [distance], 0` (immediate) right beside `mov [result], edx` with edx the
zero register. Types (int, short, long, float, pointer, array or struct with an initialiser, volatile) do not
produce that; position does:

- The zero's register piece starts at its first use in IL order and takes a register that is free from there on.
  `sched_probe.py --all` shows the IL: with `distance = 0;` as the first zero use right in front of the queue
  set-up, `xor edx, edx` is created there and all three stores use edx.
- `distance = 0;` between the reads above it (`_writeIndex = ...; _readIndex = ...; _curGen = ...;`), where edx
  is busy with those loads: the store stays an immediate and is not part of the piece. An immediate store has no
  predecessor, so the scheduler lets it sink to the end of the block, where it lands behind the other immediate
  stores (IL order among equal priorities) - the place it has in the original.
- `result = FALSE;` must then be the first zero use in front of the queue set-up, or the zero's piece starts
  later, takes another register (ecx) and the set-up's temporaries change registers.

When one zero store is an immediate and its neighbours come from a register, look for the IL position (not the
listing position: stores without a predecessor sink) at which the constant's register is taken by something
else.

## A store on the wrong side of a `push`: repeat it behind the vanishing arms (findNextTileInExistingSearchThatIsModuloDistanceAway 0x00496F90)

98.4 -> 100. The function uses three identical arms (`_result = 0;` behind two tests on the first queued tile)
to make that tile a register candidate. The merged store then comes from the arms, which lie in front of the
join block; the saves of the callee-saved registers are placed in the join block, so the store was issued in
front of `push edi` where the original has it behind (`sched_probe.py --all`: IL order store, pushes; both have
the lowest priority and keep IL order).

The same statement once more behind the arms (`if ... { _result = 0; } else if ... else ...; _result = 0;`):
the arms keep their effect on colouring (they are still there when `Color` runs), their stores are dead and go,
and the store that stays is in the join block behind the pushes. Unit compile exact.

General form of the trick: when vanishing arms are needed for allocation but their statement must be in another
place in IL, write the statement again where it belongs; the arms' copies are dropped late.

## One reference more through split case groups (shootProjectile 0x00532700)

99.7 -> 100. The last difference was one jump table entry: the original's case 4 sets only the y offset (its
entry points behind the x store of case 1); ours had case 4 falling into case 1. As its own
`_offsetY = 0; break;` the table is right, but y then has one reference more than x - the two tied before - is
served first, and x and y swap eax / edx in the whole function (75.7%).

Three identical arms around an x store add two references (three copies against one) and overshoot or do not
merge. **Two case groups with the same body add exactly one**: `case 2: _offsetX = 0; break; case 6:
_offsetX = 0; break;` in place of `case 2: case 6:`. Both groups are still separate when `Color` runs and are
merged afterwards; the jump table entries end up on the same block. x and y tie again, the code is the
original's.

Reference arithmetic for vanishing copies: n identical arms or case groups count n times; choose n for the
difference needed (two groups +1, three arms +2).

## `movsx` kept in front of a mask, and a computed value pinned in front of the next statement (findBestAttackTargetTileWithHeightAndOwner 0x004A6010)

98.6 -> 100. Original: `movsx eax, byte [dist]; mov ecx, [direction]; and eax, 1; add eax, eax; or eax, 1;
lea ebx, [ecx + ecx*2]; lea ebx, [ebx*4 + G]; mov [arcCount], eax`. Ours had `movzx`, the count stored before
the direction was loaded (so the direction took eax) and the store in front of the `lea`s.

Two separate causes, one form for both:

1. `((signed char)x & 1)` in one expression is narrowed: the sign extension is dead under the mask, the load
   becomes `mov al; and`, and a late peephole makes it `movzx`. Two dozen spellings of the expression do not
   change that. With the read (`int const lowByte = (signed char)dist;`) and the mask in **different blocks** at
   the time of the narrowing, the `movsx` stays.
2. A named value with one definition and one use is moved down to its use, so `count = ...; pArc = ...;
   arcCount = count;` compiles as `pArc` first. A value **defined in several places** is not moved.

`int count; if (lowByte > K1) { count = (lowByte & 1) * 2 | 1; } else if (lowByte > K2) { same } else { same }`
followed by the row pointer and `int arcCount = count;` gives both: the arms are separate blocks until the late
merge, count has three definitions, and after the merge the IL is read, mask, direction, `lea`s, store. The
scheduler then issues `or` in front of the first `lea` (equal priority, IL order) and the store last
(`sched_probe.py` on the unit wrapper that `unitqd.py` leaves in `build-RelWithDebInfo/batch/unitqd/`; on the
plain source file the allocation differs).

The arms must not store to a stack variable (`arcCount = ...` in the arms adds slot weight and moves its slot),
and tests on a global leave one load behind here; tests on the byte itself are clean.

## A `jmp` over "padding" at a loop head is a reload on the back edge (computeTribePercentages 0x005270F0)

98.3 -> 100. The diff showed `jmp 0x4` in the original where ours had `nop`, read for days as loop alignment.
Disassembling the original (`odis.py`) shows the jump goes past the first instruction of the loop head,
`mov ecx, [this slot]`: the value is in its register on entry and is reloaded only on the back edge (the
allocator's enter-load, laid out in front of the body with a jump around it).

Ours read `this` from a stack local through volatile casts on every iteration, a workaround for the plain form
in which `this` won a callee-saved register and pushed the loop index out of ebp (58.6%). The plain form plus
two tests on the index that fall away (`if (i > K1) { ++i; } else if (i > K2) { ++i; } else { ++i; }`) gives
the index two more uses at colouring; it keeps ebp, `this` is spilled, and the reload and the jump around it
are the original's. All volatile casts are gone.

Check with a disassembly before calling a `jmp` at a loop head padding: a real padding jump lands on the loop
head, this one lands behind an instruction.


## The block behind a loop decides whether its counter is reloaded at the head or on the way back (giveTribeAnInstruction 0x00527C80)

The same `jmp` past a reload as in the section above, 99.7 -> 100. A counter that gets no register in the first colouring
is cut into pieces by `InsertAdditionalSplits` (0x10b15d50). It groups neighbouring blocks that have the same registers
free, and cuts where the group changes. For a block whose successors are partly in its own group, the cut goes to the
start of each successor that is not. The loop's last block has two: the loop head and the block behind the loop.

- The block behind the loop is in the last block's group: the cut is at the start of the loop head. The start value goes to
  memory and the head loads it in every pass.
- It is not: the cut is at the end of the last block. The start value stays in its register (`xor esi, esi`) and the reload
  is only on the way back, with a jump past it on entry.

So look behind the loop, not in front of it. Here the arm had its own `return TRUE;` behind the loop, where a `break` leads
to the same `return TRUE;` behind the switch. The compiler writes the return out again for each arm in both cases, so the
listing does not show which one the source had. More than 800 forms of the loop and of the code in front of it changed nothing.


## Two values in each other's register: read the serve order, then raise the one that must come first

`color_probe.py FILE --name FUNC --uses` lists the candidates in colouring order with their keys, the
register each got and the source lines and tuples that use them. When two values sit in each other's
register through a whole block, find both in that list and work out the order the original must have
served them in: the first of two overlapping candidates takes eax, the next ecx, and so on.

MenuItemActionHandler_NewEventAction_Main (0x004B9C00): the event ID (a global held in a register over
the block, key 69) was served first and took eax; the row offset `ID * 228` (key 66) took ecx; the
original has them the other way round, so there the offset comes first. Reading the event type through
that offset in three identical arms (two tests on `pressed` that fall away) gives the offset the extra
references, it is served before the ID, and every register behind it follows: 97.4 -> 100. Arms around
the later store that also uses the offset did not move it; arms around the statement that defines the
candidate did.

A second case of the same lever, predictUnitInterceptPosition (0x00521500): the tribe ID (key 44) took edx
in round one and the target speed (key 28) failed the round and ended in esi; the original has the speed
in edx and the tribe ID in esi. `targetFactor = targetSpeed > 1 ? targetSpeed : 1;` in three identical
arms raises the speed above the tribe ID: 88.3 -> 100. The variable the vanishing tests read matters: it has
to be in a register already and unrelated to the values being ordered (`(int)unitCurrentY`, held in edi).
Tests on `this`, on a parameter still in its stack slot or on the values themselves left one compare behind
or moved other registers. Sweep the test variable as well as the statement.

## A register known to be zero replaces a literal 0 (traceAndCommitPathPlan 0x004A97D0)

Behind `if (building != 0) continue;` the compiler knows that the register of `building` holds zero. A later
`layer[n] != 0` or `flag == 0` then compiles to `cmp word ptr [..], reg` / `cmp dword ptr [..], reg`, as long as
`building` has another use that keeps it in its register. So a compare with a register in the listing does not say
that the source compares with that variable: a literal 0 gives the same instruction.

## The operands of a sum or a byte test are sorted by symbol number (renderGmOverlayBuilding 0x004E3980)

`FactCanonSort` (0x10b26860) sorts the operands of an associative tree by a descending key, so their order in the
source does not matter. For a local or a parameter the key is a hash of its front-end symbol number n:
`0x10000 | ((n & 0x7ff) << 5) ^ (n >> 11)`. It grows with the number and wraps at 2048. Compiler temporaries hash
`(n & 0x3ff) << 6`. A local gets its number at its first initialisation, not at a bare declaration.

What this moves in practice:

- A sum whose terms stand in the wrong order, or `test [table + i], reg` against `test reg, [layer + tile]`: change
  which local is initialised first, or how many locals and temporaries stand in front of it. In
  traceAndCommitPathPlan `int dir = 0;` in front of the other locals turned the operands of the linkage test.
- A long function can change far away from an edit, only because the edit added or removed a local.

## Identical arm heads are moved in front of the branch in two phases (FgTryHeadMerge)

Statements written identically at the start of both arms of an `if` are moved out of the arms by `FgTryHeadMerge`
(c2 0x10b2eb00). Phase 1 places every matched head instruction in front of the compare, unless it interferes with the
compare (`FgTupInterferesWithCCSetter`, e.g. it writes a register the compare reads). After the first such instruction,
phase 2 places everything still unmerged between the compare and the branch, in head order. So loads that the original
has between `cmp` and `je` come from reads written in both arms, and a load meant to follow the interfering one must not
be a head instruction during phase 1: a `_ReadWriteBarrier()` behind the interfering read makes the later reads depend
on it. QueueCommandCallback (99.9 -> 100): `cmp [leftClickStart], ebx` (ebx = zero), then snap, orientation into ebx,
tile Y and X, from `snap = ...; orientation = ...; _ReadWriteBarrier(); tileY = ...; tileX = ...;` in both arms.

## Constants are symbols: their count orders `[local + load]` address sums

`BuildAddr` (called by `AddrModes` in `dop2_PreLowerGlobalOpts`) makes the first operand of an OPADD the base of the `lea`;
`FactCanonSort` orders the operands by key, highest first. A load through a CSE'd address temp has the key
`0x10000 | ((id * 0x4000 + 8) & 0xffff)` with `id` the temp's front-end symbol id, so for `id % 4 == 0` the key is 0x10008,
below any local (0x100a0 for symbol 5) and the local becomes the base; otherwise the load does. Each distinct integer
constant is a symbol and takes an id where it first appears; dead code (`if (false)`) and named const copies take none.
So reusing a constant (the second vanishing test with the first test's number) removes one id before that point, and two
identical arms on a vanishing test with a fresh constant add one (they merge before allocation). MenuView_CrusadeMap_DoEveryFrame
(99.6 -> 100): one reused constant in the skirmish loop arms, one two-arm test behind the warchest block; found by a subagent
with `buildaddr_probe.py` / `fs2.py` (scratchpad ag_cm).

## A read-only stack home can be moved into a chosen colour

In `colorElemental` (c2 0x10beb760) a colour refuses an element only when the element is live at a definition of a
member, or a member is live at a definition of the element. A home with only an uninitialised read interferes with
nothing and joins the newest colour. To give that read another slot, write it as a copy from an (equally
uninitialised) variable whose home already sits in the target colour: the copy is the same single load, now from that
slot. MenuModalRenderFunction_GreatestLord (99.8 -> 100): `else { count = displayRank; }` with the display loop's rank
declared in front of count; found by a subagent (scratchpad ag_gl).

## `add r, -1` against `sub r, 1`

`x - 1` assigned to another variable than its operand becomes `lea t1, [t0 - 1]`; when both get the same register the
lea is written as `add r, -1`. A decrement in place (`x -= 1`, `--x`) is `sub r, 1`. UpdateTannersWorkshop: the blend
read into `int const current`, then `newBlend = current - 1` (UpdateArmorersWorkshop's field `-= 1` takes the same
lea through its own temp).

## Region borders decide where a constant's range is cut (InsertAdditionalSplits)

A block joins its predecessor's region only if it has a free register that no block already in that region uses;
c2 then puts split points at the last tuple of each predecessor of a block that lies in another region, cutting the
range of a register-candidate constant there. A cut piece with benefit 0 gets no register (immediates, `test`), and a
loop head in its own region re-loads its constant at the top. Moving a border: identical arms (vanishing tests) around a
statement split a block (UnitSelectionAndControls: zero kept in ebx across the loop head; unit ID reloaded after a
goto), or `_ReadWriteBarrier()` before a `break` gives an exit a block of its own so the split moves to it, with a
second barrier in another exit so the two merge again (processHelpRichTextTokens). Probes: scratchpad ag_usc2/ias_probe.py,
ag_ph3/skip_edge.py (cdb).

## Airlocks: reload blocks on the edges into a join

After allocation each edge into a join gets an airlock block with its reloads (GrgAirlockEnterloads, c2 0x10b59320); an
edge reuses the previous airlock when its reload set is the same. A target with two incoming paths blocks the head merge,
so a constant load cannot move up into a test block whose edge shares an airlock. Which edges share is set by the block
structure: in processHelpRichTextTokens a barrier arm reached by `goto` from the inner false path gives two early false
edges one block, and the index edge its own airlock (cdb probe: scratchpad ag_ph5/airlock.py --force).
