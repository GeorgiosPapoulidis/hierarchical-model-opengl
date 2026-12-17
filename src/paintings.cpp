#include "paintings.h"
#include "config.h"
#include "paintingUtils.h"
#include <GL/freeglut.h>
#include <algorithm>
#include <array>
#include <optional>
#include <vector>

static bool advanceRotationTowardTarget(
    double targetRotation, double &currentRotation, double rotationIncrement) {
  if (targetRotation > currentRotation) {
    currentRotation =
        std::min(targetRotation, currentRotation + rotationIncrement);
    return true;
  }
  if (targetRotation < currentRotation) {
    currentRotation =
        std::max(targetRotation, currentRotation + rotationIncrement);
    return true;
  }
  return false;
}

void hierarchicalModelPaint(const std::array<GLdouble, 16> &modelviewMatrix) {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadMatrixd(modelviewMatrix.data());

  bool shouldRepaint = false;
  shouldRepaint |= advanceRotationTowardTarget(targetFrontLegRotation,
      currentFrontLegRotation, currentFrontLegRotationIncrement);
  shouldRepaint |= advanceRotationTowardTarget(
      targetNeckRotation, currentNeckRotation, currentNeckRotationIncrement);
  shouldRepaint |= advanceRotationTowardTarget(
      targetBodyRotation, currentBodyRotation, currentBodyRotationIncrement);

  // Draw Torso
  glPushMatrix();
  glTranslated(-TORSO_LENGTH * 3.0 / 4.0, Y_LEVEL_OF_BODY, 0.0);
  torsoPaint();
  glPopMatrix();

  if (shouldRepaint) {
    glutPostRedisplay();
  }
}

void torsoPaint() {
  glColor3fv(LIGHT_BROWN_1.data());
  glRotated(currentBodyRotation, 0.0, 0.0, 1.0);
  cylinderToTheRightPaint(TORSO_RADIUS, TORSO_LENGTH);

  // Draw neck
  glPushMatrix();
  glTranslated(TORSO_LENGTH - NECK_RADIUS / 2.0,
      TORSO_RADIUS / 2.0 - NECK_RADIUS / 2.0, 0.0);
  neckPaint();
  glPopMatrix();

  // Draw Front Left Thigh
  glPushMatrix();
  glTranslated(TORSO_LENGTH - THIGH_RADIUS, 0.0, -TORSO_RADIUS / 2.0);
  glRotated(-90.0, 0.0, 0.0, 1.0);
  frontLeftThighPaint();
  glPopMatrix();

  // Draw Front Right Thigh
  glPushMatrix();
  glTranslated(TORSO_LENGTH - THIGH_RADIUS, 0.0, TORSO_RADIUS / 2.0);
  glRotated(currentFrontLegRotation, 0.0, 0.0, 1.0);
  glRotated(-90.0, 0.0, 0.0, 1.0);
  frontRightThighPaint();
  glPopMatrix();

  // Draw Back Left Thigh
  glPushMatrix();
  glTranslated(THIGH_RADIUS, 0.0, -TORSO_RADIUS / 2.0);
  glRotated(-90.0, 0.0, 0.0, 1.0);
  glRotated(-currentBodyRotation, 0.0, 0.0, 1.0);
  backThighPaint();
  glPopMatrix();

  // Draw Back Right Thigh
  glPushMatrix();
  glTranslated(THIGH_RADIUS, 0.0, TORSO_RADIUS / 2.0);
  glRotated(-90.0, 0.0, 0.0, 1.0);
  glRotated(-currentBodyRotation, 0.0, 0.0, 1.0);
  backThighPaint();
  glPopMatrix();

  // Draw tail
  glPushMatrix();
  glTranslated(TAIL_RADIUS, TORSO_RADIUS / 2.0 - TAIL_RADIUS / 2.0, 0.0);
  glRotated(180.0 + TAIL_DOWNWARD_ANGLE_DEGREES, 0.0, 0.0, 1.0);
  tailPaint();
  glPopMatrix();
}

void neckPaint() {
  glColor3fv(LIGHT_BROWN_2.data());
  glRotated(currentNeckRotation, 0.0, 0.0, 1.0);
  cylinderToTheRightPaint(NECK_RADIUS, NECK_LENGTH);
  glPushMatrix();
  glTranslated(NECK_LENGTH - (HEAD_RADIUS / 2.0), 0.0, 0.0);
  headPaint();
  glPopMatrix();
}

