# spawnProjectileEntity (0x00404AE0)

- Score: **98.4%**
- Source: `src/OpenSHC/Map/Entities/EntityState/spawnProjectileEntity.cpp`

## Status line

Asm differs: entityID and the constant 1 swap edi/ebp, and the targetX/targetY stores are scheduled later than in the original; no single statement move in the store block improves it

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/Map/Entities/EntityState/spawnProjectileEntity.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/Map/Entities/EntityState/spawnProjectileEntity.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/Map/Entities/EntityState/spawnProjectileEntity.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings

(none written yet)
