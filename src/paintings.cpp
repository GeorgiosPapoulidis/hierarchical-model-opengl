#include "paintings.h"
#include "config.h"
#include "paintingUtils.h"
#include <GL/freeglut.h>
#include <algorithm>
#include <iostream>

void hierarchicalModelPaint() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadMatrixd(modelviewMatrices[currentQuestionID].data());

  bool shouldRepaint = false;

  if (targetFrontLegRotation > currentFrontLegRotation) {
    currentFrontLegRotation = std::min(targetFrontLegRotation,
        currentFrontLegRotation + currentFrontLegRotationIncrement);
    shouldRepaint = true;
  }
  if (targetNeckRotation > currentNeckRotation) {
    currentNeckRotation = std::min(
        targetNeckRotation, currentNeckRotation + currentNeckRotationIncrement);
    shouldRepaint = true;
  }
  if (targetBodyRotation > currentBodyRotation) {
    currentBodyRotation = std::min(
        targetBodyRotation, currentBodyRotation + currentBodyRotationIncrement);
    shouldRepaint = true;
  }

  if (targetFrontLegRotation < currentFrontLegRotation) {
    currentFrontLegRotation = std::max(targetFrontLegRotation,
        currentFrontLegRotation + currentFrontLegRotationIncrement);
    shouldRepaint = true;
  }
  if (targetNeckRotation < currentNeckRotation) {
    currentNeckRotation = std::max(
        targetNeckRotation, currentNeckRotation + currentNeckRotationIncrement);
    shouldRepaint = true;
  }
  if (targetBodyRotation < currentBodyRotation) {
    currentBodyRotation = std::max(
        targetBodyRotation, currentBodyRotation + currentBodyRotationIncrement);
    shouldRepaint = true;
  }
  // Draw Torso
  glPushMatrix();
  glTranslatef(-TORSO_LENGTH * 3.0f / 4.0f, Y_LEVEL_OF_BODY, 0);
  torsoPaint();
  glPopMatrix();

  if (shouldRepaint) {
    glutPostRedisplay();
  }
}

void torsoPaint() {
  glColor3fv(LIGHT_BROWN_1.data());
  glRotatef(currentBodyRotation, 0.0, 0.0, 1.0);
  cylinderToTheRightPaint(TORSO_RADIUS, TORSO_LENGTH);

  // Draw neck
  glPushMatrix();
  glTranslatef((float)TORSO_LENGTH - (float)NECK_RADIUS / 2.0f,
      (float)TORSO_RADIUS / 2.0f - (float)NECK_RADIUS / 2.0f, 0);
  neckPaint();
  glPopMatrix();

  // Draw Front Left Thigh
  glPushMatrix();
  glTranslatef((float)TORSO_LENGTH - (float)THIGH_RADIUS, 0, -TORSO_RADIUS / 2);
  glRotatef(-90, 0.0, 0.0, 1.0);
  frontLeftThighPaint();
  glPopMatrix();

  // Draw Front Right Thigh
  glPushMatrix();
  glTranslatef((float)TORSO_LENGTH - (float)THIGH_RADIUS, 0, TORSO_RADIUS / 2);
  glRotatef(currentFrontLegRotation, 0.0, 0.0, 1.0);
  glRotatef(-90, 0.0, 0.0, 1.0);
  frontRightThighPaint();
  glPopMatrix();

  // Draw Back Left Thigh
  glPushMatrix();
  glTranslatef((float)THIGH_RADIUS, 0, -TORSO_RADIUS / 2);
  glRotatef(-90, 0.0, 0.0, 1.0);
  glRotatef(-currentBodyRotation, 0.0, 0.0, 1.0);
  backThighPaint();
  glPopMatrix();

  // Draw Back Right Thigh
  glPushMatrix();
  glTranslatef((float)THIGH_RADIUS, 0, TORSO_RADIUS / 2);
  glRotatef(-90, 0.0, 0.0, 1.0);
  glRotatef(-currentBodyRotation, 0.0, 0.0, 1.0);
  backThighPaint();
  glPopMatrix();
}

void neckPaint() {
  glColor3fv(LIGHT_BROWN_2.data());
  glRotatef(currentNeckRotation, 0.0, 0.0, 1.0);
  cylinderToTheRightPaint(NECK_RADIUS, NECK_LENGTH);
  glTranslatef((float)NECK_LENGTH - (HEAD_RADIUS / 2.0f), 0, 0);
  glPushMatrix();
  headPaint();
  glPopMatrix();
}

void headPaint() {
  glColor3fv(LIGHT_BROWN_4.data());
  if (globalQuad.has_value()) {
    gluSphere(globalQuad.value(), HEAD_RADIUS, 32, 32);
  }
}

void frontLeftThighPaint() {
  glColor3fv(LIGHT_BROWN_2.data());
  cylinderToTheRightPaint(THIGH_RADIUS, THIGH_LENGTH);
  glTranslatef(THIGH_LENGTH - THIGH_RADIUS / 2, 0, 0);
  frontLeftShinPaint();
}

