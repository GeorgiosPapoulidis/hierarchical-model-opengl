#include "utils.h"
#include "config.h"
#include <GL/freeglut.h>
#include <algorithm>
#include <iostream>
#include <optional>
#include <random>
#include <vector>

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

void initQuadric() {
  if (globalQuad.has_value()) {
    gluDeleteQuadric(globalQuad.value());
    globalQuad.reset();
  }

  GLUquadric *quad = gluNewQuadric();
  if (quad == nullptr) {
    std::cerr << "Failed to create GLU quadric.\n";
    globalQuad = std::nullopt;
    return;
  }
  gluQuadricDrawStyle(quad, GLU_FILL);
  gluQuadricNormals(quad, GLU_SMOOTH);
  globalQuad = quad;
}

bool spawnParticleForQuestion(QuestionID particleQuestionID) {
  if (currentQuestionID != particleQuestionID ||
      particles.size() >= MAX_PARTICLES) {
    return false;
  }

  Particle p;

  p.x = positionDoubleDistribution(globalRNG);
  p.y = positionDoubleDistribution(globalRNG);
  p.z = positionDoubleDistribution(globalRNG);

  double speedX = speedDoubleDistribution(globalRNG);
  double speedY = speedDoubleDistribution(globalRNG);
  double speedZ = speedDoubleDistribution(globalRNG);

  p.velocityX =
      (globalNormalizedFloatDistribution(globalRNG) > 0.5f) ? speedX : -speedX;
  p.velocityY =
      (globalNormalizedFloatDistribution(globalRNG) > 0.5f) ? speedY : -speedY;
  p.velocityZ =
      (globalNormalizedFloatDistribution(globalRNG) > 0.5f) ? speedZ : -speedZ;

  p.color[0] = globalNormalizedFloatDistribution(globalRNG);
  p.color[1] = globalNormalizedFloatDistribution(globalRNG);
  p.color[2] = globalNormalizedFloatDistribution(globalRNG);

  particles.push_back(p);
  return true;
}

void spawnParticleTimer(int questionID) {
  switch (questionID) {
  case HIERARCHICAL_MODEL_QUESTION_ID:
  case PARTICLE_SYSTEM_QUESTION_ID:
    break;
  default:
    std::cerr << "Invalid question ID for particle timer.\n";
    return;
  }

  if (spawnParticleForQuestion(static_cast<QuestionID>(questionID))) {
    glutPostRedisplay();
  }

  // The timer keeps re-arming periodically in the background,
  // but it only spawns particles when the active question ID matches
  glutTimerFunc(
      PARTICLE_SPAWN_INTERVAL_MILLISECONDS, spawnParticleTimer, questionID);
}

void applyWindToParticleAxisOnToggleOff(
    double position, double &velocity, double windVelocity) {
  if (velocity == 0.0 &&
      ((position >= PARTICLE_COLLISION_BOUND && windVelocity > 0.0) ||
          (position <= -PARTICLE_COLLISION_BOUND && windVelocity < 0.0))) {
    return;
  }
  velocity = std::clamp(velocity + windVelocity, -MAXIMUM_PARTICLE_AXIS_SPEED,
      MAXIMUM_PARTICLE_AXIS_SPEED);
}
