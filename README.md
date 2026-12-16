Active development of this project happens on GitLab on https://gitlab.com/geopapougr/hierarchical-model-opengl

This is a tool for viewing a hierarchical model in 3D space, and performing multiple compound configurable movements, that respect the hierarchical nature of the model. A 3D space of balls is also available, with toggles for different physics calculations. Both are implemented in OpenGL.

Requirements:
1. CMake 3.13+
2. C++20 compiler
3. OpenGL, GLU, and FreeGLUT development libraries

How to run for the first time:
1. Open terminal in the current directory
2. Run:
rm -rf build && cmake -B build -S . && cmake --build build --target run

How to run for a second time, without unnecessary recompilation:
1. Open terminal in the current directory
2. Run:
cmake --build build --target run

Controls:
1. Right-click anywhere to open the menu (switch between Hierarchical Model and Particle System, control/reset model movements, toggle particle collision energy losses or wind, clear particles, reset camera, or print tooltips to console).
2. Hold SHIFT + mouse drag or arrow keys to move left/right/up/down; hold SHIFT+Z + vertical mouse drag or up/down arrows (or SHIFT + mouse wheel) to move along the Z-axis.
3. Hold CTRL + mouse drag or arrow keys to rotate around X/Y; hold CTRL+Z + circular mouse drag or arrow keys (or CTRL + mouse wheel) to rotate around the Z-axis.
