# discoverMapFiles (0x00477EE0)

- Score: **95.6%**
- Source: `src/OpenSHC/IO/ResourceManager/discoverMapFiles.cpp`

## Status line

Reimplemented; only the address of the unnamed exception handler differs; Return value optimization, always needs SHC_3BB0A8C1_0x00477B00 active

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/IO/ResourceManager/discoverMapFiles.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/IO/ResourceManager/discoverMapFiles.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/IO/ResourceManager/discoverMapFiles.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
