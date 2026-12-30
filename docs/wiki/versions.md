# Language versions: status and remaining work

Branch `feature/versions` (based on `feature/extreme`) builds the eight language versions of the game from the same
source as the English ones. The goal: each build is byte-identical to its original in `OpenSHC/_original/`, except
for the PE file header. This page records where that work stands and what is left, so it can be picked up again.

| preset | original | layout folder |
| --- | --- | --- |
| `OriginalChinese` | `Stronghold Crusader - Chinese.exe` | `cmake/versions/crusader-chinese` |
| `OriginalJapanese` | `Stronghold Crusader - Japanese.exe` | (falls back to `crusader-chinese`) |
| `OriginalRussian` | `Stronghold Crusader - Russian.exe` | `cmake/versions/crusader-russian` |
| `OriginalUkrainian` | `Stronghold Crusader - Ukrainian.exe` | `cmake/versions/crusader-ukrainian` |
| `ExtremeOriginalChinese` | `Stronghold_Crusader_Extreme - Chinese.exe` | `cmake/versions/extreme-chinese` |
| `ExtremeOriginalJapanese` | `Stronghold_Crusader_Extreme - Japanese.exe` | `cmake/versions/extreme-japanese` |
| `ExtremeOriginalRussian` | `Stronghold_Crusader_Extreme - Russian.exe` | `cmake/versions/extreme-russian` |
| `ExtremeOriginalUkrainian` | `Stronghold_Crusader_Extreme - Ukrainian.exe` | `cmake/versions/extreme-ukrainian` |

## How the versions are built

- Flags: `UNICODE` and `OPENSHC_LOCALIZED` for every language version, `OPENSHC_CJK` as well for Chinese and
  Japanese, `OPENSHC_LANGUAGE_<LANGUAGE>`, and `OPENSHC_EXTREME` for the Extreme ones. The Russian versions link the
  SP1 runtime (`OPENSHC_RUNTIME`). That runtime comes from the local toolchain branch `versions/sp1-runtime` of
  `msvc1400-sp1`, which is not pushed; the other versions use KB2538218's runtime.
- Layout files (`unit-order.txt`, `unit-groups.txt`, `unit-padding.txt`, `openshc-sources.txt`, `icf-order.txt`,
  `icf-padding.txt`, `link-symbol-order.txt`, ...) are looked up in `cmake/versions/<game>-<language>`, then in
  `cmake/versions/<game>-chinese`, then `cmake/extreme` (Extreme only), then `cmake`. The first one found is used.
- Russian and Ukrainian Crusader are wide-character builds without CJK, and they often number symbols the way Extreme
  does. Source differences for them use `defined(UNICODE) && !defined(OPENSHC_CJK)`, combined with
  `defined(OPENSHC_EXTREME)` as needed.
- New constants go in `src/precomp/CompileMacros.h` (plain `#if` in `Globals.cpp`, which has no precompiled header).
  The English builds must stay identical: guard every shared edit, or rebuild and check English.
- After changing `CompileMacros.h`, delete any empty `CMakeFiles/OpenSHC.exe.dir/cmake_pch.cxx.obj.d` in the build
  folder. Otherwise the precompiled header is not rebuilt and the build fails.
- Build one preset at a time:
  `OPENSHC_PRESET=<preset> python tools/reimplementation-helper/batch/build_parallel.py -j 14`.

## Where it stands (2026-12-30)

Functions that still differ, as the scoring tools pair them:

| version | differing | what they are |
| --- | --- | --- |
| Extreme Russian | 5 | only `ReportResyncFinished` (1 byte) plus pairing artifacts (see below) |
| Extreme Ukrainian | 5 | the same |
| Extreme Japanese | 5 | the same |
| Extreme Chinese | 13 | the 5 above, plus `renderMap` 12, `UpdateCatapultBuilding` 9, `drawMinimap` 8, `MenuView_HistoricMissionIntro_DoEveryFrame` 8, `UpdateFireBallista` 5, `DisplayMapDescriptionAndAllocatePlayersToSlots` 3, `LobbyscreenStartButtonClick` 2, `QueueCommandCallback` 1 (bytes) |
| Crusader Ukrainian | 23 | see the list below |
| Crusader Russian | 25 | the same list, plus `_ucrt_read` and `_ucrt_close` (addresses only) |
| Crusader Chinese | 26 | see the list below |
| Crusader Japanese | ? | never scored |

