# Engine performance: how it works and how to make it faster

These articles explain what the Stronghold Crusader engine does every moment the game runs, and
collect ideas for making it faster. You need to know what a loop and an array are. You do not need
to know anything about game engines.

| Article | What you learn |
| --- | --- |
| [The main loop](main-loop.md) | How the game alternates between simulating and drawing |
| [One game tick](game-tick.md) | What gets calculated 40 times per second |
| [Drawing a frame](rendering.md) | How the picture is made, and ideas for speeding it up |
| [Speeding up the simulation](simulation-speedups.md) | Ideas for units, pathfinding, AI and buildings |
| [Memory, compiler and loading](memory-and-compiler.md) | Ideas that help everywhere at once |
| [Multithreading](multithreading.md) | What could run on more CPU cores, and what gets in the way |
| [Measured results](results.md) | Real timings of the original exe, and two experiments |
| [Faster pathfinding](pathfinding.md) | A tested way to remove most of the stutter |
| [Measuring](measuring.md) | How to find out whether an idea really helps |

## Words used here

| Word | Meaning |
| --- | --- |
| **Tick** | One step of the game world. Units move a little, a building works a little. The default is 40 per second. |
| **Frame** | One picture on the screen. Frames per second is **FPS**. |
| **Simulation** | All code that changes the game world. |
| **Rendering** | All code that draws the picture. |
| **Tile** | One small diamond of the map. The arrays have room for 80,400 of them. |
| **Layer** | An array with one entry per tile, for example the height of every tile. |
| **Slot** | One place in a fixed-size array. The game has 2,500 unit slots; many are usually empty. |
| **Spike** | One tick or frame that takes much longer than its neighbours. You feel it as a stutter. |
| **Deterministic** | The same input always gives exactly the same result. Multiplayer depends on this. |

## The short version

1. The game logic and the drawing share **one thread**, so a slow tick delays the picture and a
   slow picture delays the ticks.
2. More FPS alone will not look smoother. Units only move once per tick, so above 40 FPS (at the
   default speed) many frames show units in the same place. **Interpolation** fixes that.
3. In our [measurements](results.md) the average tick was cheap, about 0.7 ms with eight AIs. The
   stutter comes from single slow ticks, and those are mostly **pathfinding**: a whole group gets an
   order and every unit searches its own path. Our [experiment](pathfinding.md) cut the worst tick of a
   large battle from 234 to 35 ms. Redrawing the whole view every frame is the other big target.
4. The best first use of a second thread is separating drawing from the simulation. Running the
   units themselves in parallel is much harder.

## How ideas are labelled

**Effort** is small (S), medium (M) or large (L). **Result** says what happens to the game world:

- **Same**: done correctly, every tick ends in exactly the same state.
- **Order**: the same is possible, but only if you preserve the original order of ties, random
  numbers or updates. Easy to get subtly wrong.
- **Changes**: units may behave a little differently. All players in a multiplayer match need the
  same version, and the result can no longer be compared directly with the original game.

## Where this information comes from

The descriptions and ideas come from **reading the reimplemented source code**. The numbers come from
running the simulation of the original exe; see [Measured results](results.md) for the method and its
limits. Drawing was only estimated with stand-in graphics, so be more careful with those numbers.
[Measure](measuring.md) before you start.

The branch `split/3-exact-exe` contains source that builds an exe byte-for-byte equal to the
original. We compared it with the code described here: the tick order, the main loop and the
top-level pathfinding function are the same. `renderMap` is written quite differently there; we only
checked the first part of it, which follows the same method. That branch is the ideal reference for "how did the original behave?".

Addresses such as `0x57BE10` are for Crusader 1.41. Source paths are relative to `src/OpenSHC/`.

```{toctree}
:hidden:

main-loop
game-tick
rendering
simulation-speedups
memory-and-compiler
multithreading
results
pathfinding
measuring
```
