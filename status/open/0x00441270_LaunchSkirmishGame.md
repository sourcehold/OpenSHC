# LaunchSkirmishGame (0x00441270)

- Score: **99.8%**
- Source: `src/OpenSHC/UI/Actions/LaunchSkirmishGame.cpp`

## Status line

Frame and size equal (5057 bytes, map file name buffer of 1008 bytes at the original's offset); no store is written in two arms any more. The trail type is tested through the global after it was saved, the points and the bar level are stored directly, the tile is a local and the flag height is written in both height arguments, the neutral keep's id is cleared right behind placeBuilding, and the saves, restores and settings are in the original's order. The chosen positions are an array, which puts all saved arrays and numbers in the original's stack slots. The AI number statement in three identical arms on vanishing tests of the AI entry (eax and an immediate 1 behind the two stores, as the original) and aivID set in three arms (the loop's player pointer stays on aivID). StartGoods and StartingTroops are globals of their own as in the original, so their row addresses stay in a lea and the gold read is in front of the copy by itself. Left: register and listing details only (structure identical)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/UI/Actions/LaunchSkirmishGame.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/UI/Actions/LaunchSkirmishGame.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/UI/Actions/LaunchSkirmishGame.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-22, looked at, not changed)

`unitqd.py SRC -s --sbs`, `color_probe.py WRAPPER --name LaunchSkirmishGame --uses --postspill`:

- The original holds the constant 1 in ebx from the start of the function to the keep placement loop (about
  original instruction 640): `add esi, ebx` eight times, `cmp eax, ebx`, eight `mov [..], ebx` in the restore
  block, `add [esp+N], ebx` for the two counters of the first player loop. Ours has the 1 in ebx only until
  `trailType` is read; then `trailType` (key 298) takes ebx in the first colouring round and the 1 (key 222) gets
  pieces (`mov eax, 0x1`, `mov esi, 0x1`, immediates).
- In the original `trailType` is on the stack (`mov eax, [esp+0x14]` after the calls, `cmp eax, 0x2`).
- A memory home for `trailType` (address taken in dead code) is not the answer: 1136 instructions against 1121,
  kind 0.9728 -> 0.9411 (the saves and restores around it change).
- In the first player loop the original has three induction pointers like ours, but keeps the one into
  `currentAIArray` on the stack (`[esp+0x18]`) and the 1 in ebx; ours has all three in registers and writes 1 as
  an immediate. This follows from the same ranking.
- The save / restore blocks of the skirmish settings differ in the order of loads and stores only.

Next: find what gives the 1 seventy-six more key units or `trailType` fewer (each reference of `trailType` in the
big save block counts twice the number of candidates referenced there). Candidates: fewer named locals in that
block (the original may copy a struct instead of saving fields one by one), or `trailType` re-read from
`DAT_GameCore` after the calls instead of kept.

## Second pass (2026-12-22: 63.0 -> 80.9; kind 0.9728 -> 0.9777, delta 13 -> 10; the address step is gone)

What the full `color_probe.py` trace showed, and what was done about it:

1. **The first colouring round ends as soon as esi, edi and ebx have each been handed out once.** In the old
   form that was after five candidates: two loop temporaries of the keep loop, y, height and the trail type
   (key 298, only ebx legal). Whoever takes ebx there shapes the rest of the function.
2. **The trail type's key came from two big blocks**, its definition (many locals read there) and the restore
   block (`currentTrailType = trailType` between a dozen other stores; a reference is worth twice the number of
   candidates in its block). The restore statement and its neighbour are now written in both arms of an
   arbitrary test. The arms are small blocks, the key falls from 298 to -2, the trail type lives on the stack
   and the constant 1 keeps ebx for the first 580 instructions, as in the original. The first half of the
   function then matches except for load / store order in the save and restore blocks.
3. **ebx carries a charge of about 18000** in `ChoosePhysReg` (`CPRDONE ... w=`): the constants 0, 1 and -1 can
   only live in ebx (byte uses, live across calls), and each adds its benefit x 100. So a candidate that may
   choose takes esi or edi, and only one that has nothing else left takes ebx. In the original's keep loop the
   player counter has esi, y edi and the player pointer ebx: the counter and y were served first.
   - One `playerID` for all loops (the original uses esi for every one): in the keep loop its key goes from
     about 190 to 686 and it takes esi first.
   - y (340) against the pointer (346): one of the pointer's two references in the human arm's big block
     (the bar level store) moved into identical arms; y is then served first and takes edi.
4. Constants do not gain from identical arms when their stores sit in a big block: the eight `= 1` stores of
   the restore block give the 1 most of its key (block of about 27 candidates); in arms the key fell from 222
   to -202.

## Still open

1. The keep loop's player pointer is anchored at the skirmish points field in ours (`[ebx]`, `[ebx+0x60]` for
   the AIV id) and at the AIV id in the original (`[ebx-0x60]`, `[ebx]`). Before the arms it was the original's.
   processFoodConsumption solved the same thing with an explicit walking pointer and a macro.
2. Human keep arm: the original has `xor ecx, ecx` / `mov ecx, 1` and stores through ecx; ours stores 0 through
   edx and writes 1 as immediates.
3. The loops after the keep loop (original instruction 690 onwards) and the AIV arm's operand order.

## Third pass (2026-12-22: 80.9 -> 84.1; kind 0.9853, delta 5)

- The eleven constant stores (`gameMode_2 = 3` ... `skirmishTroopsCostGold = 1`) in front of the loop that
  restores the saved arrays: the scheduler then emits them after the sixth iteration's stores, as in the
  original (written after the loop they came last).
- `switch (skirmishTechLevel) { case 2: ... }` gives `sub eax, 2; jne` where `== 2` gives `cmp`.
- The loop that destroys players without a position, counted from 0 with `i + 1` as the player: the original
  walks a pointer through keepPositions there (`lea edi, [esp+0xd8]`, `add edi, 8`) and compares with an
  immediate -1; with the player number as the loop variable ours indexed `[esp+esi*8]` and kept -1 in edx.
  Three more `lea` of the original are still missing (structural line: `lea 21/18`); look for other loops that
  the original counts from 0.

## Start gold and the AI number (2026-12-23; scratch folder `lsg`)

Committed (structural, raw 90.5 -> 90.2): the start gold is a local read in front of the goods copy and
stored behind it in three vanishing arms; without the arms the single-use local is folded back behind the
copy. Instruction count now equal (1121), delta 5 -> 4.

Left at that place: the original copies the intensity (`mov ecx, eax; imul ecx, ecx, 0x64;
lea esi, [ecx + StartGoods - 100]`) and loads the constant 1 into eax in front of `rep movsd`; ours
multiplies in esi and adds. A struct assignment, an element loop, a named row pointer and four pointer
spellings of the source all give the same code.

AI number (line 316): the original stores the two 1s from eax, then loads `currentAIArray[playerID]` into
eax and adds an immediate 1. Ours loads the AI number into ecx right behind the call and adds eax (the 1).
The load is a temporary one rotation step later than in the original (ecx instead of eax), which lets the
scheduler lift it in front of the stores.

## AI number block (2026-12-24, scratch `lsg`)

Ours adds the constant register (`mov ecx, [currentAIArray + esi*4]` first, `add ecx, eax` with eax = 1 from the
`= 1` stores, which are sunk behind the add); the original stores both `= 1` first, then reloads eax with the AI
number and adds an immediate (`add eax, 0x1`). No source change moves this: the aiType statement before the
three stores, the stores' order, a named local for the AI number, `1u`, `TRUE` for the `= 1` stores and
`aiType = n; aiType = aiType + 1` all compile to the same code (33 rows). Three vanishing arms around the aiType
statement (tests on playerID, position or currentPlayerSlotID) are not merged back and still use the register
(49-52 rows).

Sweep (2026-12-24, scratch folder `lsg3`): three identical arms with tests on playerID or position around each
one-line statement of lines 241-345 (52 variants): none beats the current form (0.9483 unit-compiled; the
AI-number block stays as it is).

Dead address-taking scan (2026-12-24, `memscan.py`: `if (false) keepInMemory(&x);` behind each plain local
declaration, one at a time; scratch folder `ms`): no local improves the unit compile (equal scores are identical code).

Arm sweep over the whole function (2026-12-24, scratch folder `lsg4`): tests on `(int)whichCastle` around each
one-line statement (194 variants): none above the current form; most give 0.9438 (the test leaves code behind).

Tests of the gold arms against the constant 1 (to start the 1's register piece in front of the copy; scratch folder
`lsg5`, seven pairs): the `mov eax, 1` stays behind the gold store. `startGold + 1 == 0` / `startGold - 1 == K`
leave a dead `lea ecx, [eax +- 1]` (1122 instructions, delta 3, raw 0.9559 / 0.9523); the others raise delta to 7-11.

`_ReadWriteBarrier()` in front of the aiType statement (scratch folder `lsg6`): the two `= 1` stores then come first,
but the add still uses the 1 in eax (`mov ecx, [AI]; add ecx, eax`, original `mov eax, [AI]; add eax, 1`) and the
`= 0` store moves up; 60 orders of the three stores, the barrier and the aiType statement: none above the current
form (0.9527 unit-compiled, kind lower).

Read-write barrier sweep (2026-12-24, `_ReadWriteBarrier()` in front of / behind every statement, scratch folder `rwb`): best raw behind `startGold` (0.9559, 1122 instructions) at delta 5 (now 4); not taken.

Byte-sized vanishing tests (2026-12-24, `(char)(v) == n` in place of one existing test, scratch folder `byte`): the startGold tests byte-sized: identical code.

### AI number and the goods rows (2026-12-24, 96.7 -> 98.1, subagent, scratch folder `ag_lsg`)

The aiType statement in three identical arms on `currentAIArray[playerID] == K` tests: the AI number takes eax behind
the two `= 1` stores and adds an immediate 1, the scratch rotation behind it lines up; that moves the loop's player
pointer to aiType, which `int aivID` set in three arms on `x == K` puts back. Unit 0.9527 -> 0.9634, kind 0.9946 ->
0.9964, delta 4; full build 96.7 -> 98.1. Left (delta 4): StartGoods / StartingTroops rows. As members of
DAT_RenderingDefinedData MSVC folds the row's -100 / -80 into `symbol+offset` (`add r, G`); it folds only while the
offset stays >= 0, so with objects of their own (0x006151F8, 0x00615358, as in the original) it keeps the 3-term `lea`.
With the two as separate globals the unit compile is exact in structure (delta 0, kind 1.0, 0.9777), the gold read
needs no arms. Ruled out: local / static base pointers, an offset cast, all 120 orders of the AI arm statements.

### Globals split (2026-12-24, 98.1 -> 99.8)

DAT_StartGoods / DAT_StartingTroops split out of RenderingDefinedData (own commit); the gold arms are gone.
Unit compile 0.9777, kind 1.0, delta 0. Left: what the reccmp listing still shows (register / relocation details).
