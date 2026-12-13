#include "utils.h"
#include "config.h"
#include <GL/freeglut.h>
#include <array>
#include <cmath>

void initModelviewMatrices() {
  for (int questionID : allQuestionIDs) {
    modelviewMatricesMap[questionID] = identityMatrixGLdouble;
    modelviewOldMatricesMap[questionID] = identityMatrixGLdouble;
  }
}

void windowResized(int newWidth, int newHeight) {
  glViewport(0, 0, newWidth, newHeight);

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();

  double halfWidth = newWidth / 2.0;
  double halfHeight = newHeight / 2.0;

  glOrtho(-halfWidth, halfWidth, -halfHeight, halfHeight,
      -std::max(newWidth, newHeight) / 2.0f,
      std::max(newWidth, newHeight) / 2.0f);
}
