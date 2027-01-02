Linking: include and library paths point to external/SDL3, SDL3.lib is in Additional Dependencies, and a post-build step copies SDL3.dll into $(OutDir). Startup check prints matching header and DLL versions (3004022).
The y-coordinate uses the width because the y position only increments after the index has passed through an entire row, and a row is width units long. 

## Stage 1
Working: drawLine draws a white line between any two points in the pixel buffer, in any direction and at any steepness. Three calls draw a triangle outline over the gradient.

Decisions:
- XRGB8888 instead of 24-bit RGB: each pixel is one 32-bit integer, so it can be written in a single assignment and indexed with y * width + x. The cost is one unused byte per pixel.
- Streaming texture instead of static: the CPU replaces the image every frame.
- SDL_UpdateTexture instead of locking: the renderer draws into its own buffer, which it can read and keep between frames, and SDL only receives a copy. SDL's docs recommend locking for frequent updates, so measure both in Stage 8.
- Currently, the render size is different than the window size so that the CPU will be able to compute the pixel buffer smoothly fast enough for a 30 FPS target. Raising the render size means raising the time to compute the whole buffer.
- We use nearest scaling instead of linear scaling to avoid blending or the creation of new pixel colors that the pixel buffer didn't intend to display.
- Multiply before we divide in the gradient math so that the maximum RGB value scales properly with the maximum render width value. If you divide before you multiply, the value is cut off from the division which will just result in 0 and 255 * 0 is 0.
- Divide by kRenderWidth - 1 instead of kRenderWidth because the maximum x value an index can have is 639 and not 640.
- Wrap each pixel after 0x000000FF instead of 0x00FFFFFF so that it doesn't reset to black and then slowly work its way up to green, reset to black again, then up to red before finally resetting to black before blue.
- Compute each pixel from x and frameCount instead of adding 1 to the stored pixel so new pixels don't rely on old ones.
- We move by elapsed time rather than adding 1 per frame so the state changes at the same rate regardless of CPU speed.
- The shift starts as a double instead of an int because the amount of the action that needs to be computed is likely not going to be a full action (integer) since it was last computed but rather part of one.
- lastUpdated = curTime so we measure the actual time the new frame started being computed rather than the time since the computation ended.
- Delta time and the speed/actions/pace need to be the same unit of time. The current math exists to make seconds passed multiplied by actions per second.
- The average is over half a second so that it remains a readable number but updates enough to where it's accurate. If it were over the whole run, FPS would stabilize the longer the program ran and would become less accurate over time.
- Reset the saved seconds to 0 with the frame count so both cover the same time window. Leftover time would belong to a frame that was already counted.
- Pass pixels into drawLine by reference instead of by value: a copy would get drawn on and then thrown away, so nothing would reach the screen.
- Work out the slope and starting row inside the while loop instead of once before it: when the camera moves, the triangle's corners land somewhere new on the screen, so every line has to be recalculated each frame. If row kept its value between frames, the second frame would start at the bottom and write past the end of the buffer.
- Convert to double before dividing in the slope math: int division drops the decimals, so a slope of 0.75 becomes 0 and the line is flat. Multiplying first like in the gradient doesn't help here because the slope itself is a fraction.
- Keep row as a double and only cast it when indexing: each pass usually moves part of a row, and casting any earlier would lose that part.
- Swap the two points if the loop would have to count backwards: it only counts up, so otherwise it never runs. Both x and y get swapped because they belong to the same point. Swapping only x draws a line between two different corners.
- Loop over rows instead of columns when the line is taller than it is wide: looping over columns guarantees a pixel in every column, but a tall line moves more than one row per column, so rows get skipped and leave gaps. Looping over rows guarantees a pixel in every row.

- Invert the slope for tall lines (columns / rows instead of rows / columns): the loop moves one row at a time, so we need to know how many columns to move per row.
Next action: start Stage 1 by drawing a line between two points in the pixel buffer