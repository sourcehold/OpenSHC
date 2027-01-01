# Measured results

We ran the simulation of the original 1.41 exe without a window and timed it. These are the numbers.
Words such as *tick* and *spike* are explained on the [overview page](index.md).

## The short version

- **The average tick is cheap.** A match with eight AIs needs about 0.7 ms per tick. At speed 40 there are 25 ms
  available, so the simulation uses about 3% of one core on our test machine.
- **The spikes are the problem.** The worst ticks of that match took 20 to 36 ms, long enough to make a frame late.
- **Spikes are almost always pathfinding.** In ticks above 10 ms, pathfinding was 84% of the time, usually because
  an AI sent whole groups of units somewhere.
- **Drawing costs more than the average tick**, roughly 2 to 3 ms for one 1080p frame and up to 12 ms zoomed out
  in a large battle. This is an estimate with stand-in graphics.
- **One small check removes much of the waste in crowds.** It cut the time per tick in large battles by 24 to 30%, with
  the same result. In a normal match it changed nothing measurable.

## How we measured

- The exe is the original (SHA-256 starts with `3bb0a8c1`). It ran under Wine on one core of a 2.1 GHz Intel Xeon.
- Two stand-in DLLs replaced the missing sound and video libraries. One of them started our own test code instead
  of `WinMain`. That code called `LaunchSkirmishGame` and then `processGameTick` in a loop.
- Maps and AI castles came from community extensions listed in the UCP3 extension store. All players were AIs.
- The random start value was fixed. A hash of all unit data was equal in every repeated run, with and
  without timers, so runs can be compared directly.

**What these numbers cannot tell you.** There were only stand-in graphics, no sound, no human player and no network.
Your PC has another speed, so look at the proportions rather than the milliseconds. Only two eight-player maps
and one four-player map were tested.

## Normal AI matches

60,000 ticks each, which is 25 minutes at speed 40. Times in milliseconds.

| Match | Units at the end (with animals) | Average | Slowest 1% begins at | Worst tick |
| --- | --- | --- | --- | --- |
| 4 AIs, 2 against 2 | 834 | 0.41 | 1.6 | 21 |
| 8 AIs, map "Animalisa Eremos" | 1,832 | 0.71 | 3.0 | 36 |
| 8 AIs, map "Green Haven retraced" | 1,164 | 0.72 | 3.1 | 52 |

The second row takes the fastest of three runs for each tick, which removes most disturbance by other programs.
The other rows are single runs, so their worst tick may be too high.

Where the time goes in the second match. Indented rows are part of other rows:

| Part | Share of the tick |
| --- | --- |
| `updateUnits`, everything in it | 62% |
| – `findNearestEnemyAndHeadTowardsIt` | 10% |
| – `acquireShootTarget` | 4.5% |
| `updateBuildings` | 7% |
| `updateEntities` (arrows, fire, ...) | 6.5% |
| AI decisions and AI building | 6.5% |
| `updateTribeUnitAssignments` | 5.4% |
| `updateTrees` | 3.4% |
| `updateTribes` | 3.3% |
| Pathfinding, wherever it is called from | 14% |

No single function dominates the average. A large part of `updateUnits` is spread over many small functions.

## Where the spikes come from

The slowest ticks are the ones where an AI has its daily, weekly and monthly jobs together. The jobs
themselves are cheap. The expensive part is the order they give: `giveTribeMoveInstruction` starts a separate
path search for every unit in the group, all in the same tick. One such order took up to 27 ms.

## A large battle

To test the worst case, we added 960 soldiers in groups of 40 to a match and sent them all to the middle of the
map. This is artificial, but it shows what grows. The table covers the following 4,000 ticks.

| Map | Average | Slowest 1% begins at | Worst tick | Ticks above 25 ms |
| --- | --- | --- | --- | --- |
| Animalisa Eremos | 2.2 | 39 | 139 | 56 |
| Green Haven retraced | 2.6 | 46 | 155 | 61 |

Pathfinding was now 56% of all time, enemy search 8%. The first search (`findLinkageBasedPathThroughFreeTiles`,
which walks around other units) **failed in two of three cases**. Those failures alone cost 25 to 30% of all
simulation time. The reason: the goal is occupied, or other soldiers stand all around it. The search then
spreads over the map until it reaches its limit, although it cannot succeed.

