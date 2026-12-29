# Speeding up the simulation

These ideas make a [tick](game-tick.md) cheaper on a single thread. Improving a slow method usually
helps more than adding threads, and it is easier to test. Labels are explained on the
[overview page](index.md).

## Finding enemies

`findNearestEnemyAndHeadTowardsIt` (`0x54A7B0`) and `acquireShootTarget` (`0x54B0D0`) go through the
**whole list of enemies** of a player. With 500 archers against 1,000 enemies, one search by everyone
means 500,000 checks. For archers each good candidate also needs a **line of sight** test, which
walks step by step along the flight path to see if a wall is in the way.

**1. A spatial grid** (M, Order). Split the map into squares of, say, 16 × 16 tiles and keep a list of
units per square. A unit then checks only nearby squares. Almost every strategy game does this. If
two enemies are equally far away, the original takes the first in the list, so keep that rule.

**2. Test line of sight last, best target first** (S, Order). Currently a line of sight test runs each
time a candidate is better than the best *so far*. Blocked targets never become "best", so the
expensive test can run for many of them. Calculate all cheap scores first, sort, then test from the
best downwards until one is visible. The result can stay the same.

**3. Throw out distant enemies early** (S, Same). A simple comparison of x and y already shows that
most enemies are out of range, before any multiplication or division.

**4. Compare squared distances** (S, Changes). Comparing `dx*dx + dy*dy` avoids a division or square
root. The game uses its own approximate distance in places, so replacing that can pick another target.

**5. Remember the last target** (M, Changes). If last time's target is still alive, near and visible,
keep it and skip the search.

**6. Remember line of sight results** (M, Order). Ten archers on one tower ask nearly the same
question. A small cache "from tile, to tile, at these heights" can answer it, cleared when walls or
buildings change. Use exact positions as the key, or results differ slightly.

**7. Check line of sight per tile, not per micro-step** (M, Changes). A tile is 8 micro-steps wide.
Checking each tile once along the way is less work.

**8. One enemy list per team** (S, Order). Allied players build nearly identical lists. One shared list
saves the duplicates. The lists are rebuilt four times per 200 ticks.

**9. Update enemy lists instead of rebuilding them** (M, Order). Add a unit when it appears, remove it
when it dies. The order in the list must stay the same.

**10. Search in groups** (M, Changes). Soldiers in one group stand close together. One search per group
could provide a short candidate list for all of them.

## Pathfinding

`doPathfinding` (`0x4A9B20`) first tries to walk straight to the goal and dodge small obstacles. This
is cheap. If it fails, it starts a **breadth-first search (BFS)**: look at all tiles 1 step away, then
2 steps, and so on, like a wave on a pond. BFS finds a shortest path, but it spreads in *all*
directions, also away from the goal.

The first search has a limit that depends on the distance. If it finds nothing, a second one may cover
the entire area. If the path crosses walls the unit cannot use, a third and fourth may follow. And
**every unit in a group does all of this alone**.

**11. A\* instead of BFS** (M, Changes). A\* prefers tiles that lead towards the goal, so it usually
visits far fewer tiles. Paths are never longer, but it may choose another one. We [tried it](pathfinding.md).

**12. One search per group** (M, Changes). If 100 units walk to one place, search **once, starting at
the goal**, and let every unit follow the stored distances downhill. This is called a **flow field**.
It attacks large spikes, but do not use it alone: units that are walled in make it very slow. See
[what we tried](pathfinding.md).

**13. Search from both ends** (M, Changes). Two small waves that meet in the middle cover less area
than one large wave.

**14. Jump Point Search** (L, Changes). A faster A\* for grids that skips over open ground. The game's
walls and one-way tile connections make it tricky here.

