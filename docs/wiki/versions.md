# Language versions

The eight language versions of the game are built from the same source as the English ones. Each build is byte for byte
its original: the target `OpenSHC.exe.identical` of a preset writes `EXE/OpenSHC.identical.exe`, which has the same
SHA-256 as the exe in `OpenSHC/_original/` (`cmake/make-identical-exe.py` gives the header the original's date and tool
list, as for the English versions).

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

## What the versions share

The developers had one codebase for the localized editions. The code of 3,800 of the 4,611 functions is that of both
English games in every version, and 4,262 have the code of at least one of them in every version. 277 differ from
English in all eight, because of the wide characters. The Rich headers show the same: seven of the eight exes were made
from the same numbers of objects, and Extreme Chinese has one import library less.

| version | as both English games | as Crusader only | as Extreme only | other code |
| --- | --- | --- | --- | --- |
| Crusader Russian | 3826 | 419 | 37 | 329 |
| Crusader Ukrainian | 3862 | 421 | 39 | 289 |
| Crusader Chinese, Japanese | 3852 | 426 | 37 | 296 |
| Extreme Russian | 3820 | 36 | 427 | 328 |
| Extreme Ukrainian | 3856 | 38 | 429 | 288 |
| Extreme Chinese | 3843 | 37 | 440 | 291 |
| Extreme Japanese | 3849 | 37 | 434 | 291 |

[versions-functions.csv](versions-functions.csv) lists the 811 functions that are not the same in both English games and
all versions: per version the English game with the same code, or `differs`. It compares the exes' code with wildcards
for addresses, so a function also counts as `differs` when only the size of a constant or buffer changed. Russian and
Ukrainian differ in 40 runtime functions, because the Russian exes were linked in 2020 with another runtime.

Chinese and Japanese Crusader use the same layout files; only the language's constants differ.

## How the exes were made identical

- **References.** Two functions can have the same code and call or load other things. A comparison that ignores addresses
  calls them equal. Compare every address as well.
- **Units.** The original's translation units decide more than visibility: the compiler numbers the symbols of a unit,
  and the numbers decide operand and load orders. `unit-padding.txt` adds unused typedefs in front of a member to get the
  original's numbers. A function that no padding fixes has another source form; a function that is off in every version is
  a source difference first of all.
- **Runtime objects.** `link-symbol-order.txt` gives the order in which the linker meets the runtime's objects. It
  decides code, `.data` and `.bss` at the same time.
- **Folded functions.** The linker folds identical functions and keeps the copy its unstable sort puts first. The choice
  depends on where unused functions lie in the link and on how many there are (`icf-padding.txt`). One object of them was
  not enough for these versions, so the file can hold several, each with its own `before SOURCE` line. The linker's sort
  keys change with the places, not with the numbers: dump one link with the objects in place, then try the numbers in a
  replay of the sort.
- **Empty functions.** The 40 empty destructors and nine empty constructors are one fold group each. All of a group lie
  where the version's exe keeps its copy, so nearly any choice of the linker is right.
- **pklib.** `implode.obj` and `explode.obj` each have the copy function. The Russian and Ukrainian exes keep
  `implode.obj`'s, the others `explode.obj`'s.
- **unicows thunks.** They follow the code before them without alignment, so no object in front of `unicows.lib` may have
  an empty `.text` section that is aligned.

Any change of the code or of the list of sources can change the fold choice. `cmake/check-icf-order.py` reports it after
the link, and the version then needs new numbers in its `icf-padding.txt`.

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

## Tools

The search tools are not in the repository. They are in `OpenSHC-worktrees/versions-tools` and assume the
build worktree `match105`. Each script's docstring says how to use it; `VER` is one of
`ru uk cn ja exr exu exc exj en ex`.

- `versions/cycle.sh VER...` builds a version and checks it: `pair.py` (functions by code), `refs.py` (every address),
  `order.py` (sources out of order), `rlay.py` (`.rdata`, `.data`). `same.sh VER...` compares the sections.
- `versions/vt.py VER FUNC` compiles one unit and compares a function, with source variants (`-v`) or paddings (`-p`).
- `versions/unitfit.py` and `versions/coords.py` find a unit's paddings. `coords.py` shows which symbol numbers each
  function depends on, and `-pair` moves two of them at once.
- `versions/solve.sh VER` finds the fold padding: rules from the original (`icfrules.py`), a dump of the linker's sort
  (`imptoy/icf/exdump.py`), the search over two places and two numbers (`imptoy/icf/hunt.py`, `sim7.c`), the new
  `icf-padding.txt` (`setpad.py`), a build and the comparison. It takes 5 to 30 minutes per version.
- `versions/crossmatch.py` compares the original exes with each other.
- The generated padding source overflows the object format at about 32640 functions (C1128).