## Experiment 1: look from the goal first

Before the first search we added two tests in `doPathfinding`:

1. Is the goal tile occupied? Then the search must fail. Skip it.
2. Otherwise walk **backwards from the goal** over free tiles, at most 1,000. If this small area is
   closed and the unit is not next to it, the search must fail as well. Skip it.

In both cases the game continues with its second search, exactly as before.

| | Average | Slowest 1% begins at | Worst tick |
| --- | --- | --- | --- |
| Animalisa Eremos, original | 2.2 | 39 | 139 |
| Animalisa Eremos, with the tests | 1.7 | 22 | 80 |
| Green Haven, original | 2.6 | 46 | 155 |
| Green Haven, with the tests | 1.8 | 20 | 88 |

Each row takes the fastest of three runs for each tick. The hash of all units was equal at all 71 checkpoints
of each run. That is good evidence that the game plays the same, but it is not proof: the hash covers units only.

In a normal eight-AI match over 40,000 ticks the hashes were equal too, but the time did not improve (0.68 ms before,
0.74 ms after, one run each, which is within the noise). The gain appears only when units crowd together.

## Experiment 2: a cleaner version of the same search

We replaced the handwritten assembly of `findLinkageBasedPathOrWalkRadius` with C++ from a modern compiler. It
visits the same tiles in the same order. In a normal match that function took roughly 10% less time (one run each), and in
a battle we saw no gain for the whole tick. **Visiting fewer tiles matters more than visiting them with better code.**

Later we went much further. See [Faster pathfinding](pathfinding.md).

## Drawing the map

We did not have the game's complete graphics. Firefly's free HD updates and modding tools contain a few files in
the same format, so we used those as stand-ins. `renderMap` ran unchanged, but:

- Ground and buildings used invented pixels. Copying them takes the same work whatever the colours are.
- Every unit became either a small flying missile (the low number) or a siege shield (the high number). Most
  soldiers should lie in between.
- Trees and other objects became a castle decoration. Text and a few masked effects were skipped.

Fastest of 30 frames each, in milliseconds:

| View | Ground only | Castle in an 8-AI match | Large battle |
| --- | --- | --- | --- |
| 1024 × 768 | 0.4 | 1.2 to 1.8 | 0.6 to 1.5 |
| 1024 × 768, zoomed out | 0.7 | 1.7 to 3.5 | 1.7 to 5.5 |
| 1920 × 1080 | 0.9 | 1.8 to 3.3 | 1.4 to 3.7 |
| 1920 × 1080, zoomed out | 2.0 | 3.8 to 8.7 | 4.9 to 12 |

So one frame costs clearly more than one average tick, which takes 0.7 ms. Zooming out is expensive because
many more tiles and units are visible: up to 1,650 units in the battle. One siege shield takes 4 to 6 µs.

Menus, the minimap and sending the picture to the screen are not included. These are estimates for finding
the big costs, not the real FPS of the game.

## The multiplayer hash

`recomputeHashesAndSendResync` took 1.6 ms (fastest of 20 calls). It is one of the slower regular jobs, but
far from the worst spikes.

## What this means for the ideas

| Idea | Verdict |
| --- | --- |
| [Look from the goal first (55), remember failures (18)](pathfinding.md) | First choice. Same result, about 45% less pathfinding time in battles |
| [A\*, coloured areas, shared search (11, 56, 12)](pathfinding.md) | Best against spikes: worst battle tick 35 instead of 234 ms. Paths change a little |
| Path queue (19) | For the spikes that remain |
| [Skip unseen frames, cache the ground, use the GPU](rendering.md) | Best way to lower the *average* load, most of all when zoomed out |
| Enemy search (1 to 3) | Worth it, but 10% of an average tick, not half |
| Spread AI jobs (45) | Helps to separate the spikes, but one order can still take 27 ms |
| Faster loops without visiting fewer tiles | Little effect on pathfinding |
| Multithreading the units | Hard to justify for the average tick, which is already cheap |
