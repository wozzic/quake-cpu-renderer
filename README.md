# quake-cpu-renderer
A software rasterizer that loads Quake's E1M1 straight from Quake's original files, written from scratch in C++. You can fly around the familiar version of the level, textured and lit with Quake's original baked lighting.

SDL3 v3.4.22 is used only to open the window, read input, and display the finished frame. My own code computes every pixel on the CPU. 