void frontLeftShinPaint() {
  glColor3fv(LIGHT_BROWN_3.data());
  cylinderToTheRightPaint(SHIN_RADIUS, SHIN_LENGTH);
  glTranslatef(
      SHIN_LENGTH - FOOT_RADIUS, SHIN_RADIUS / 2 - (FOOT_RADIUS / 2), 0);
  glRotatef(90, 0.0, 0.0, 1.0);
  footPaint();
}

void frontRightThighPaint() {
  glColor3fv(LIGHT_BROWN_2.data());
  glRotatef(currentFrontLegRotation, 0.0, 0.0, 1.0);
  glRotatef(-currentFrontLegRotation, 0.0, 0.0, 1.0);
  cylinderToTheRightPaint(THIGH_RADIUS, THIGH_LENGTH);
  glTranslatef(THIGH_LENGTH - THIGH_RADIUS / 2, 0, 0);
  frontRightShinPaint();
}

void frontRightShinPaint() {
  glColor3fv(LIGHT_BROWN_3.data());
  glRotatef(-currentFrontLegRotation, 0.0, 0.0, 1.0);
  cylinderToTheRightPaint(SHIN_RADIUS, SHIN_LENGTH);
  glTranslatef(
      SHIN_LENGTH - FOOT_RADIUS, SHIN_RADIUS / 2 - (FOOT_RADIUS / 2), 0);
  glRotatef(90, 0.0, 0.0, 1.0);
  glRotatef(-currentFrontLegRotation, 0.0, 0.0, 1.0);
  footPaint();
}

void backThighPaint() {
  glColor3fv(LIGHT_BROWN_2.data());
  cylinderToTheRightPaint(THIGH_RADIUS, THIGH_LENGTH);
  glTranslatef(THIGH_LENGTH - THIGH_RADIUS / 2, 0, 0);
  backShinPaint();
}

void backShinPaint() {
  glColor3fv(LIGHT_BROWN_3.data());
  cylinderToTheRightPaint(SHIN_RADIUS, SHIN_LENGTH);
  glTranslatef(
      SHIN_LENGTH - FOOT_RADIUS, SHIN_RADIUS / 2 - (FOOT_RADIUS / 2), 0);
  glRotatef(90, 0.0, 0.0, 1.0);
  footPaint();
}

void footPaint() {
  glColor3fv(LIGHT_BROWN_4.data());
  cylinderToTheRightPaint(FOOT_RADIUS, FOOT_LENGTH);
}

