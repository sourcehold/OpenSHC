# createCompoundAddressBasedOnSelectedProvider (0x0047D6A0)

- Score: **99.1%**
- Source: `src/OpenSHC/Synchrony/GameSynchronyState/createCompoundAddressBasedOnSelectedProvider.cpp`

## Status line

the original folds the modem name's test into the strlen's flags; the port and a parameter's /GS copy swap slots; vanishing tests found by the sweep, cmake/unit-padding.txt gives setDPlaySessionNameValue.cpp 56 symbols to keep the functions behind it (99.1)

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Synchrony/GameSynchronyState/createCompoundAddressBasedOnSelectedProvider.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Synchrony/GameSynchronyState/createCompoundAddressBasedOnSelectedProvider.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Synchrony/GameSynchronyState/createCompoundAddressBasedOnSelectedProvider.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
