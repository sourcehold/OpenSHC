# Behaviour diff

Runs each reimplemented function that is below 100% match and its original side by side in an emulator
([unicorn](https://www.unicorn-engine.org/)), on the same generated inputs, and compares what they do.

reccmp says whether our compiled code *looks* like the original. This says whether it *acts* like it, which is the
question for a function whose match is held back by register allocation, block order or an instruction the
compiler picked differently.

**This is evidence, not a proof.** Agreement on N inputs says the two agree on those N inputs. A path that no input
reaches is never compared, so the report gives the share of the original's code the inputs reached. A divergence
is always real (see the self-test below), but "same" on a function with 20% coverage says little about the other
80%. reccmp's `--semantic-match` is the proof-oriented complement: it checks two instruction streams for symbolic
equivalence, but only where their control flow lines up.

## What is compared

For every input, both sides must:

- make the same calls, in the same order, with the same `this` and arguments: every call the function itself makes
  into another game function, and every call into Windows. A game function's argument count comes from its
  declaration in the `*.func.hpp` headers, so only real arguments are compared. Calls into the C runtime are left
  out, because the two sides link different runtimes and ours inlines part of it (`memset`, `strlen`);
- return the same value (eax, edx:eax or st0, depending on the decorated name), leave esp where it should be, and
  restore the callee-saved registers;
- leave every byte of memory outside the function's own frame and parameter slots the same: globals, objects
  reached through pointers, the caller's frame;
- or, when a run cannot finish, stop for the same reason at the same point. That means a call through a pointer
  that leads nowhere (a COM or virtual call on generated data), a write to read-only memory, or a CPU exception.
  For an indirect call, the target, `this` and the first arguments are compared.

A pointer to one of our own copies (vtable, string, function, global) counts as the original it stands for.
A pointer into the function's own frame counts as "a local" on both sides, since the two frames are laid out
differently by design.

## How a run is set up

- **One address space.** The original executable and `OpenSHC.dll` are mapped at their own bases, as in the game.
  The DLL is the normal build with every resolver off, as committed. So our code reads and writes the original's
  globals at the original addresses, and calls the other game functions through their thunks into the original.
- **Callees are the original's.** Where our code calls one of our functions directly, the first five bytes of that
  function are patched into a jump to its original. Every callee therefore runs the same code on both sides, and
  a difference can only come from the function under test.
- **Inputs are generated.** Memory that nobody wrote is generated on first touch as a pure function of (input
  number, address), so both sides see the same value at the same address whatever order they read in. The
  original's initialised data is taken from the file. The game's zero-filled data is generated. The C runtime's
  own uninitialised data stays zero, as Windows leaves it.

  Four profiles cycle with the input number: all zero, mostly small integers, a mix with edge values and pointers
  into a heap arena, and a wilder mix with random words. Every profile but the first also draws from the constants
  the original compares or masks against (and the values either side of each), so both arms of its tests come up
  more often. `this` is the class's global instance on even inputs when the game has one, and an arena pointer
  otherwise.
- **Windows is not emulated.** Each import is an `int3` stub. A call is recorded with as many arguments as the
  import takes, answered with a generated value, and the run carries on. The argument sizes come from the `@N`
  decoration in the SDK's import libraries under `MSVC1400-SP1`. The two sides link different C runtimes, and those
  make their own calls (`GetLastError`, TLS, heap) inside `atol` and similar functions. Calls made from runtime code
  are answered but not compared.

## Usage

```pwsh
python -m pip install -r tools/behavior-diff/requirements.txt

# 1. Build the DLL from every reimplemented function, with the resolvers as committed (all off).
git ls-files "src/OpenSHC/*.cpp" > cmake\openshc-sources.txt.local
python tools\reimplementation-helper\batch\build_parallel.py -j 14

# 2. Export reccmp's matches, with reccmp's own interpreter (about 90 s).
cd reccmp\dll
.venv\Scripts\python.exe ..\..\tools\behavior-diff\export_matches.py --target STRONGHOLDCRUSADER ..\..\matches.json
cd ..\..

# 3. Test every function below 100% in the status file, or a spread-out sample, or chosen ones.
python tools\behavior-diff\behavior_diff.py matches.json --out behavior-diff.jsonl
python tools\behavior-diff\behavior_diff.py matches.json --pilot 25 --inputs 32
python tools\behavior-diff\behavior_diff.py matches.json --functions 47d6a0,41e650
```

Each function prints one line: its status-file score, `same` or `DIFFERS on K` inputs, how much of the original's
and our code the inputs reached, and how the runs ended. The `.jsonl` keeps the first three differing inputs of
each function, with what differed.

`-j` sets how many functions are tested at once; the default is one per core. Each worker holds about 1.6 GB
(mostly unicorn's translation buffer), so lower it on a machine with less than 2 GB per core. A run that hits the
instruction budget on one side only is repeated with four times the budget before it counts as a difference.
A run that generates more than 128 MB of memory, following generated pointers around a loop, has run out of
budget in the same way and counts as a timeout.

## Checking the harness itself

**Self-test.** Running the original against itself must give no differences, or the harness is not deterministic.
On 7 functions of the list, 8 inputs each, it gives 0.

**Mutation check.** `mutation_check.py` breaks our copy on purpose, one instruction at a time: it inverts a
conditional jump or moves a compared constant by one. It then counts how many of these mutants the harness
catches. Only mutants on code the inputs actually reach are counted.

```pwsh
python tools\behavior-diff\mutation_check.py matches.json --from behavior-diff.jsonl --per-function 6 -j 6
```

Some mutants cannot be caught by any test. In `RenderDebugNumbersDisplayElement`, both inverted branches it
missed sit in the loop that computes a maximum the function never reads. Most of the other misses move a map
bound by one (`cmp x, 399`), which only an input exactly on the edge would show. The rate is therefore a
lower bound.

## Pilot results

25 functions spread evenly over the score range of the 141 below 100%, 32 inputs each. One of them,
`_DllMainCRTStartup`, is runtime library code and was skipped. "Reached" is the share of each side's instructions
that at least one input executed. The original's share is a lower bound, because its function sizes are estimated
from the next known function, padding included.

| Function | Match | 32 inputs | Reached, original / ours |
|---|--:|---|--:|
| `UpdateKillingPit` (0x41e650) | 52.9% | same | 64% / 63% |
| `UpdateGranary` (0x415110) | 60.9% | same | 88% / 91% |
| `updatePathLinkageLayerAtTileForSomeLogicalReason` (0x499dc0) | 67.1% | same | 81% / 80% |
| `processHelpRichTextTokens` (0x45fdc0) | 70.4% | same | 15% / 15% |
| `RenderGreatestLordScreen` (0x4d5810) | 74.1% | same | 64% / 64% |
| `UpdateSiegeTowerBuilding` (0x41fc90) | 77.0% | same | 69% / 72% |
| `RenderDebugNumbersDisplayElement` (0x4af860) | 80.6% | same | 93% / 99% |
| `isTribePathToDestinationClear` (0x524ca0) | 82.6% | same | 62% / 72% |
| `computeBuildingCategoryEntryPointAndDestroyEarlierBuilding` (0x456fd0) | 84.8% | same | 60% / 64% |
| `takeScreenshot` (0x479540) | 86.8% | same | 8% / 8% |
| `RenderBuildingMenu_ChapelAndChurch` (0x43c1e0) | 89.1% | same | 20% / 20% |
| `processEntityHitBuildingOrUnit` (0x407190) | 90.9% | same | 14% / 14% |
| `RenderPlayerInfoOnHoverDisplayElement` (0x4b0390) | 92.2% | same | 50% / 52% |
| `UpdateOutpostBuilding` (0x411540) | 93.0% | same | 40% / 42% |
| `placeRock` (0x4fb4d0) | 93.5% | same | 77% / 78% |
| `findFreeTileNearby` (0x5371f0) | 94.7% | same | 25% / 25% |
| `updateAmbientSoundStream` (0x44bce0) | 95.5% | same | 47% / 48% |
| `processEntityDamageToUnit` (0x531920) | 96.3% | same | 32% / 35% |
| `createCompoundAddressBasedOnSelectedProvider` (0x47d6a0) | 97.2% | same | 42% / 42% |
| `MenuItemActionHandler_NewEventAction_Main` (0x4b9c00) | 97.4% | same | 6% / 6% |
| `MenuView_CampaignUnk_Prepare` (0x4dcc90) | 98.2% | same | 64% / 67% |
| `moveTribeToNearbyClearTile` (0x52a640) | 98.4% | same | 80% / 100% |
| `UpdateTower4` (0x41eda0) | 99.0% | same | 83% / 85% |
| `resetVariousCountsAndStatisticsAndStartGoodsAndResources` (0x455e10) | 99.3% | same | 85% / 92% |

Each artifact the pilot exposed was a harness problem, and was fixed before this run:

- A callee's direct calls to our own functions ran our code where the original runs its own. These calls are now
  redirected to the original.
- The callee reuses its parameter slots as scratch space. They are no longer compared.
- The original's C runtime read generated junk as its own state (`atol` -> `_getptd` called through it). The
  runtime's uninitialised data now stays zero.
- Two stores in one block, scheduled in a different order, faulted at different addresses on an out-of-range
  index. A write to read-only memory now completes its block and is compared as memory.
- Our resolver thunk for a member function with a `float` parameter calls the original one level deeper. It is now
  recognised as a thunk.

Mutation check on the first 17 of these functions (it was cut short for memory; 6 mutants each, 32 inputs):
**42 of 64** mutants on reached code were caught, and 38 more mutants were on code no input reached.