void headPaint() {
  glColor3fv(LIGHT_BROWN_4.data());
  if (globalQuad.has_value()) {
    gluSphere(globalQuad.value(), HEAD_RADIUS, 32, 32);
  }
}

void tailPaint() {
  glColor3fv(LIGHT_BROWN_2.data());
  cylinderToTheRightPaint(TAIL_RADIUS, TAIL_LENGTH);
}

void frontLeftThighPaint() {
  glColor3fv(LIGHT_BROWN_2.data());
  cylinderToTheRightPaint(THIGH_RADIUS, THIGH_LENGTH);
  glPushMatrix();
  glTranslated(THIGH_LENGTH - THIGH_RADIUS / 2.0, 0.0, 0.0);
  frontLeftShinPaint();
  glPopMatrix();
}

void frontLeftShinPaint() {
  glColor3fv(LIGHT_BROWN_3.data());
  cylinderToTheRightPaint(SHIN_RADIUS, SHIN_LENGTH);
  glPushMatrix();
  glTranslated(
      SHIN_LENGTH - FOOT_RADIUS, SHIN_RADIUS / 2.0 - (FOOT_RADIUS / 2.0), 0.0);
  glRotated(90.0, 0.0, 0.0, 1.0);
  footPaint();
  glPopMatrix();
}

void frontRightThighPaint() {
  glColor3fv(LIGHT_BROWN_2.data());
  cylinderToTheRightPaint(THIGH_RADIUS, THIGH_LENGTH);
  glPushMatrix();
  glTranslated(THIGH_LENGTH - THIGH_RADIUS / 2.0, 0.0, 0.0);
  frontRightShinPaint();
  glPopMatrix();
}

void frontRightShinPaint() {
  double thighOffset = currentFrontLegRotation - MIN_THIGH_ANGLE;
  double shinRotation =
      MIN_FRONT_SHIN_ANGLE +
      thighOffset * (FRONT_SHIN_ANGLE_INCREMENT / THIGH_ANGLE_INCREMENT);
  double footRotation =
      MIN_FRONT_FOOT_ANGLE +
      thighOffset * (FRONT_FOOT_ANGLE_INCREMENT / THIGH_ANGLE_INCREMENT);

  glColor3fv(LIGHT_BROWN_3.data());
  glRotated(-shinRotation, 0.0, 0.0, 1.0);
  cylinderToTheRightPaint(SHIN_RADIUS, SHIN_LENGTH);
  glPushMatrix();
  glTranslated(
      SHIN_LENGTH - FOOT_RADIUS, SHIN_RADIUS / 2.0 - (FOOT_RADIUS / 2.0), 0.0);
  glRotated(90.0, 0.0, 0.0, 1.0);
  glRotated(-footRotation, 0.0, 0.0, 1.0);
  footPaint();
  glPopMatrix();
}

void backThighPaint() {
  glColor3fv(LIGHT_BROWN_2.data());
  cylinderToTheRightPaint(THIGH_RADIUS, THIGH_LENGTH);
  glPushMatrix();
  glTranslated(THIGH_LENGTH - THIGH_RADIUS / 2.0, 0.0, 0.0);
  backShinPaint();
  glPopMatrix();
}

void backShinPaint() {
  glColor3fv(LIGHT_BROWN_3.data());
  cylinderToTheRightPaint(SHIN_RADIUS, SHIN_LENGTH);
  glPushMatrix();
  glTranslated(
      SHIN_LENGTH - FOOT_RADIUS, SHIN_RADIUS / 2.0 - (FOOT_RADIUS / 2.0), 0.0);
  glRotated(90.0, 0.0, 0.0, 1.0);
  footPaint();
  glPopMatrix();
}

void footPaint() {
  glColor3fv(LIGHT_BROWN_4.data());
  cylinderToTheRightPaint(FOOT_RADIUS, FOOT_LENGTH);
}

