# Multithreading

A modern CPU has several cores, but Crusader does nearly everything on one. A **thread** is a line of
work that can run on its own core. Can we use eight cores and get eight times the speed? Sadly no.

## The limit

If a tick takes 20 ms and 10 ms of that can be split perfectly over four cores, the result is
10 + 2.5 = 12.5 ms. Even with a thousand cores it never drops below 10 ms. This rule is called
**Amdahl's law**: the part that cannot be split decides the limit.

## The dangers

- **Race condition.** Two threads change the same value at the same time and one change is lost. Which
  one is lost depends on luck.
- **Different order, different result.** Two archers shoot the same enemy. Who gets there first?
- **Lockstep.** In multiplayer all PCs must calculate *exactly* the same world. "Nearly the same"
  ends in a lost sync.

So here is the golden rule: **the result must never depend on which thread finishes first.**

## What gets in the way in this engine

1. **Global variables everywhere.** `DAT_CurrentUnitSlotID` says which unit is being updated. There is
   only one of it, so only one unit can be updated at a time.
2. **One shared workspace.** All path searches use the same queue and the same mark layers.
3. **Units see each other's changes.** Unit 20 reacts to what unit 10 did a moment ago in the same tick.
4. **Shared random numbers.** The simulation takes random numbers from one table in order. If units ask
   in another order, everyone gets other numbers.
5. **Side effects.** Unit code directly plays sounds, creates arrows and changes the map.
6. **Drawing changes the world.** `renderMap` writes screen positions into units and finds the unit
   under the mouse.

## The tools

**Snapshot.** Copy the needed data. Others read the copy while the original changes.

**Think, then act.** Split a job in two. First, all threads *read* the world and each unit writes its
wish into its own place ("I want to attack unit 77"). Then one thread carries out all wishes in slot
order. Reading in parallel is safe as long as nobody writes.

**Own workspace.** Each thread gets its own search queue and marks.

**Own random numbers.** Calculate the number from the unit's ID and the tick, so the order does not
matter. This changes the game compared with the original, but it stays the same on all PCs.

**Thread pool.** Creating threads is slow. Start a few once and give them small jobs.

## What could be multithreaded

Labels as on the [overview page](index.md).

### Good first candidates

**1. Drawing on its own thread** (L, Same). After each tick, the simulation makes a snapshot of
everything needed for the picture. The render thread draws it, blended between the last two snapshots
([interpolation](main-loop.md)). A slow tick no longer stops the picture, and drawing no longer steals
time from the ticks. This is **the biggest improvement you can feel**. First separate the drawing
code from the game data, including the mouse trick described in [rendering](rendering.md).

**2. Draw the picture in strips** (M, Same). Cut the screen into 4 or 8 strips, one per thread. Each
draws all objects that touch its strip, from back to front. Strips do not share pixels, so there is no
conflict. The global "current sprite" variables must become private to each thread. Not needed if the
GPU draws.

**3. The multiplayer hash** (S, Same). The world is hashed in independent blocks and the results are
added up. Order does not matter in a sum, so blocks can go to different threads. One catch: the code
briefly sets some unit fields to zero while hashing. Each unit must stay with one thread, and nothing
else may read it then. A nice first project.

**4. Loading graphics** (M, Same). Each file is independent, and no game is running yet.

**5. Saving and compression** (M, Same). Copy the state, then pack and write it in the background.

**6. Videos** (M, Same). A thread decodes the next picture of a lord's video; the main thread shows it.

**7. Sound** (M, Same). The simulation writes "play sound 12 at this position" into a list. An audio
thread does the rest. The music refill already works in this way, using a timer. This also removes a
side effect from the unit code, which helps idea 9.

**8. Minimap** (S, Same). Draw it from a snapshot in the background, 10 times per second.

### Worth it, but harder

**9. Searching for enemies** (M, Order). Hundreds of units ask "who is near me?". With "think, then
act" the pure search can run in parallel. But the current function also starts movement at once, and
later units see that. To match the original exactly, check in the act phase whether the answer is
still right. Without that check the game is slightly different, but still equal on all PCs.

**10. Line of sight** (M, Same). It mostly just reads heights. Collect the questions, answer them in
parallel. It stores a few intermediate values globally, which must become local first.

**11. Pathfinding** (L, Changes). Units hand in requests; workers with their own workspace answer them.
The answer must be used at a **fixed** tick, for example always exactly 2 ticks later. If it is not
ready, the game waits. "Use it when it is done" would break multiplayer. The map must not change
meanwhile, so workers need a snapshot of the walking layers, or must finish within the tick.

**12. AI players** (L, Changes). Up to seven AIs plan at different ticks. Each can think on its own
thread using a snapshot, and give its orders at a fixed later tick. As a bonus, AI spikes disappear. But
the AI code changes many shared tables as it thinks.

**13. AI maps and attack planning** (M, Order). Rating tiles, counting walls and planning sieges are large
loops that mostly read. Give each thread a part of the map. If two spots have equal scores, always
choose the lower tile number.

**14. Areas after building walls** (M, Changes). Calculate the new area map in the background into a
**second** layer and swap at a fixed tick. Until then units use the old areas; the original already
delays this by up to 200 ticks.

**15. Rebuilding map layers** (M, Same). Tile pictures and height layers often depend only on the tile
and its neighbours. Split the map into strips: read the old layer, write a new one.

**16. Enemy lists for each player** (S, Same). These are built one player per tick. Each player has their
own list, so all can be built together, provided that shared helper variables (such as the distance
result) become local.

**17. Counting** (S, Same). For troop counts, population or statistics, each thread counts its part, and
the parts are added at the end. Such loops are short, so starting threads may cost more than it saves.

**18. Trees, dust and smoke** (S, Order). They hardly influence each other. Decoration could move fully to
the render thread. Things that use random numbers or set fire to something must stay.

**19. Wildlife grid** (S, Same). Its 40 slices look independent, but they are already spread over 40
ticks and skirmish does not use them. The gain is small.

**20. Network** (M, Order). A thread can receive and unpack messages. Commands must still be carried out on
the exact tick they are meant for.

### Better left alone

**21. All units in parallel** (L, Changes). Split the map into regions and update distant regions at the
same time, or let every unit read last tick's world and write a new one. Both are possible, and both
need every unit function rewritten: they use globals, random numbers, sounds, arrows and other units.
Do this only when everything else is done, and expect the game to play slightly differently.

**22. Buildings and entities in parallel** (L, Changes). The same problem: buildings share stockpiles
and workers, arrows hit units.

**23. Independent steps of the tick side by side** (M, Order). Could `updateTrees` run beside
`updateClimbData`? Only if they share no data at all. Most steps share the map or random numbers, so
expect few pairs and little gain.

**24. Economy rules** (S, Same). Taxes, food and popularity are tiny calculations. Threads would make
them slower.

**25. Two ticks at once** (not possible). Tick 101 needs the result of tick 100.

## A sensible plan

1. Build a [measuring and replay test](measuring.md). Without it you cannot see a broken sync.
2. Do the easy, isolated ones: hash, loading, saving (3, 4, 5).
3. Replace globals such as `DAT_CurrentUnitSlotID` with function parameters, step by step.
4. Collect sounds and effects in lists instead of starting them directly (7).
5. Separate drawing and simulation (1). Now high FPS and smooth movement are possible.
6. Parallel searching and line of sight (9, 10), then pathfinding (11) and AI (12).
7. Stop when it is fast enough. Every thread makes bugs harder to find.