void particleSystemPaint() {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glMatrixMode(GL_MODELVIEW);
  glLoadMatrixd(modelviewMatrices[currentQuestionID].data());

  glPushMatrix();

  float size = 250.0f;
  float alpha = 0.08f;

  // Draw Botton surface
  glDepthMask(GL_TRUE);
  glBegin(GL_QUADS);
  glColor4f(0.0f, 1.0f, 0.0f, 1.0f);
  glVertex3f(-size, -size, -size);
  glVertex3f(size, -size, -size);
  glVertex3f(size, -size, size);
  glVertex3f(-size, -size, size);
  glEnd();
  glBegin(GL_QUADS);
  glColor4f(0.0f, 0.0f, 0.0f, 1.0f);
  glVertex3f(-size, -size - 1, -size);
  glVertex3f(size, -size - 1, -size);
  glVertex3f(size, -size - 1, size);
  glVertex3f(-size, -size - 1, size);
  glEnd();

  // Draw particles
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  glEnable(GL_COLOR_MATERIAL);
  glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);

  for (auto &particle : particles) {
    double windX = windEnabled ? 5.0 : 0.0;
    double windY = windEnabled ? 0.0 : 0.0;
    double windZ = windEnabled ? 3.0 : 0.0;

    double totalVx = particle.velocityX + windX;
    if (particle.velocityX == 0.0) {
      if ((particle.x >= 250.0 - 3.0 && windX > 0.0) ||
          (particle.x <= -250.0 + 3.0 && windX < 0.0)) {
        totalVx = 0.0;
      }
    }

    double totalVy = particle.velocityY + windY;
    if (particle.velocityY == 0.0) {
      if ((particle.y >= 250.0 - 3.0 && windY > 0.0) ||
          (particle.y <= -250.0 + 3.0 && windY < 0.0)) {
        totalVy = 0.0;
      }
    }

    double totalVz = particle.velocityZ + windZ;
    if (particle.velocityZ == 0.0) {
      if ((particle.z >= 250.0 - 3.0 && windZ > 0.0) ||
          (particle.z <= -250.0 + 3.0 && windZ < 0.0)) {
        totalVz = 0.0;
      }
    }

    double oldX = particle.x;
    double oldY = particle.y;
    double oldZ = particle.z;

    particle.x += totalVx;
    particle.y += totalVy;
    particle.z += totalVz;

    double energyKept = (collisionLossesEnabled) ? 0.8 : 1.0;

    // --- X AXIS ---
    if (totalVx > 0.0 && particle.x > 250.0 - 3.0) {
      double wallX = 250.0 - 3.0;
      double collisionTimeFraction = (wallX - oldX) / totalVx;

      // Compute internal velocity so the total bounce velocity is correct
      particle.velocityX = (-totalVx * energyKept) - windX;

      double timeRemaining = 1.0 - collisionTimeFraction;
      double newTotalVx = particle.velocityX + windX;

      particle.x = wallX + (newTotalVx * timeRemaining);
      if (particle.x > wallX)
        particle.x = wallX;
    } else if (totalVx < 0.0 && particle.x < -250.0 + 3.0) {
      double wallX = -250.0 + 3.0;
      double collisionTimeFraction = (wallX - oldX) / totalVx;

      particle.velocityX = (-totalVx * energyKept) - windX;

      double timeRemaining = 1.0 - collisionTimeFraction;
      double newTotalVx = particle.velocityX + windX;

      particle.x = wallX + (newTotalVx * timeRemaining);
      if (particle.x < wallX)
        particle.x = wallX;
    }

    // --- Y AXIS ---
    if (totalVy > 0.0 && particle.y > 250.0 - 3.0) {
      double wallY = 250.0 - 3.0;
      double collisionTimeFraction = (wallY - oldY) / totalVy;

      particle.velocityY = (-totalVy * energyKept) - windY;

      double timeRemaining = 1.0 - collisionTimeFraction;
      double newTotalVy = particle.velocityY + windY;

      particle.y = wallY + (newTotalVy * timeRemaining);
      if (particle.y > wallY)
        particle.y = wallY;
    } else if (totalVy < 0.0 && particle.y < -250.0 + 3.0) {
      double wallY = -250.0 + 3.0;
      double collisionTimeFraction = (wallY - oldY) / totalVy;

      particle.velocityY = (-totalVy * energyKept) - windY;

      double timeRemaining = 1.0 - collisionTimeFraction;
      double newTotalVy = particle.velocityY + windY;

      particle.y = wallY + (newTotalVy * timeRemaining);
      if (particle.y < wallY)
        particle.y = wallY;
    }

    // --- Z AXIS ---
    if (totalVz > 0.0 && particle.z > 250.0 - 3.0) {
      double wallZ = 250.0 - 3.0;
      double collisionTimeFraction = (wallZ - oldZ) / totalVz;

      particle.velocityZ = (-totalVz * energyKept) - windZ;

      double timeRemaining = 1.0 - collisionTimeFraction;
      double newTotalVz = particle.velocityZ + windZ;

      particle.z = wallZ + (newTotalVz * timeRemaining);
      if (particle.z > wallZ)
        particle.z = wallZ;
    } else if (totalVz < 0.0 && particle.z < -250.0 + 3.0) {
      double wallZ = -250.0 + 3.0;
      double collisionTimeFraction = (wallZ - oldZ) / totalVz;

      particle.velocityZ = (-totalVz * energyKept) - windZ;

      double timeRemaining = 1.0 - collisionTimeFraction;
      double newTotalVz = particle.velocityZ + windZ;

      particle.z = wallZ + (newTotalVz * timeRemaining);
      if (particle.z < wallZ)
        particle.z = wallZ;
    }

    glPushMatrix();
    glTranslated(particle.x, particle.y, particle.z);
    glColor3fv(particle.color.data());
    glutSolidSphere(3.0, 8, 8);
    glPopMatrix();
  }

  // Draw Cube

  glDepthMask(GL_FALSE);
  glBegin(GL_QUADS);

  glColor4f(1.0f, 0.0f, 0.0f, alpha);
  glVertex3f(-size, -size, size);
  glVertex3f(size, -size, size);
  glVertex3f(size, size, size);
  glVertex3f(-size, size, size);

  glColor4f(1.0f, 1.0f, 0.0f, alpha);
  glVertex3f(-size, -size, -size);
  glVertex3f(-size, size, -size);
  glVertex3f(size, size, -size);
  glVertex3f(size, -size, -size);

  glColor4f(0.0f, 0.0f, 1.0f, alpha);
  glVertex3f(-size, size, -size);
  glVertex3f(-size, size, size);
  glVertex3f(size, size, size);
  glVertex3f(size, size, -size);

  glColor4f(0.0f, 1.0f, 0.0f, 1.0f);
  glVertex3f(-size, -size, -size);
  glVertex3f(size, -size, -size);
  glVertex3f(size, -size, size);
  glVertex3f(-size, -size, size);

  glColor4f(1.0f, 0.0f, 1.0f, alpha);
  glVertex3f(size, -size, -size);
  glVertex3f(size, size, -size);
  glVertex3f(size, size, size);
  glVertex3f(size, -size, size);

  glColor4f(0.0f, 1.0f, 1.0f, alpha);
  glVertex3f(-size, -size, -size);
  glVertex3f(-size, -size, size);
  glVertex3f(-size, size, size);
  glVertex3f(-size, size, -size);

  glEnd();

  glDepthMask(GL_TRUE);

  glutPostRedisplay();
}
