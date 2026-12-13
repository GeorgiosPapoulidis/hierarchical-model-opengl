Active development of this project happens on GitLab on https://gitlab.com/geopapougr/hierarchical-model-opengl

This is a tool for viewing a hierarchical model in 3D space, and performing multiple compound configurable movements, that respect the hierarchical nature of the model. A 3D space of balls is also available, with toogles for different physics calculations. Both are implemented in opengl.

How to run for the first time:
1. Open terminal in the current directory
2. Run:
rm -rf build && cmake -B build -S . && cmake --build build --target run

How to run for a second time, without recompilation:
1. Open terminal in the current directory
2. Run:
cmake --build build --target run
