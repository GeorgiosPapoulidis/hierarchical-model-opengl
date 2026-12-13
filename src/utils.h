#pragma once
#include <GL/freeglut.h>
#include <array>

void initModelviewMatrices();

void windowResized(int newWidth, int newHeight);

inline std::array<GLint, 4> getViewport() {
  std::array<GLint, 4> viewport;
  glGetIntegerv(GL_VIEWPORT, viewport.data());
  return viewport;
}

inline std::array<GLdouble, 16> getProjectionMatrix() {
  std::array<GLdouble, 16> matrix;
  glGetDoublev(GL_PROJECTION_MATRIX, matrix.data());
  return matrix;
}
