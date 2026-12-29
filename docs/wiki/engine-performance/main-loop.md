# The main loop

A game is a program that repeats the same few steps until you quit. In Crusader this loop is in
`WinMain` (`Global/WinMain.cpp`, `0x57BE10`). While a match runs, one round looks like this:

```text
┌─> 1. Handle a Windows message, if there is one (then start again)
│   2. Read keyboard and mouse, switch menus, choose music
│   3. Receive network commands
│   4. Decide how many game ticks to run now   (0 to 11)
│   5. Run that many ticks                      <- simulation
│   6. Scroll, find the tile under the mouse
│   7. Draw the map, units, menus and minimap   <- rendering
│   8. Update sounds
│   9. Copy the finished picture to the screen
└── 10. Measure how long all this took, repeat
```

All of these steps run on **one thread**, one after the other. (There is a small exception: a
Windows timer refills the music buffer in the background, 20 times per second.)

## Ticks and frames are different things

The world must run at the same speed on a slow and a fast PC. So the game counts time in ticks of
fixed length: at the default speed of 40 ticks per second, a tick stands for 25 ms. Drawing a frame
takes as long as it takes.

`determineGameTicksToPerform` (`Synchrony/GameSynchronyState/`, `0x487A30`) connects the two. It
keeps a small time account:

- The real time of the last round is paid in; the length of one tick is taken out.
- Balance clearly negative (we are too fast): run **0** ticks this round.
- Balance about even: run **1** tick.
- Balance positive (we are behind): run several ticks to catch up, at most **11**.

An example at 40 ticks per second:

| One round takes | FPS | What happens |
| --- | --- | --- |
| 5 ms | 200 | Only about one frame in five has a tick. The others show units in the same place. |
| 25 ms | 40 | Every frame has one tick. |
| 50 ms | 20 | About two ticks per frame. |

## Why slow gets slower

Suppose drawing is slow. The time account grows, so the next round runs more ticks. That makes the
round longer still, and the FPS falls further. The game has an emergency brake: when ticks
themselves are slow, it forgets the missing time and runs only two or three. The game world then
runs in slow motion instead of freezing.

This is why both halves matter: faster ticks give more FPS, and faster drawing leaves more time for
ticks.

## Multiplayer

All PCs calculate the whole world themselves and only send each other the players' commands. This is
called **lockstep**. If you are ahead of the slowest player, your game slows down to wait. So one
slow PC slows everybody, and speeding up the simulation helps every player in the match.

Lockstep only works if all PCs calculate exactly the same thing. Every 200 ticks they compare a
**hash** (a kind of fingerprint) of the world. Keep this in mind for every idea in these articles.

## Ideas for the main loop

**1. Do not draw frames nobody sees** (S, Same). `renderBltAndFlip` (`0x470040`) skips the copy to
the screen if less than 5 ms have passed. By then the frame has already been drawn completely.
Checking this *before* drawing saves all that work.

**2. Limit the frame rate and sleep** (S, Same). The loop never rests, so it keeps one CPU core
100% busy even when there is nothing to do. A frame limiter that sleeps saves power and heat, which
also lets laptops keep a high clock speed.

**3. Skip the redraw if nothing changed** (M, Same). When a round has 0 ticks and the camera, mouse,
water and menus did not change, the old picture is still correct.

**4. Interpolate between ticks** (M, Same). Remember each unit's previous and current position. A
frame halfway between two ticks draws the unit halfway between them. The simulation still runs at
40 ticks, but movement looks smooth at 60, 144 or more FPS. It costs one tick of extra delay in the
picture. **This is the idea that makes high FPS visible at all.**

**5. Use a precise clock** (S, Same). The game measures time in whole milliseconds with
`timeGetTime`. A round of 1.4 ms is counted as 1 or 2. `QueryPerformanceCounter` is far more exact.

**6. Use exact tick lengths** (S, Same). `1000 / gameSpeed` is rounded down. Speed 60 becomes 16 ms
per tick, which is really 62.5 ticks per second; speed 90 becomes 11 ms, about 91. This gives no
extra speed, but smoother timing.

**7. Better catch-up rules** (M, Same). Instead of running up to 11 ticks in one go, give ticks a
time budget per frame (say 20 ms) and spread the rest over the next frames. One long freeze becomes
several short delays.

**8. Handle all Windows messages at once** (S, Same). The loop handles one message per round and
starts again. Emptying the whole queue before the frame is a tiny gain, and mouse input feels more
direct.

**9. Do not wait for the monitor on the game thread** (M, Same). In fullscreen, `Flip` with
`DDFLIP_WAIT` waits for the monitor. The simulation could use that time. Triple buffering or a
separate [render thread](multithreading.md) solves this.

**10. Update things as often as they need it** (S, Same). Music choice, ambient sound and hover
information run every frame. Ten to thirty times per second is enough, whatever the FPS.

**11. Slow down menus and paused games** (S, Same). A main menu or a paused match does not need
200 frames per second. A lower limit there costs nothing.

**12. Play videos outside the tick loop** (S, Same). `processBinkFrames` is called after *every*
tick, so while catching up it can run 11 times for one visible frame. Once per frame is enough.
