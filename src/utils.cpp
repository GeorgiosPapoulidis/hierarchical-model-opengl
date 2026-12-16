#include "utils.h"
#include "config.h"
#include <GL/freeglut.h>
#include <algorithm>

void windowResized(int newWidth, int newHeight) {
  if (newWidth <= 0 || newHeight <= 0) {
    return;
  }

  glViewport(0, 0, newWidth, newHeight);

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  double halfWidth = newWidth / 2.0;
  double halfHeight = newHeight / 2.0;
  double halfDepth = std::max(halfWidth, halfHeight);

  glOrtho(
      -halfWidth, halfWidth, -halfHeight, halfHeight, -halfDepth, halfDepth);
}

void clearInputState() {
  leftMouseButtonHeldDown = false;
  zKeyHeldDown = false;
  leftShiftKeyHeldDown = false;
  rightShiftKeyHeldDown = false;
  leftCtrlKeyHeldDown = false;
  rightCtrlKeyHeldDown = false;
  keyboardModifiers = 0;
}
