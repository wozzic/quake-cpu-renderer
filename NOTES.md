Linking: include and library paths point to external/SDL3, SDL3.lib is in Additional Dependencies, and a post-build step copies SDL3.dll into $(OutDir). Startup check prints matching header and DLL versions (3004022).
The y-coordinate uses the width because the y position only increments after the index has passed through an entire row, and a row is width units long. 

## Stage 0
Working: the window closes on Escape or the X button. A CPU pixel buffer (solid red, 640x480) reaches the screen through a streaming texture.

Decisions:
- XRGB8888 instead of 24-bit RGB: each pixel is one 32-bit integer, so it can be written in a single assignment and indexed with y * width + x. The cost is one unused byte per pixel.
- Streaming texture instead of static: the CPU replaces the image every frame.
- SDL_UpdateTexture instead of locking: the renderer draws into its own buffer, which it can read and keep between frames, and SDL only receives a copy. SDL's docs recommend locking for frequent updates, so measure both in Stage 8.

Next action: Next action: show the 640x480 image in a larger window, keeping render size and window size separate, and use the test pattern to check that the scaled image is still correct and its edges stay sharp.