Not real differences:

- `__tsopen_nolock`, `_write_char`, `_write_multi_char` and `_write_string` are in the map twice (`open.obj` and
  `wopen.obj`, `output.obj` and `woutput.obj`), and the scoring pairs the wrong copies. Check them with a byte compare
  of the whole section instead.
- `_ucrt_read` and `_ucrt_close` differ only in addresses, from the layout shift before them.

Code still differing in the Crusader versions (bytes that differ, Russian):

- Large: `setupBuildingData` 1889, `ProgressBarBox_LoadAndSaveGameButtonLogic` 1227, `LaunchSkirmishGame` 1146,
  `MenuView_LobbyMenu_DoEveryFrame` 558, `WinMain` 482, `renderInGameChat` 416, `placeDefensiveStructureTile` 385.
- Small: `CommandChangeMapSelection` 21, `RenderGreatestLordScreen` 20, `SendReceiveMap_Main` 19,
  `LaunchSinglePlayerMapGame` 18, `SaveLoadMap_Buttons` 16, `UpdateCatapultBuilding` 9, `renderMap` 5,
  `UpdateFireBallista` 5, `drawMinimap` 4, `LobbyscreenStartButtonClick` 2, `QueueCommandCallback` 2,
  `ReportResyncFinished` 1.
- Chinese has most of these too, plus `EditScenario_EventAndInvasionList` 650, `renderOrMeasureMultilineText` 349,
  `Unknown60_Buttons` 6, `SingleplayerMapChoice_MapTable` 6, `CrusadeMap_DoEveryFrame` 6,
  `tracePathPlanToDestinationViaUnoccupiedTiles` 4, `planToBuyWhenLowOnResourceAndSnoozeBuildings` 4,
  `ShareGameSeedAndMultiplayerSettingsAndStartGame` 2.

Many byte counts in the large functions are a tail of address shifts behind a smaller real difference near their
start. Look at the first differing block, not at the total.

## reccmp

`reccmp/exe/reccmp-project.yml` has a target per version (`STRONGHOLDCRUSADER_RUSSIAN`,
`STRONGHOLDCRUSADEREXTREME_UKRAINIAN`, ...). Those versions have no markers in the source (Chinese and Japanese
Crusader have 60). So each target reads a data source instead: `reccmp/functions-<game>-<language>.csv`. It lists the
original's address of each function, string, float, vtable and global, with the decorated name our build gives the
same item. reccmp pairs those rows by symbol, and C functions also by plain name (`malloc`). `library` rows are paired
but not scored. The rows come from the pairing of the scoring tools (see Tools): functions by their code, data by
their bytes at or near the same address.

The language presets link without `/debug`, so there is no pdb. Before running reccmp on a version,
`python tools/versions/relink_pdb.py build-<preset>` links that build's objects again with `/debug /OPT:REF`, into
`build-<preset>/reccmp/`, where `reccmp-build.yml` looks. Then `reccmp-reccmp --target <TARGET>` in `reccmp/exe`.

Scores on 2026-12-30:

| target | scored | at 100% | average | game functions with other instructions |
| --- | --- | --- | --- | --- |
| `STRONGHOLDCRUSADEREXTREME_RUSSIAN` | 3961 | 3703 | 98.91% | 3 |
| `STRONGHOLDCRUSADEREXTREME_UKRAINIAN` | 3968 | 3548 | 98.89% | 2 |
| `STRONGHOLDCRUSADEREXTREME_JAPANESE` | 3973 | 3498 | 98.85% | 6 |
| `STRONGHOLDCRUSADEREXTREME_CHINESE` | 3986 | 3666 | 98.94% | 14 |
| `STRONGHOLDCRUSADER_JAPANESE` | 3953 | 3782 | 99.10% | 5 |
| `STRONGHOLDCRUSADER_CHINESE` | 3972 | 3610 | 99.06% | 22 |
| `STRONGHOLDCRUSADER_RUSSIAN` | 3939 | 3548 | 98.89% | 19 |
| `STRONGHOLDCRUSADER_UKRAINIAN` | 3965 | 1070 | 85.59% | 94 |

