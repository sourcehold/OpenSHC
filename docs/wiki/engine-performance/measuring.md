# Measuring

Programmers are bad at guessing what is slow. Measure first, change **one** thing, measure again.

## What to measure

| Value | Why |
| --- | --- |
| Time per tick and time per frame, separately | They need different fixes |
| Average | General speed |
| The slowest 1% | Stutter; an average hides it |
| Time per step (`updateUnits`, `updateBuildings`, `renderMap`, ...) | Shows where to look |

Use milliseconds rather than FPS. Going from 100 to 200 FPS saves 5 ms. Going from 20 to 25 FPS saves
10 ms, which is the larger improvement, although the numbers look smaller.

## Tools

- **A profiler** such as Very Sleepy, Intel VTune or the one in Visual Studio shows which functions use
  the most time. It works with our function names if you build with debug information.
- **Your own timers.** The game's `Stopwatch` counts whole milliseconds. That is too coarse for parts of
  a tick; use `QueryPerformanceCounter`. `averageTimePerGameTick` is rounded to whole milliseconds too.
- **Counters that already exist.** `doPathfinding` counts cheap walks in `DAT_Easy` and full searches in
  `DAT_Hard`. Display them to see whether pathfinding is your problem.
- **Your own counters.** Count tiles visited per search, line of sight tests, sprites and pixels drawn.
  Unlike times, they are equal on every PC and in every run.

## Test scenes

Always use the same saved games. A useful set:

1. An empty map: the basic cost.
2. A large, peaceful castle: buildings, workers, drawing.
3. Seven AI players late in a match: AI and spikes.
4. Two armies of hundreds of archers: enemy search, line of sight, arrows.
5. 500 units ordered through a narrow gate: pathfinding.
6. The largest resolution, zoomed out: drawing.

Test at speed 40 and at 90. A PC that is fine at 40 may fail at 90, where a tick may take only 11 ms.

## Did I break the game?

The engine is meant to be deterministic, which gives us a wonderful test:

1. Load a saved game with a fixed random start value.
2. Play back the same recorded commands on the same ticks.
3. After each tick (or every 200), calculate the hash that multiplayer uses.
4. Compare the list of hashes with a run of the unchanged version.

If all are equal, your change labelled "Same" really is the same. If not, the first difference tells you
the tick, and the hash per part tells you whether to look at units, buildings, trees or tiles. Run a
multithreaded version many times and with different numbers of threads: races do not show up every time.

Two warnings. The hash leaves out some fields on purpose. And a few places use the real clock inside
the simulation, for example the swaying of trees, so you may have to replace the clock with a fixed one
in tests.

## Which version to compare with

Source on the branch `split/3-exact-exe` builds an exe that is byte-for-byte the original. Use it as the
reference for both **speed** and **behaviour**: "faster than the original" should mean faster than that.

Keep improvements separate from the exact reimplementation, for example behind a build option. The project
needs both: one version that proves we understood the original, and one that is free to be better.

## Checklist for an optimisation

- [ ] I measured, and this part really takes a relevant share of the time.
- [ ] I know the slow test scene and its numbers before the change.
- [ ] The change is behind an option.
- [ ] The hashes are the same, or I explained why the game changes.
- [ ] The numbers are better, also for the slowest 1%.
- [ ] The code is still readable. If the gain is tiny, leave the simple version.
