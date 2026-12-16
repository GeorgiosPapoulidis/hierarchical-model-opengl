#include "mouse.h"
#include "camera.h"
#include "config.h"
#include "keyboard.h"
#include "utils.h"
#include <GL/freeglut.h>
#include <array>
#include <cmath>
#include <numbers>

void mouse(int button, int state, int windowX, int windowY) {
  syncKeyboardModifiers();

  // Don't handle other mouse events besides left click
  if (button != GLUT_LEFT_BUTTON) {
    return;
  }

  // Prepare data for movement and rotations
  updateCurrentCameraDragAnchor(windowX, windowY);
  leftMouseButtonHeldDown = (state == GLUT_DOWN);
}

// Triggered on every mouse movement
void motion(int windowX, int windowY) {
  // Ignore mouse movement with no left click pressed
  if (!leftMouseButtonHeldDown) {
    return;
  }

  const std::array<GLint, 4> viewport = getViewport();
  windowY = viewport[3] - windowY;

  // Handle Translations with mouse
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) ==
      GLUT_ACTIVE_SHIFT) {
    modelviewMatrices[currentQuestionID] =
        previousModelviewMatrices[currentQuestionID];

    if (zKeyHeldDown) {
      double zTranslation = windowY - previousMouseWindowY;
      moveCurrentCamera(0.0, 0.0, zTranslation);
    } else {
      double xTranslation = windowX - previousMouseWindowX;
      double yTranslation = windowY - previousMouseWindowY;
      moveCurrentCamera(xTranslation, yTranslation, 0.0);
    }
    glutPostRedisplay();
    return;
  }

  // Handle Rotations with mouse
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) ==
      GLUT_ACTIVE_CTRL) {
    if (zKeyHeldDown) {
      double screenCenterX = viewport[2] * 0.5;
      double screenCenterY = viewport[3] * 0.5;

      double previousOffsetFromCenterX = previousMouseWindowX - screenCenterX;
      double previousOffsetFromCenterY = previousMouseWindowY - screenCenterY;

      double currentOffsetFromCenterX = windowX - screenCenterX;
      double currentOffsetFromCenterY = windowY - screenCenterY;

      if ((currentOffsetFromCenterX * currentOffsetFromCenterX +
              currentOffsetFromCenterY * currentOffsetFromCenterY) <
          MOUSE_CIRCULAR_ROTATION_MINIMUM_RADIUS_SQUARED) {
        return;
      }

      if ((previousOffsetFromCenterX * previousOffsetFromCenterX +
              previousOffsetFromCenterY * previousOffsetFromCenterY) <
          MOUSE_CIRCULAR_ROTATION_MINIMUM_RADIUS_SQUARED) {
        previousMouseWindowX = windowX;
        previousMouseWindowY = windowY;
        return;
      }

      modelviewMatrices[currentQuestionID] =
          previousModelviewMatrices[currentQuestionID];

      double startingAngleRadians =
          std::atan2(previousOffsetFromCenterY, previousOffsetFromCenterX);
      double finalAngleRadians =
          std::atan2(currentOffsetFromCenterY, currentOffsetFromCenterX);

      double angleDifferenceRadians = finalAngleRadians - startingAngleRadians;

      // Normalize angle to [-pi, pi]
      if (angleDifferenceRadians > std::numbers::pi) {
        angleDifferenceRadians -= 2.0 * std::numbers::pi;
      }
      if (angleDifferenceRadians < -std::numbers::pi) {
        angleDifferenceRadians += 2.0 * std::numbers::pi;
      }

      double angleDifferenceDegrees =
          angleDifferenceRadians * (180.0 / std::numbers::pi);

      rotateCurrentCamera(angleDifferenceDegrees, 0.0, 0.0, 1.0);
      glutPostRedisplay();
    } else {
      modelviewMatrices[currentQuestionID] =
          previousModelviewMatrices[currentQuestionID];

      double dragDeltaX = windowX - previousMouseWindowX;
      double dragDeltaY = windowY - previousMouseWindowY;

      double dragDistance =
          std::sqrt(dragDeltaX * dragDeltaX + dragDeltaY * dragDeltaY);

      if (dragDistance > 0.0) {
        double rotationAxisX = -dragDeltaY / dragDistance;
        double rotationAxisY = dragDeltaX / dragDistance;

        double rotationAngleDegrees = dragDistance / MOUSE_DRAG_SENSITIVITY;

        rotateCurrentCamera(
            rotationAngleDegrees, rotationAxisX, rotationAxisY, 0.0);
      }
      glutPostRedisplay();
    }
    return;
  }
}

void mouseWheel(int, int direction, int windowX, int windowY) {
  syncKeyboardModifiers();

  // Handle Z axis Translations with mouse wheel
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) ==
      GLUT_ACTIVE_SHIFT) {
    if (direction > 0) {
      moveCurrentCamera(0.0, 0.0, -Z_AXIS_MOVEMENT_INCREMENT);
    } else {
      moveCurrentCamera(0.0, 0.0, Z_AXIS_MOVEMENT_INCREMENT);
    }
    updateCurrentCameraDragAnchor(windowX, windowY);
    glutPostRedisplay();
    return;
  }

  // Handle Z axis Rotations with mouse wheel
  if ((keyboardModifiers & (GLUT_ACTIVE_SHIFT | GLUT_ACTIVE_CTRL)) ==
      GLUT_ACTIVE_CTRL) {
    if (direction > 0) {
      rotateCurrentCamera(Z_AXIS_ROTATION_INCREMENT_DEGREES, 0.0, 0.0, 1.0);
    } else {
      rotateCurrentCamera(-Z_AXIS_ROTATION_INCREMENT_DEGREES, 0.0, 0.0, 1.0);
    }
    updateCurrentCameraDragAnchor(windowX, windowY);
    glutPostRedisplay();
    return;
  }
}