void particleSystemPaint(const std::array<GLdouble, 16> &modelviewMatrix) {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadMatrixd(modelviewMatrix.data());

  glPushMatrix();

  double size = PARTICLE_SPAWN_BOX_HALF_EXTENT;
  GLfloat alpha = PARTICLE_BOX_FACE_ALPHA;

  // Draw Bottom surface
  glDepthMask(GL_TRUE);
  glBegin(GL_QUADS);
  glNormal3d(0.0, 1.0, 0.0);
  glColor4f(0.0f, 1.0f, 0.0f, 1.0f);
  glVertex3d(-size, -size, -size);
  glVertex3d(size, -size, -size);
  glVertex3d(size, -size, size);
  glVertex3d(-size, -size, size);
  glEnd();
  glBegin(GL_QUADS);
  glNormal3d(0.0, -1.0, 0.0);
  glColor4f(0.0f, 0.0f, 0.0f, 1.0f);
  glVertex3d(-size, -size - 1.0, -size);
  glVertex3d(size, -size - 1.0, -size);
  glVertex3d(size, -size - 1.0, size);
  glVertex3d(-size, -size - 1.0, size);
  glEnd();

  // Draw particles
  double windX = windEnabled ? WIND_VELOCITY_X : 0.0;
  double windY = windEnabled ? WIND_VELOCITY_Y : 0.0;
  double windZ = windEnabled ? WIND_VELOCITY_Z : 0.0;

  double energyKept = (collisionLossesEnabled)
                          ? COLLISION_ENERGY_KEPT_WITH_LOSSES
                          : COLLISION_ENERGY_KEPT_ELASTIC;

  for (Particle &particle : particles) {
    updateParticleAxisWithCollision(particle.x, particle.velocityX, windX,
        PARTICLE_COLLISION_BOUND, energyKept, MAXIMUM_PARTICLE_AXIS_SPEED);
    updateParticleAxisWithCollision(particle.y, particle.velocityY, windY,
        PARTICLE_COLLISION_BOUND, energyKept, MAXIMUM_PARTICLE_AXIS_SPEED);
    updateParticleAxisWithCollision(particle.z, particle.velocityZ, windZ,
        PARTICLE_COLLISION_BOUND, energyKept, MAXIMUM_PARTICLE_AXIS_SPEED);

    glPushMatrix();
    glTranslated(particle.x, particle.y, particle.z);
    glColor3fv(particle.color.data());
    glutSolidSphere(PARTICLE_RADIUS, 8, 8);
    glPopMatrix();
  }

  // Draw Cube

  glDepthMask(GL_FALSE);
  glBegin(GL_QUADS);

  glNormal3d(0.0, 0.0, 1.0);
  glColor4f(1.0f, 0.0f, 0.0f, alpha);
  glVertex3d(-size, -size, size);
  glVertex3d(size, -size, size);
  glVertex3d(size, size, size);
  glVertex3d(-size, size, size);

  glNormal3d(0.0, 0.0, -1.0);
  glColor4f(1.0f, 1.0f, 0.0f, alpha);
  glVertex3d(-size, -size, -size);
  glVertex3d(-size, size, -size);
  glVertex3d(size, size, -size);
  glVertex3d(size, -size, -size);

  glNormal3d(0.0, 1.0, 0.0);
  glColor4f(0.0f, 0.0f, 1.0f, alpha);
  glVertex3d(-size, size, -size);
  glVertex3d(-size, size, size);
  glVertex3d(size, size, size);
  glVertex3d(size, size, -size);

  glNormal3d(0.0, 1.0, 0.0);
  glColor4f(0.0f, 1.0f, 0.0f, 1.0f);
  glVertex3d(-size, -size, -size);
  glVertex3d(size, -size, -size);
  glVertex3d(size, -size, size);
  glVertex3d(-size, -size, size);

  glNormal3d(1.0, 0.0, 0.0);
  glColor4f(1.0f, 0.0f, 1.0f, alpha);
  glVertex3d(size, -size, -size);
  glVertex3d(size, size, -size);
  glVertex3d(size, size, size);
  glVertex3d(size, -size, size);

  glNormal3d(-1.0, 0.0, 0.0);
  glColor4f(0.0f, 1.0f, 1.0f, alpha);
  glVertex3d(-size, -size, -size);
  glVertex3d(-size, -size, size);
  glVertex3d(-size, size, size);
  glVertex3d(-size, size, -size);

  glEnd();

  glDepthMask(GL_TRUE);
  glPopMatrix();

  glutPostRedisplay();
}
