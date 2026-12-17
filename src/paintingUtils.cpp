#include "paintingUtils.h"
#include "config.h"
#include <GL/freeglut.h>
#include <algorithm>
#include <optional>

static void cylinderAlongPositiveZPaint(double radius, double height) {
  gluCylinder(globalQuad.value(), radius, radius, height, 32, 1);

  glPushMatrix();
  glRotated(180.0, 1.0, 0.0, 0.0);
  gluDisk(globalQuad.value(), 0.0, radius, 32, 1);
  glPopMatrix();

  glPushMatrix();
  glTranslated(0.0, 0.0, height);
  gluDisk(globalQuad.value(), 0.0, radius, 32, 1);
  glPopMatrix();
}

void cylinderUpwardsPaint(double radius, double height) {
  if (!globalQuad.has_value()) {
    return;
  }

  glPushMatrix();
  glRotated(-90.0, 1.0, 0.0, 0.0);
  cylinderAlongPositiveZPaint(radius, height);
  glPopMatrix();
}

void cylinderToTheRightPaint(double radius, double height) {
  if (!globalQuad.has_value()) {
    return;
  }

  glPushMatrix();
  glRotated(90.0, 0.0, 1.0, 0.0);
  cylinderAlongPositiveZPaint(radius, height);
  glPopMatrix();
}

void updateParticleAxisWithCollision(double &position, double &velocity,
    double windVelocity, double collisionBound, double energyKept,
    double maxAxisSpeed) {
  double totalVelocity =
      std::clamp(velocity + windVelocity, -maxAxisSpeed, maxAxisSpeed);
  if (velocity == 0.0) {
    if ((position >= collisionBound && windVelocity > 0.0) ||
        (position <= -collisionBound && windVelocity < 0.0)) {
      totalVelocity = 0.0;
    }
  }

  double oldPosition = position;
  position += totalVelocity;

  if (totalVelocity > 0.0 && position > collisionBound) {
    double wall = collisionBound;
    double collisionTimeFraction = (wall - oldPosition) / totalVelocity;

    // Compute internal velocity so the total bounce velocity is correct
    velocity = (-totalVelocity * energyKept) - windVelocity;

    double timeRemaining = 1.0 - collisionTimeFraction;
    double newTotalVelocity = velocity + windVelocity;

    position = wall + (newTotalVelocity * timeRemaining);
    if (position > wall) {
      position = wall;
    }
  } else if (totalVelocity < 0.0 && position < -collisionBound) {
    double wall = -collisionBound;
    double collisionTimeFraction = (wall - oldPosition) / totalVelocity;

    velocity = (-totalVelocity * energyKept) - windVelocity;

    double timeRemaining = 1.0 - collisionTimeFraction;
    double newTotalVelocity = velocity + windVelocity;

    position = wall + (newTotalVelocity * timeRemaining);
    if (position < wall) {
      position = wall;
    }
  }
}
