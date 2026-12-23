# findAppropriateGridLocationForBuilding (0x004EEE10)

- Score: **99.3%**
- Source: `src/OpenSHC/AI/AIVState/findAppropriateGridLocationForBuilding.cpp`

## Status line

loop-head reload order

## Reproduce

```sh
export OPENSHC_SOURCES_LIST=cmake/openshc-sources.txt
B=tools/reimplementation-helper/batch
python $B/quick_diff.py src/OpenSHC/AI/AIVState/findAppropriateGridLocationForBuilding.cpp --structural            # diff, kind, delta
python $B/quick_diff.py src/OpenSHC/AI/AIVState/findAppropriateGridLocationForBuilding.cpp --sbs                   # side by side with source lines
python $B/quick_diff.py src/OpenSHC/AI/AIVState/findAppropriateGridLocationForBuilding.cpp --targets -q            # branches that land elsewhere
```

A function in a function-visibility unit must be judged inside its unit (unit_variants.py); only a
full build with reccmp counts.

Everything below the next line is hand-written and kept when this file is regenerated.

<!-- notes -->

## Findings (2026-12-23, source unchanged; scratch folder `me_grid`)

One pair of reloads at the head of the direction loop is in the other order: the original reloads the heat map
row first and y second. Declaring y in front of x, the free count behind them, or the candidate coordinates in
the other order does not flip it (two of them move more code).

## Second look (2026-12-23, source unchanged)

`enter_probe.py` / `sched_probe.py --all`: the two instructions are the loop-head reloads of two spilled
candidates and are inserted in ascending candidate number: y's piece has number 0xf, the heat map cell
address's piece (an unnamed CSE temporary, id 34) 0x15. The original has the cell first, so there the cell's
piece had the lower number.

Rounds (`color_probe.py`): x is coloured in round 1; cell (key 100) and y (key 88) are deferred in round 2 in
that order; the cell's piece is coloured in round 3, y's in round 4.

- Tests on y that fall away (three arms around the result Y store): y's key 88 -> 96, no change of order.
  Four or five arms (key 100 / 104), or three arms around `freeCount = 1`: y is served in front of the cell in
  round 2, takes ebp for its whole range and is not split at all (13 rows).
- The cell as a named pointer (declared behind y, or in front of the direction loop; all three uses or only
  the one in the loop): same numbers or six rows elsewhere.

The numbers of the pieces come from the list of free candidate numbers; nothing tried changes which of the two
gets the lower one.

Added 2026-12-23 (automatic sweep): three identical arms behind two tests on `freeCount` around the search
distance store give the original's reload order, but leave one reload of the free count behind (141
instructions). Relational tests the other way, `==` tests, a `&&` test, the statement repeated behind the arms,
two arms, and the same tests around the neighbouring statements: the extra load stays or more code moves.
