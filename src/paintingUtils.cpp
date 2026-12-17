#include "paintingUtils.h"
#include "config.h"
#include <GL/freeglut.h>

void cylinderUpwardsPaint(float radius, float height) {
  if (!globalQuad.has_value()) {
    return;
  }

  glPushMatrix();
  glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);

  gluCylinder(globalQuad.value(), radius, radius, height, 32, 1);

  glPushMatrix();
  glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
  gluDisk(globalQuad.value(), 0, radius, 32, 1);
  glPopMatrix();

  glPushMatrix();
  glTranslatef(0.0f, 0.0f, height);
  gluDisk(globalQuad.value(), 0, radius, 32, 1);
  glPopMatrix();

  glPopMatrix();
}

void cylinderToTheRightPaint(float radius, float height) {
  if (!globalQuad.has_value()) {
    return;
  }

  glPushMatrix();
  glRotatef(90.0f, 0.0f, 1.0f, 0.0f);

  gluCylinder(globalQuad.value(), radius, radius, height, 32, 1);

  glPushMatrix();
  glRotatef(180.0f, 1.0f, 0.0f, 0.0f);
  gluDisk(globalQuad.value(), 0, radius, 32, 1);
  glPopMatrix();

  glPushMatrix();
  glTranslatef(0.0f, 0.0f, height);
  gluDisk(globalQuad.value(), 0, radius, 32, 1);
  glPopMatrix();

  glPopMatrix();
}