**15. Plan in two levels** (L, Changes). First plan over large map blocks ("through the gate, then
along the river"), then find detailed steps only for the next blocks.

**16. Reuse the first search** (M, Order). The later searches begin from zero. In some cases the limited
search could continue instead of starting again, if its rules for tiles are the same. The first one
avoids occupied tiles, so this needs care.

**17. Remember paths** (M, Changes). Workers walk between the same two buildings all day. Keep the
path and reuse it until the map on that route changes.

**18. Remember failures** (S, Order). If a goal cannot be reached, do not search again next tick unless
the map changed. [Tried](pathfinding.md): same result, and on one map pathfinding became five times faster.

**19. A path queue** (M, Changes). Allow a fixed amount of searching per tick; the rest waits a few
ticks. This removes the spike after a big order. The limit must count *tiles*, never milliseconds:
otherwise a slow PC gives other results than a fast one, and multiplayer breaks.

**20. Smaller search memory** (M, Same). The search keeps x, y and tile number of each entry, and its
marks lie in several layers. Packing what is used together makes better use of the CPU cache.

**21. Keep the area graph** (M, Same). Which areas are connected through gates and ladders is worked
out again on demand, and a small cache is thrown away every tick. Rebuild it only when a gate, ladder
or wall changes.

**22. Repair areas locally** (L, Order). After building a wall, the whole map is flooded again to find
its [areas](../engine/update-separate-area-tile-map.md). Often only one area changed.

**23. Avoid useless preparation** (S, Changes). Each path search first copies the whole 1,168-byte unit
into the unused slot 0 and clears its 400-byte path. The copy looks like a leftover. Check that nobody
reads it before removing it; slot 0 is also part of the multiplayer hash.

**55. Look from the goal first** (S, Same). In a crowd the first search often cannot succeed, because the
goal is occupied or surrounded by other units. It still spreads until its limit. Check the goal tile, then
walk backwards from it over a few free tiles. If that small area is closed, skip the first search. We
[tried it](results.md): ticks in large battles took 24 to 30% less time, and all unit data was
identical at every checkpoint.

**56. Colour the free areas** (S, Changes). Once per tick, mark which free tiles are connected without passing through a
unit. Then a hopeless detour is found with one lookup. This removed the [largest spikes](pathfinding.md) in our battles.

One thing is already good: searches mark visited tiles with a **search number**. A new search just
increases the number, so 80,400 marks do not need to be cleared. Copy this trick elsewhere!

## Units, groups and entities

**24. Lists of living things** (M, Order). Loops visit every slot up to the highest used one, empty or
not: 2,500 units, 2,000 buildings, 3,000 entities, 1,250 groups. A sorted list of used slots skips the
holes. Keep it sorted by slot number to preserve the update order.

**25. Remember free slots** (S, Order). Creating a unit or an arrow searches for a free slot from the
start of the array. Remember the lowest free slot instead; it must be the *same* slot the original
would find.

**26. Merge the walks over all units** (M, Order). Several loops visit all units for one small job each.
Two entity loops, `recountActiveFires` and `flagUnitsWithActiveEntity`, also run back to back inside
`updateUnits`. Fewer walks means loading the same memory fewer times.

**27. Count on change** (M, Order). Troops per player are counted from zero every tick. Changing the
counter when a unit appears, dies or gets a new job is cheaper, but a forgotten place gives wrong
numbers forever. Keep the old count as a check in debug builds.

**28. Clear only used tiles** (S, Same). The occupancy layer (80,400 bytes) is cleared every tick.
Clearing just the tiles marked last time is enough, or use the search number trick.

**29. Let things sleep** (M, Order). A guard with no enemy near does not need full treatment each tick.
Wake it up when something happens. Many workers, animals and flags could sleep too.

**30. Leave flags and fires alone** (S, Order). Flags, braziers and similar things never move, but are
removed from their tile's list and added again each tick. The order within a tile's list can matter.

**31. Faster groups** (M, Order). Each group stores its members as one bit per possible unit, and
finding them means testing bits one by one across 200 numbers. Modern CPUs have an instruction that
finds the next set bit directly, and empty numbers can be skipped at once. A plain list of member IDs
is another option.

**32. Skip unused groups** (S, Same). Both group functions walk over all 1,250 group slots per tick.

**33. Lighter animations** (M, Order). Sprite numbers are calculated for all units each tick, even off
the screen. Those not used by game rules could be calculated only when drawn. Careful: some attacks
happen on a specific animation frame, and some animation values are part of the multiplayer hash.

**34. Cheaper trees** (S, Order). Up to 2,000 trees sway in the wind each tick. That is mostly
decoration and could be done by the renderer for visible trees only. Growth and fire must remain.

**35. Cheaper projectiles** (M, Changes). Arrows could check for hits against the spatial grid (idea 1).
Whether this helps depends on how many targets a projectile looks at today, so measure first.

## Buildings, economy and map

**36. Buildings only when needed** (M, Order). A finished wall or house has little to do. Keep a list of
buildings that work, burn or animate.

**37. Remember nearest buildings** (M, Order). Workers look for a stockpile, an armoury or a free
tree. Save the answer per building until something is built or destroyed.

**38. Update only the changed part of a layer** (M, Same). Some layer updates limit themselves to
changed rows or sectors; others, like `updateMacroLayer`, go through the full map several times.
Use small rectangles for all of them.

**39. Combine changes** (S, Order). Placing a long wall changes many tiles. Collect all changes of a
tick and repair the layers once.

**40. Merge full-map loops** (M, Same). Several updates each walk through all 80,400 tiles. One walk
that does all the jobs loads the memory only once.

**41. Keep a tile's things together** (S, Same). The renderer and unit code follow linked lists of
units and entities on a tile. Shorter chains and prefetching reduce waiting for memory.

**42. Faster wildlife grid** (S, Same). For each tile it searches a small list of areas. Using the area
number directly as an array index avoids that. The gain is tiny, and skirmish does not use the grid.

**43. Fewer checks for due commands** (S, Same). The multiplayer command list is scanned and bubble
sorted. It is short (100 at most), so this is only worth cleaning up, not a real gain.

## AI players

**44. Spread the weekly checks** (S, Changes). At the start of a week, the reachability of all buildings
is checked for *all* AI players in one tick. One AI per tick removes the spike. In our
[measured match](results.md) this spike was small, so it is not urgent.

**45. Spread days, weeks and months** (S, Changes). Each AI starts its day on its own tick, which is
good. But its daily, weekly and monthly jobs then fall on the same tick. Give them different offsets.

**46. Update heat maps in slices** (M, Changes). The AI rates every tile for building places. This can be
done in pieces, as the wildlife grid does.

**47. Smarter search for building places** (M, Changes). Check cheap conditions first, start near the
keep, stop when a good place is found.

**48. Share what AIs calculate** (M, Order). Several AIs scan the same units and walls to plan attacks.
Facts that are the same for all can be calculated once.

**49. Cheaper attack planning** (M, Order). `recomputeAttackInfo` searches around many spots for walls,
gates and towers. Prefix sums or stored counts per map block answer "how many walls are in this
square?" without visiting every tile.

## Multiplayer

**50. Spread the hash** (M, Changes). Every 200 ticks one tick calculates a fingerprint of nearly all
game data. Copy the data at once, then hash a piece per tick. The result arrives a little later, so
the network protocol must allow for that.

**51. Skip empty slots in the hash** (S, Changes). Today all 2,500 units are hashed, even unused ones.
All players must use the same rule.

**52. A faster hash function** (S, Changes). The current one handles one number at a time, each step
waiting for the previous. Modern hash functions process several numbers in parallel.

**53. Hash changes only** (L, Changes). Keep a hash per sector and recalculate it only when something
in it changed.

**54. Faster and smaller save data** (M, Same). When players lose sync or the host saves, the game stops
while it packs the data. A modern compressor or packing in the background shortens the wait.

## Suggested order

Our [measurements](results.md) suggest starting with the spikes: **55** and **18** (small, tested, same
result), then **11**, **56** and **12** together ([tested](pathfinding.md), but paths change). **19** can spread what remains. **45** keeps the AI jobs
from piling up. After that comes the enemy search, **3** and **2** before the larger **1**, and then the many
small ideas with the label "Same".
