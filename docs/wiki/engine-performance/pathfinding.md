# Faster pathfinding: what we tried

[Pathfinding](simulation-speedups.md) causes most of the stutter, so we rebuilt parts of it as an experiment
and ran the original exe with them. The [method](results.md) is the same as for the other measurements.

There are two versions:

- **Same result**: every unit takes exactly the path it takes today.
- **New search**: much less work, but a unit may take a *different* path. In our comparison it was never longer.

## Results

Times in milliseconds. Each row adds up all its runs.

| Test | Version | Average tick | Slowest 1% begins at | Worst tick | Ticks above 30 ms | All pathfinding |
| --- | --- | --- | --- | --- | --- | --- |
| 4 large battles, 5,996 ticks | Original | 3.0 | 47 | 234 | 100 | 11,800 |
| | Same result | 2.1 | 29 | 105 | 56 | 6,500 |
| | New search | 1.7 | 13 | 35 | 3 | 4,000 |
| 23 scenarios, 161,000 ticks | Original | 0.44 | 2.1 | 46 | 27 | 10,700 |
| | Same result | 0.40 | 1.6 | 40 | 3 | 6,500 |
| | New search | 0.38 | 1.7 | 20 | 0 | 4,400 |
| 1 normal 8-AI match, 40,000 ticks | Original | 0.75 | 3.3 | 21 | 0 | 3,800 |
| | Same result | 0.70 | 2.5 | 17 | 0 | 3,100 |
| | New search | 0.67 | 2.4 | 14 | 0 | 2,400 |

The worst ticks improve most, and those are the ones you feel. Differences of about 10% between two rows can be noise.
In the scenarios, one map (door 12) accounts for more than half of the saved pathfinding time.

- The battles are the artificial test with 960 extra soldiers, with four different random seeds.
- The scenarios are the hard maps of the UCP plugin
  [A Crusader's Christmas](https://github.com/Krarilotus/ChristmasCalendar). They are made for Crusader *Extreme*, which
  has larger arrays. We loaded only the part that fits; no unit was lost. Nobody played the human side, and the
  plugin's own rules and AI lords were not active, so these are not real playthroughs.

## The version with the same result

1. **Look from the goal first.** If the goal is occupied or closed in by other units, the first search cannot
   succeed, so skip it. This is idea 55.
2. **Remember areas without an exit.** When a search has visited everything a unit can reach and the goal was not
   there, keep that area. The next search from inside it to a goal outside fails at once. Forget it when
   the connections between tiles (`PathLinkageLayer`) change. On door 12, pathfinding needed 0.7 seconds instead of 4.
3. **One bit per visited tile.** The search checks eight neighbours with a few bit operations. This alone
   saves only 10 to 25%.

In all 28 pairs of runs, the hash of all units was equal at every checkpoint. We also compared the new search code
with the original directly: 20,819 searches gave the same tiles, order and distances.

## The new search

1. **A\*** prefers tiles that lead towards the goal. It keeps one number per tile, which holds the search number,
   the cost, the direction and a "finished" mark. The original writes to several separate arrays.
2. **Colour the free areas.** Once per tick, and only when needed, mark all tiles connected without passing through a unit
   with the same number. Then "can I get around the crowd?" is one lookup. This removed the last very large
   spikes, where 67 soldiers searched for a way around the crowd in one tick and almost all of them failed.
3. **Share a search.** When several units want the same goal, search once from the goal and let the others follow
   the distances downhill. This is the flow field of idea 12.
4. **Half the limit.** A\* wastes less, so it can give up on a detour after half as many tiles.

We gave the original and the new search the same requests from one battle:

| Search | Requests | Speed-up | Average path cost | Paths that got longer | Found only by the original |
| --- | --- | --- | --- | --- | --- |
| Through other units | 14,346 | 2.4 times | 41.6 → 40.9 | 0 | 0 |
| Around other units | 4,493 | 3.4 times | 99.0 → 95.5 | 0 | 0 |

A diagonal step costs 2 and a straight step 1, as in the game. Some paths even got cheaper, because the original
does not always find the cheapest one.

## A trap we fell into

Searching from the goal sounds better every time. On one map it made pathfinding **over 20 times slower**. Some units
were walled in and kept asking for a way out. A search from the *unit* notices that after a few tiles. A search
from the *goal* floods the whole map first.

The solution: always try a short A\* from the unit first, at most 512 tiles. Only if that gives no answer, use the
larger tools. **Test on many maps**, because our battle test did not show this at all.

## What is still open

- The new search changes the game slightly, so all players in a multiplayer match need it. Two runs with
  the same start gave the same result, but we did not test multiplayer.
- We compared path costs, not how the crowd looks. Someone should watch it in the real game.
- Climbing, assassins and the search that avoids walls still use the original code. They were rarely used in our tests.
- Ticks of 30 ms remain in huge battles. A [path queue](simulation-speedups.md) (idea 19) would spread those.
- This was an experiment on the exe. The code is not part of OpenSHC yet.

**Our advice:** start with the version that keeps the result. It is safe to compare with the original, and it already
nearly halves the pathfinding time in battles. Offer the new search as an option later.
