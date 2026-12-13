#include "mouse.h"
#include "camera.h"
#include "config.h"
#include "curveCalculations.h"
#include "utils.h"
#include <GL/freeglut.h>

void mouseWheel(int wheel, int direction, int windowX, int windowY) {
  // Handle Z axis Translations with mouse wheel
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) ==
      GLUT_ACTIVE_SHIFT) {
    if (direction > 0) {
      moveCamera(0.0f, 0.0f, -Z_AXIS_MOVEMENT_INCREMENT);
    } else {
      moveCamera(0.0f, 0.0f, Z_AXIS_MOVEMENT_INCREMENT);
    }

    glutPostRedisplay();
    return;
  }

  // Handle Z axis Rotations with mouse wheel
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) ==
      GLUT_ACTIVE_CTRL) {
    if (direction > 0) {
      rotateCamera(Z_AXIS_ROTATION_INCREMENT, 0.0f, 0.0f, 1.0f);
    } else {
      rotateCamera(-Z_AXIS_ROTATION_INCREMENT, 0.0f, 0.0f, 1.0f);
    }

    glutPostRedisplay();
    return;
  }
}

void mouse(int button, int state, int windowX, int windowY) {
  // Dont handle other mouse events besides left click
  if (button != GLUT_LEFT_BUTTON) {
    return;
  }

  // Modifiers are handled by motion func
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) ==
      (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) {
    return;
  }

  // Prepare data for movement and rotations
  windowY = getViewport()[3] - windowY;
  previousMouseWindowX = windowX;
  previousMouseWindowY = windowY;
  modelviewOldMatricesMap[currentQuestionID] =
      modelviewMatricesMap[currentQuestionID];
  leftButtonHeldDown = (state == GLUT_DOWN);
}

// Triggered on every mouse movement
void motion(int windowX, int windowY) {
  // Ignore mouse movement with no left click pressed
  if (!leftButtonHeldDown) {
    return;
  }

  windowY = getViewport()[3] - windowY;

  // Handle Translations with mouse
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) ==
      GLUT_ACTIVE_SHIFT) {
    glMatrixMode(GL_MODELVIEW);
    modelviewMatricesMap[currentQuestionID] =
        modelviewOldMatricesMap[currentQuestionID];

    if (zButtonHeldDown) {
      double zTranslation = windowY - previousMouseWindowY;
      moveCamera(0.0f, 0.0f, zTranslation);
    } else {
      double xTranslation = windowX - previousMouseWindowX;
      double yTranslation = windowY - previousMouseWindowY;
      moveCamera(xTranslation, yTranslation, 0.0f);
    }

    glutPostRedisplay();
    return;
  }

  // Handle Rotations with mouse
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) ==
      GLUT_ACTIVE_CTRL) {
    glMatrixMode(GL_MODELVIEW);
    modelviewMatricesMap[currentQuestionID] =
        modelviewOldMatricesMap[currentQuestionID];

    if (zButtonHeldDown) {
      double screenCenterX = getViewport()[2] * 0.5;
      double screenCenterY = getViewport()[3] * 0.5;

      double v1x = previousMouseWindowX - screenCenterX;
      double v1y = previousMouseWindowY - screenCenterY;

      double v2x = windowX - screenCenterX;
      double v2y = windowY - screenCenterY;

      double startingAngleRadians = std::atan2(v1y, v1x);
      double finalAngleRadians = std::atan2(v2y, v2x);

      double angleDifferenceRadians = finalAngleRadians - startingAngleRadians;

      // Normalize angle to [-pi, pi]
      if (angleDifferenceRadians > M_PI)
        angleDifferenceRadians -= 2.0 * M_PI;
      if (angleDifferenceRadians < -M_PI)
        angleDifferenceRadians += 2.0 * M_PI;

      double angleDifferenceDegrees = angleDifferenceRadians * (180.0 / M_PI);

      rotateCamera(angleDifferenceDegrees, 0.0f, 0.0f, 1.0f);
    } else {
      double dx = windowX - previousMouseWindowX;
      double dy = windowY - previousMouseWindowY;

      double length = std::sqrt(dx * dx + dy * dy);

      if (length > 0.0) {
        double axisX = -dy / length;
        double axisY = dx / length;

        double angle = length / MOUSE_DRAG_SENSITIVITY;

        rotateCamera(angle, axisX, axisY, 0.0f);
      }
    }

    glutPostRedisplay();
    return;
  }
}
