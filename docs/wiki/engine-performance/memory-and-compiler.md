# Memory, compiler and loading

The ideas here do not change *what* is calculated, but how well the computer can do it.

## Why memory matters so much

A modern CPU can do hundreds of simple calculations in the time it needs to fetch one value from main
memory. That is why it has **caches**: small, very fast memories. Data always arrives in pieces of
64 bytes, called cache lines. Code is fast when the next value it needs is already in the cache.

Here are the large tables of the game:

| Table | Size of one | Slots | Total |
| --- | --- | --- | --- |
| Units | 1,168 bytes | 2,500 | 2.9 MB |
| Buildings | 812 bytes | 2,000 | 1.6 MB |
| Groups ("tribes") | 820 bytes | 1,250 | 1.0 MB |
| Entities (arrows, fire, ...) | 232 bytes | 3,000 | 0.7 MB |
| Trees | 156 bytes | 2,000 | 0.3 MB |
| Map layers | about 35 layers | 80,400 tiles | 5.6 MB |

A loop that asks every unit "are you alive?" needs 2 bytes per unit, but the units are 1,168 bytes
apart. So each question loads a new cache line, and more than 60 of its 64 bytes are not used.

## Ideas for memory

**1. Separate hot and cold data** (L, Same). "Hot" data is used all the time: alive, position, owner,
type. "Cold" data is rarely used: name, spare counters, the 400-byte path. Store hot fields in their own
small arrays. Searching for enemies then reads a few bytes per unit. This is called **structure of
arrays**.

**2. A compact copy as a first step** (M, Same). Changing all code that uses `units[i].x` is a huge
job. Instead, copy the hot fields into small arrays at the start of a tick and let only the expensive
searches read them. Watch out for values that change during the tick.

**3. Move paths out of the units** (M, Same). The path is over a third of each unit, and standing units
do not need one. Keep paths in a separate pool.

**4. Group layers that are used together** (L, Same). Pathfinding reads several layers for one tile, each
from a different place in memory. Storing those few values next to each other needs fewer loads.

**5. Store the map in blocks** (L, Same). The tile above is one row away in memory. Saving the map in small
blocks keeps all neighbours close. This touches nearly all map code, so it is a last resort.

**6. Use lookup tables wisely** (S, Same). Some tables were made to avoid calculations that are now almost
free. Others, like tile number to row, still help. Measure before removing any.

**7. Faster fill and copy** (S, Same). `fillMemory_ByteValue` clears memory 4 bytes at a time. The standard
`memset` and `memcpy` of a modern compiler use 16 or 32 bytes at once.

**8. No false sharing** (S, Same). Only for threads: if two threads write to the same cache line, they
slow each other down, even with different variables. Give each thread its own lines.

## Ideas for the compiler

OpenSHC is built with Visual Studio **2005**, using settings chosen to reproduce the original exe
(`/O2 /Ob1`). For an exact copy that is right. For a *fast* build we could add a second configuration.

**9. A modern compiler** (M, Same). It has much better optimisation, and the source can stay as it is.
Old code sometimes relies on lucky behaviour, such as uninitialised variables, so test carefully.

**10. Allow inlining** (S, Same). `/Ob1` stops the compiler from copying small functions into their
callers on its own. `/Ob2` removes many small calls.

**11. Optimise across files** (S, Same). With `/GL` and `/LTCG` the compiler sees the whole program at
once. Today only selected files use this.

**12. Profile-guided optimisation** (M, Same). Play a while with a special build that records which code
runs often. The compiler then arranges the program for exactly that.

**13. Newer CPU instructions** (S, Order). `/arch:SSE2` or higher allows SIMD. **Danger:** it may round
decimal numbers differently, and the simulation uses some. All players need the same build, or the
simulation must use whole numbers only.

**14. Turn off debug leftovers** (S, Same). The original still contains unused texts, counters and
debug displays. Each is tiny; remove them only where they sit in hot loops.

**15. Use 64 bits** (L, Same). It offers more CPU registers and more memory. But the code and save files
depend on 32-bit pointers and exact structure sizes, and the DLL must fit into the 32-bit original.
This is only possible once everything is reimplemented.

**16. Replace old handwritten assembly** (M, Same). Clever in 2002, but modern compilers often do better,
and they cannot optimise inside it. The pathfinding and sprite loops are candidates.

**17. Avoid divisions** (S, Same). Dividing by a variable is one of the slowest simple operations.
Distance and score calculations in inner loops can often calculate it once before the loop.

**18. Fewer calls through function pointers** (M, Order). Units and buildings call their update function
through a table. Handling all units of one type together would help the CPU, but changes the update
order. The gain is small compared with the risk.

## Ideas for loading, saving and sound

These do not raise the FPS, but remove waiting and stutter.

**19. Load files in parallel** (M, Same). At the start, graphics are read and colour-converted one file
after the other. Reading and converting can use all cores.

**20. Convert graphics once** (S, Same). Save the converted pictures on disk, or load a picture only when
it is first needed. The second way can cause a stutter in the game, so load ahead.

**21. Load whole files at once** (S, Same). One large read is faster than many small ones. Memory-mapped
files are another easy way.

**22. Autosave without a freeze** (M, Same). Copy the game state in memory (a few milliseconds), then
compress and write it on another thread.

**23. Keep common sounds in memory** (S, Same). Reading a sound file in the middle of a battle can cause a
stutter. Load battle sounds before the match.

**24. Limit repeated sounds** (S, Same). In a battle hundreds of units ask to play the same sound in one
tick. Stop after a few, before calculating distance and volume.

**25. Decode videos elsewhere** (M, Same). The small videos of the other lords are decoded on the main
thread. See [multithreading](multithreading.md).

**26. Write logs in the background** (S, Same). Collect debug messages in memory and write them later. A
file write in the middle of a tick can take surprisingly long.
