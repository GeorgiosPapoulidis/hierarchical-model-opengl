#pragma once
#include <GL/freeglut.h>
#include <array>

inline std::array<GLint, 4> getViewport() {
  std::array<GLint, 4> viewport;
  glGetIntegerv(GL_VIEWPORT, viewport.data());
  return viewport;
}

void windowResized(int newWidth, int newHeight);

void clearInputState();
