Linking: include and library paths point to external/SDL3, SDL3.lib is in Additional Dependencies, and a post-build step copies SDL3.dll into $(OutDir). Startup check prints matching header and DLL versions (3004022).
The y-coordinate uses the width because the y position only increments after the index has passed through an entire row, and a row is width units long. 

## Stage 0
Working: the window closes on Escape or the X button. A CPU pixel buffer (test pattern, 640x480) reaches the screen through a streaming texture. Scaled to a resizeable 1280x960 window.

Decisions:
- XRGB8888 instead of 24-bit RGB: each pixel is one 32-bit integer, so it can be written in a single assignment and indexed with y * width + x. The cost is one unused byte per pixel.
- Streaming texture instead of static: the CPU replaces the image every frame.
- SDL_UpdateTexture instead of locking: the renderer draws into its own buffer, which it can read and keep between frames, and SDL only receives a copy. SDL's docs recommend locking for frequent updates, so measure both in Stage 8.
- Currently, the render size is different than the window size so that the CPU will be able to compute the pixel buffer smoothly fast enough for a 30 FPS target. Raising the render size means raising the time to compute the whole buffer.
- We use nearest scaling instead of linear scaling to avoid blending or the creation of new pixel colors that the pixel buffer didn't intend to display.

Next action: animate a gradient in the pixel buffer, so the image changes every frame.