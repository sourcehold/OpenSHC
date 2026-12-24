# updateCrowding (0x00458E60)

- Score: **77.4%**
- Source: `src/OpenSHC/Game/GameStateStructures/updateCrowding.cpp`

## Status line

Reimplemented, 77.4 with plain playerDataArray[playerID] indexing (edi and ebx swapped) instead of the PLAYER_FIELD field walk kept in the comment above the function

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-24: stays at 77.4)

Left: ebx and edi are exchanged in 7 rows. The original counts the eight players down in ebx and holds the
zero in edi; ours has the counter in edi and the zero in ebx. Everything else is the original's.

Tried: population and cap read into locals first (28 instructions against 31, 0.576); one if-else chain
without the `continue` (the same 28); the three stores gathered into one local that is stored once (74
instructions); the first test turned round with the zero store in the else (29, 0.500).

Exact only with a test of the cap that is already decided at that point, or with the PLAYER_FIELD field walk
that the comment above the function keeps. Neither is plain, so the plain indexing stays.