Most functions below 100% differ only in references that reccmp cannot name on the original's side. Those are calls
to copies of folded functions that the original keeps apart, calls through our `/alternatename` aliases, and data the
CSV does not place. About 50 per version are runtime code or exception data that the pairing gets wrong. The
Ukrainian Crusader build's `.bss` lies 0x20 bytes lower than the original's (`DAT_TroopValueState` and everything
after it), so its CSV pairs most globals wrongly. That is a real layout difference: fix it, then regenerate the CSV.

## What is left, in order

### 1. Extreme Russian: which copy each fold group keeps

The code matches. What is left is the identical-code folding (`/OPT:ICF`): for each group of identical functions the
linker keeps one copy, and the original keeps a different copy than ours in some of the 25 groups. That moves code
after them (22 functions are misplaced). The pieces done so far, all uncommitted before this page:

- `cmake/versions/extreme-russian/icf-order.txt` (new): for each group, the functions right before and after the copy
  the original keeps. The original addresses were checked by byte search, because the bytescore addresses of tiny
  folded stubs are often wrong.
- AIVState's destructor and GameStateStructures' constructor are out of the PCH-free unit (`unit-order.txt`).
  `openshc-sources.txt` puts them, `noop1` and `returnFalseStub` where the original keeps their copies.
- `unit-groups.txt` takes `TileMapState::noop1` out of the unit of `setupLogicalMapBorders`. Its copy of the
  `basic_streambuf::imbue` group lies right before `markAllTilesAndSectionsChanged` (0x004F7840). This rebuilds with no
  new differing function.

