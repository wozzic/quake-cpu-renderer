Linking: include and library paths point to external/SDL3, SDL3.lib is in Additional Dependencies, and a post-build step copies SDL3.dll into $(OutDir). Startup check prints matching header and DLL versions (3004022).
The y-coordinate uses the width because the y position only increments after the index has passed through an entire row, and a row is width units long. 

## Stage 0
Working: the window closes on Escape or the X button. A CPU pixel buffer (animated blue gradient, 640x480) reaches the screen through a streaming texture. Scaled to a resizeable 1280x960 window with FPS counter in the top left.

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

Next action: start Stage 1 by drawing a line between two points in the pixel buffer