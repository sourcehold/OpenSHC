# countSiegeEngineUnits (0x004CFBC0)

- Score: **53.8%**
- Source: `src/OpenSHC/AI/AICState/countSiegeEngineUnits.cpp`

## Status line

Reimplemented; only ecx/edx swap: the original keeps the unit pointer in edx and the unit type in ecx. Every form compiles to ours standalone (member, static or free function, unit reference, unit type local, switch, one condition), at any declaration count and with /GL+LTCG

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-24: stays at 53.8)

Left: ecx and edx are exchanged in all 36 differing rows. The original walks the units with the pointer in
edx and loads the owner and the unit type into ecx; ours has the pointer in ecx and the values in edx.

Keys (reg_scores.py): the walking pointer is a temporary with key 91 and is served first; `count` holds eax,
so the pointer takes ecx. The owner and type temporaries have key 56 and take edx. For the original's
registers a value would have to be served before the pointer.

Tried, all with the same listing: one condition with `&&` in front of the type chain, with the chain inside
it or in a nested if; a local for the unit type; a reference and a pointer to the unit; member, static and
free function; any declaration count (64 shifts); /GL. A `switch` over the type gives another function
(25 instructions against 78).

A text with one arm per type is exact: five `if` arms, one per engine type, each with its own `count++`,
in place of the one `||` chain (measured in a full build on 2026-12-23). We do not write equal arms for the
bytes alone, so the chain stays; the choice is the maintainer's.