Which copy the linker keeps depends on the padding object (`icf-padding.txt`: a number of unreferenced functions, and
where their object goes in the link). Extreme Russian inherits Extreme's `25235 before
.../MenuModalRenderFunction_CreditsScroll.cpp`, which does not fit it. Searching counts with real relinks
(`cmake/check-icf-order.py --search`) is too slow: about 3600 counts in 30 minutes, the best leaving 4 rules broken.
The simulator (tools below) replays link.exe's sort instead:

- With the padding object where it is now, no count from 0 to 32000 keeps every wanted copy; the best leaves 3 groups
  wrong (count 193).
- At all 1152 positions with counts 0-6000, the best leaves 1 group wrong: position 91 with count 1778, positions 93
  and 94 with 1811. Each leaves a different group wrong, so no group is impossible.
- At all positions with counts 6000-32000 (stopped halfway), the best left 6 groups wrong.

Next steps:

1. Finish the position × count sweep, or widen it: more counts, or two padding objects. The near misses are at
   positions 89-95 and 414-416.
2. The sort keys change when the padding object moves. So for a hit, dump the link with the object at that position
   (`expos.py P` with `BASE=exr1`, or `exverify.py ... P COUNT --extreme` with `DUMP=`), re-sweep counts around the
   hit with those keys, and confirm with a real relink: `exverify.py` prints the icf-order lines that fail.
3. Write the count and the `before <source>` line to `cmake/versions/extreme-russian/icf-padding.txt`, rebuild, and
   compare the whole exe with the original (sections, then the full file except the PE header).
4. `ReportResyncFinished` (1 byte): check it again once the layout is exact. It is probably the address of a folded
   callee.
5. Check `.rdata`: the unicows stubs push string addresses 0x30 lower than the original's (0x005ADE20 vs 0x005ADE50).
   So some `.rdata` strings sit at different addresses, and that has to be fixed as well. `.data` is at +0 throughout
   since the thunk pointer alignment (`UnicowsPointerAlignment.asm`), but its contents still differ (2868 bytes, mostly
   code addresses).

### 2. Extreme Ukrainian and Japanese: the same

`icfgen.py` output is ready (`icf_exu.txt`: 13 groups in the wrong place, `icf_exj.txt`: 10). Verify each group's
original address by byte search, write `icf-order.txt`, then do the sweep as for Russian. Move whole files the way
Russian needed it (the empty-function unit, `noop1`), and check that the unit's code does not change.

### 3. Extreme Chinese

Eight code differences (table above), then its folding the same way.

### 4. Crusader Russian, Ukrainian and Chinese

The shared code differences listed above, then each version's folding. Findings so far:

- `SaveLoadMap_Buttons`: registers swapped in the extension copy blocks. Extreme Chinese has the same problem.
- `renderInGameChat`: the original keeps `width` in `yPos`'s stack slot and has a 0xc frame. A dead address-take of
  `width` gives the right frame but makes it memory-only.
- `setupBuildingData`: x is now stored before y for ru/uk. The original still keeps the computed field addresses (+0xec,
  +0x1c) in locals.
- `placeDefensiveStructureTile`: nested merlon tests for ru/uk give 630 bytes against the original's 632. The original
  does `and ecx,1; test ecx,ecx` in x's register. `x &= 1` comes closer, but stores x back and changes behaviour, so it
  was not taken.
- `UpdateFireBallista`: unit padding 0-40 changes nothing (98.36 at every count). The constants 0x6d and 5 swap
  registers.
- `drawMinimap`: 4 bytes off in ru/uk with Extreme's vanishing tests.
- Ukrainian: an extra 4-byte `.data` item before `__matherr`. Check it again now that the thunk pointers are aligned.

### 5. Crusader Japanese

Build `OriginalJapanese` and score it (no `score_ja.sh` yet; copy `score_cn.sh`). Its layout falls back to the Chinese
one.

### 6. Finish

For each preset, compare the built exe with its original byte for byte, except the PE header, and document how
(like `OpenSHC.exe.identical` for the English presets). Then ask before opening a PR of `feature/versions`.

## Tools

The analysis scripts are not in the repository. They are in `OpenSHC-worktrees/versions-tools`
(copied from the session scratchpad, with paths rewritten). They assume the build worktree
`OpenSHC-worktrees/match105`.

- `versions/all_reccmp.sh` (rebuild, pairing, `datarows.py`, `relink_pdb.py`, `reccmp_csv.py` for each version) and
  `reccmp_all.py` (runs every reccmp target and sorts the functions below 100%) write the reccmp CSVs and scores.
- `versions/score_<v>.sh` (`ru uk cn exr exu exc exj`): `align.py`, `bytescore.py` (writes `bytescore.<v>.tsv`:
  differing bytes, our address, original address, size, name), `misplaced.py`, `seccmp.py`.
- `versions/realdiff.sh VER BUILD NAME DELTA [N]`: instruction diff of one function. `trysrc.py`, `trysrc2.py`,
  `v_*.py`: rebuild with a source variant and score it. `sweep2_cn.py --version V FILE 0-40`: unit padding sweep.
- `versions/icfgen.py VER BUILD`: the fold groups of a build and the `after`/`before` rules from bytescore (verify the
  addresses). `icfwhere.py VER BUILD ORIG ADDR...`: where the original keeps a group's code. `icfat.py LAYOUT BUILD
  COUNT...`: relink at given counts and list the failing rules.
- `imptoy/icf/`: the link.exe sort simulator.
  - `exdump.py ROOT BUILD NAME [COUNT]` dumps a link under cdb (`cdbX86.exe`).
  - `exnames.py NAME BUILD` names the members of each fold group. The dump's section index is the COFF section
    number - 1. `LIBS` lists `libcmt.lib`, `libcpmt.lib` (SP1) and `unicows.lib`.
  - `exwant.py NAME icf-order.txt` writes `NAME.k`/`NAME.pos` with the wanted copies; `WANTIDX=` overrides groups.
  - `exgodot.py NAME BUILD ORIG failurestub.obj START` finds which unicows stub of each group the original keeps, by
    aligning the stub bytes with relocation sites masked. Only referenced stubs are linked. Bytescore names of folded
    stubs mean nothing.
  - `sim4.exe NAME.k pad.txt POSITIONS N0 N1 [K J]` sweeps positions × counts; `sim4d.exe` lists the failing
    groups.
  - `expos.py`, `exverify.py` dump or relink with the padding object moved.
  - The Extreme Russian state is in `exr1.*`; `exr1_pos*.out` holds the sweep results.
- The relink tools need the preset's toolchain environment in the shell: `PATH` with `MSVC1400-SP1/Common7/IDE` and
  `VC/bin`, `INCLUDE`, `LIB`. Without it the padding source does not compile, and `check-icf-order.py --search` stops
  after printing a truncated `cl.exe` command line.
- The generated padding source overflows the object format at about 32640 functions (C1128).
