# Drawing a frame

The game draws everything with the CPU. It does not use the 3D abilities of a graphics card at all.
Every pixel is copied by a loop into one big picture in normal memory, 4056 × 2076 pixels with
16 bits per pixel. The visible part of that picture is then sent to the screen.

## What happens in a frame

The heart is `ViewportRenderState::renderMap` (`Rendering/ViewportRenderState/renderMap.cpp`,
`0x4E8CF0`), a function of about 2,200 lines.

1. Reset the "drawn at" values of all units and buildings.
2. Go through the visible tiles **row by row, from the back to the front**.
3. For each tile, choose and draw the ground picture, wall or building part, tree and effects.
4. Between the rows, draw the units standing there (`renderUnits`).
5. Draw overlays: selection boxes, building preview, menus, minimap.

Drawing from back to front is called the **painter's algorithm**. A wall in front simply paints
over the soldier behind it, like oil paint on a canvas.

The important point: **the whole view is drawn again every frame**, even if the camera stands
still and nothing moves.

## How a sprite is stored

Sprites use run-length encoding (the TGX format): "skip 12 pixels, copy 5 pixels, repeat this
pixel 8 times". That is compact and skips transparent parts quickly. The drawing loops are
handwritten assembly from the time before SIMD instructions. **SIMD** means one instruction that
works on several values at once, for example 8 pixels of 16 bits.

## A surprise: the mouse is part of the drawing

How does the game know which unit is under the mouse? While drawing, it puts a special colour on the
pixel under the cursor. If a sprite paints over that pixel, the sprite is under the mouse. This is
clever, but it means that input and simulation depend on the drawing. Several ideas below need
this untangled first.

## Ideas: draw less

**1. Keep the ground in a second picture** (L, Same). Ground, rocks and buildings rarely change.
Draw them once into a cached picture and copy that each frame. The difficulty is that soldiers walk
*behind* walls, so walls and the ground must be kept apart, or tall things drawn again near units.

**2. Scroll by copying** (M, Same). When the camera moves 16 pixels, most of the picture is the same,
just shifted. Move the cached ground and draw only the new strip at the edge.

**3. Dirty rectangles** (L, Same). Remember which parts of the screen changed and redraw only those.
This is great for a quiet castle and useless in a huge battle, so it does not help the worst case.

**4. Cache per chunk** (L, Same). Split the map into blocks of 10 × 10 tiles and keep a finished
ground picture for each. The game already tracks changed 10 × 10 sectors for its picture layers
(`updateGFXLayers`), which is exactly the information needed.

**5. Skip what is hidden** (M, Same). A tile completely covered by a tower does not need drawing.
With a painter's algorithm such pixels are drawn several times (**overdraw**).

**6. Clip before drawing** (S, Same). For a sprite that is partly above the screen, the decoder reads
all hidden rows just to skip them. A small table with the start of each row lets it jump directly.

**7. Do not draw what the menu covers** (S, Same). Check whether the area below the menu bar is drawn
and then painted over. If so, stop the map there.

**8. Redraw menus only when they change** (M, Same). The menu can stay as a finished picture until a
value or the mouse changes it.

**9. Update the minimap less often** (S, Same). It is already drawn only every second frame. A fixed
rate of about 10 per second would be independent of the FPS. It also copies its pixels one at a
time; copying whole rows is faster.

## Ideas: draw each thing faster

**10. SIMD for copying and blending** (M, Same). Transparent effects need several table lookups per
pixel. With SSE2, 8 pixels can be blended at once. Copying ground tiles also gains, but less.

**11. Finished sprites per player colour** (M, Same). Units look up their player colour through a
palette for each pixel. Keeping converted copies of common sprites avoids that, but costs memory.

**12. Remove the white-cap search** (S, Same). For each open-sea tile, the renderer searches a list
of 45 wave positions, every frame. One small layer that says "wave here" replaces up to 45
comparisons with one.

**13. Move decisions out of the tile loop** (M, Same). Rotation, zoom and debug view are checked for
every single tile although they cannot change during a frame. Make a separate version of the loop
for each case, chosen once.

**14. Precompute the picture per tile** (M, Same). The flags of a tile are tested in a long chain of
`if`s in every frame. The result could be stored when the tile changes.

**15. Reset only units that were drawn** (S, Same). Each frame clears four values in every unit. Units
are 1,168 bytes large, so this loop strides through megabytes of memory. A short list of the units
drawn last time is enough.

**16. A list of visible units per row** (M, Same). Collect the units on the screen once, sort them by
row, and draw from that list, instead of finding them again through the tiles.

**17. Cheaper zoomed-out view** (M, Same). Zoomed out, the game covers four times the area. Prepared
half-size sprites and fewer tiny effects reduce the cost where it is highest.

**18. Fewer details under load** (S, Same). When frames get slow, draw fewer dust clouds, smoke puffs
and water frames. This only touches the picture, never the simulation.

## Ideas: use the graphics card

**19. Let the GPU show the picture** (M, Same). Keep drawing on the CPU, but upload the finished
picture as a texture to Direct3D or OpenGL. The GPU then does scaling and colour conversion. It also
avoids old DirectDraw, which newer Windows versions only emulate.

**20. Let the GPU draw the sprites** (L, Same). Put all sprites into a few large textures
(**atlases**) and send the GPU a list of rectangles. GPUs are built for exactly this. The renderer
becomes: collect a list, sort it, submit it. This is the largest possible gain for rendering and the
largest rewrite.

**21. Do palettes and blending in shaders** (M, Same). A shader is a small program that runs on the
GPU for each pixel. Player colours, shadows and transparency become almost free. Needs idea 20.

**22. Compute the unit under the mouse directly** (M, Same). Test which sprite rectangles contain the
mouse, front to back, then check one pixel of that sprite. This replaces the colour trick and is
**required** before ideas 1 to 4 and 20 can work fully.

**23. Draw at 60+ FPS with interpolation** (M, Same). See [the main loop](main-loop.md), idea 4. It
belongs with any of the ideas above, or the extra FPS will hardly be visible.

## Suggested order

Skip unseen frames, then fix the small loops (12, 15, 6), then untangle mouse picking (22). After
that, choose one big route: **either** ground caching (1, 2, 4) **or** GPU sprites (19, 20, 21).
Doing both wastes effort, because the GPU makes most of the caching unnecessary.
