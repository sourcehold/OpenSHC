# One game tick

A tick moves the whole world one small step forward. The function is
`GameStateStructures::processGameTick` (`Game/GameStateStructures/processGameTick.cpp`,
`0x45CD10`). It is a long list of calls, always in the same order.

At 40 ticks per second, one tick has a budget of **25 ms**, and drawing has to fit in there too. At
speed 90 only 11 ms remain.

## The list, step by step

### A. Start of the tick

1. Stop right here if the game is saving, loading or resynchronising.
2. Draw new random numbers and increase the clock (`mapTimeInTicks`).
3. `processSingleTimeTick`: run the jobs that are due on this particular tick (see below).

### B. Repair the map layers

If a wall was built or the view was rotated, layers need updating: pictures of tiles, walkable
directions, areas and so on. Most of these functions check a "something changed" flag first and
return at once when nothing did. This part runs even while the game is paused.

Two examples have their own article:
[path linkage](../engine/path-linkage-layer.md) and
[separate areas](../engine/update-separate-area-tile-map.md).

### C. Update everything that lives

This part is skipped while paused.

| Order | Function | What it does |
| --- | --- | --- |
| 1 | `resetCountsAndStatistics`, `updateWind` | Clear counters, move the wind |
| 2 | `updateClimbData` | Ladders and siege towers that units can climb |
| 3 | `updateBuildings` | Production, workers, animation, damage |
| 4 | `updatePitchDitches`, `updateTrees` | Burning pitch, growing and swaying trees |
| 5 | `processSingleplayerEvents`, `checkSkirmishGameDefeat` | Mission events, victory and defeat |
| 6 | `updateBuildingsStateAndUpdateAIBuildingDecisions` | AI players build and repair |
| 7 | `updateUnits` | Every unit: look, decide, walk, fight |
| 8 | `updateEntities` | Arrows, stones, fire, smoke, flags |
| 9 | `processFoodConsumption`, `computePopulationStatistics` | Food and people |
| 10 | `updateTribeUnitAssignments`, `updateTribes` | Groups of units ("tribes") |
| 11 | Reinforcements, deer, dust, signposts, army limit | Small jobs |

The order matters. Arrows (8) hit units where they stand after moving (7). Changing the order
changes the game.

## Inside `updateUnits`

This was the most expensive entry in our [measurements](results.md), 62% of a tick with eight AIs
(`Map/Units/UnitsState/updateUnits.cpp`, `0x579300`). It walks over the units four times:

1. **Housekeeping.** Reset counters. Every tick, one sixteenth of the units is checked for being
   stuck. This walk always visits all 2,499 usable slots.
2. **Who attacks whom.** Count attackers, hunters and shooters per unit.
3. **Troop counts and looking for enemies.** Mark occupied tiles, count troops per player. Units
   whose turn it is search for the nearest enemy.
4. **Acting.** For each unit: animation, melee, then the function for its type
   (`UpdateCrusaderArcher`, `UpdateSwordsman`, ...), movement, height and sprite.

Walk 4 goes from slot 1 upwards, and each unit sees what earlier units already did. If unit 10
kills unit 20, unit 20 no longer strikes back in this tick. This detail makes
[multithreading](multithreading.md) hard.

## Spreading work over ticks

Doing everything every tick would be too slow. The engine uses three tricks:

- **A 200-tick cycle.** Many jobs have a fixed tick, for example the enemy list of player 3 is
  rebuilt on ticks 13, 63, 103 and 163. See the
  [load balancing table](../load-balancing-table.md).
- **Taking turns.** A unit searches for enemies only when some bits of the tick counter match a
  random number stored in the unit. Neighbouring units therefore search on different ticks.
- **Slices.** The wildlife grid (only used outside skirmish and multiplayer) is calculated in 40
  pieces on 40 ticks.

## Where the spreading fails: spikes

Some ticks still collect a lot of work. These are good places to look for stutters:

| When | What happens in one tick |
| --- | --- |
| Tick 0 of a cycle (a new week) | Crowding, trader, taxes, ale, fear factor and popularity |
| Tick 0, multiplayer | In addition, a hash of nearly the whole world: several megabytes |
| New week, with AI players | Checks which buildings of each AI can be reached, for all AIs at once |
| New day | Checks for all players whether the keep is enclosed |
| After building walls | A flood fill over the whole map, at most once every 200 ticks |
| A big move order | One path search per selected unit |
| Loading or saving | Everything stops until the file is done |

A player notices one 100 ms spike much more than an average that is 1 ms higher. So **flattening
spikes can matter more than raising the average FPS**.
