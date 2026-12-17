#include "camera.h"
#include "config.h"
#include "keyboard.h"
#include "mouse.h"
#include "paintings.h"
#include "utils.h"
#include <GL/freeglut.h>
#include <algorithm>
#include <iostream>

static void menuStatus(int status, int, int) {
  if (status == GLUT_MENU_IN_USE) {
    clearInputState();
  }
}

static void display() {
  switch (currentQuestionID) {
  case HIERARCHICAL_MODEL_QUESTION_ID:
    hierarchicalModelPaint(modelviewMatrices[currentQuestionID]);
    break;
  case PARTICLE_SYSTEM_QUESTION_ID:
    particleSystemPaint(modelviewMatrices[currentQuestionID]);
    break;
  default:
    std::cerr << "Invalid question ID for display.\n";
    break;
  }
  glutSwapBuffers();
}

static void applyWindToParticleAxisOnToggleOff(
    double position, double &velocity, double windVelocity) {
  if (velocity == 0.0 &&
      ((position >= PARTICLE_COLLISION_BOUND && windVelocity > 0.0) ||
          (position <= -PARTICLE_COLLISION_BOUND && windVelocity < 0.0))) {
    return;
  }
  velocity = std::clamp(velocity + windVelocity, -MAXIMUM_PARTICLE_AXIS_SPEED,
      MAXIMUM_PARTICLE_AXIS_SPEED);
}

static void menuHandler(int menuOption) {
  switch (menuOption) {
  case HIERARCHICAL_MODEL_MENU_OPTION: {
    currentQuestionID = HIERARCHICAL_MODEL_QUESTION_ID;
    glutSetMenu(rightClickMenuIDs[currentQuestionID]);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
    glutSetWindowTitle("Hierarchical Model");
    glutPostRedisplay();
    break;
  }
  case PARTICLE_SYSTEM_MENU_OPTION: {
    currentQuestionID = PARTICLE_SYSTEM_QUESTION_ID;
    glutSetMenu(rightClickMenuIDs[currentQuestionID]);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
    glutSetWindowTitle("Particle System");
    glutPostRedisplay();
    break;
  }
  case RESET_CAMERA_MENU_OPTION:
    resetCurrentCamera();
    glutPostRedisplay();
    break;
  case TOGGLE_COLLISION_ENERGY_LOSSES_MENU_OPTION:
    collisionLossesEnabled = !collisionLossesEnabled;
    glutPostRedisplay();
    break;
  case TOGGLE_WIND_MENU_OPTION:
    if (windEnabled) {
      for (Particle &particle : particles) {
        applyWindToParticleAxisOnToggleOff(
            particle.x, particle.velocityX, WIND_VELOCITY_X);
        applyWindToParticleAxisOnToggleOff(
            particle.y, particle.velocityY, WIND_VELOCITY_Y);
        applyWindToParticleAxisOnToggleOff(
            particle.z, particle.velocityZ, WIND_VELOCITY_Z);
      }
    }
    windEnabled = !windEnabled;
    glutPostRedisplay();
    break;
  case RESET_MODEL_MENU_OPTION:
    currentBodyRotation = 0.0;
    currentFrontLegRotation = 0.0;
    currentNeckRotation = 0.0;
    targetBodyRotation = 0.0;
    targetFrontLegRotation = 0.0;
    targetNeckRotation = 0.0;
    currentBodyRotationIncrement = 0.0;
    currentFrontLegRotationIncrement = 0.0;
    currentNeckRotationIncrement = 0.0;
    glutPostRedisplay();
    break;
  case CLEAR_ALL_PARTICLES_MENU_OPTION:
    particles.clear();
    glutPostRedisplay();
    break;
  case FRONT_LEG_UP_MENU_OPTION:
    if (targetFrontLegRotation < MAX_THIGH_ANGLE) {
      targetFrontLegRotation = std::min(
          targetFrontLegRotation + THIGH_ANGLE_INCREMENT, MAX_THIGH_ANGLE);
      currentFrontLegRotationIncrement =
          (targetFrontLegRotation - currentFrontLegRotation) /
          TICKS_PER_ANIMATION;
    }
    glutPostRedisplay();
    break;
  case FRONT_LEG_DOWN_MENU_OPTION:
    if (targetFrontLegRotation > MIN_THIGH_ANGLE) {
      targetFrontLegRotation = std::max(
          targetFrontLegRotation - THIGH_ANGLE_INCREMENT, MIN_THIGH_ANGLE);
      currentFrontLegRotationIncrement =
          (targetFrontLegRotation - currentFrontLegRotation) /
          TICKS_PER_ANIMATION;
    }
    glutPostRedisplay();
    break;
  case STAND_UP_MENU_OPTION:
    if (targetBodyRotation < MAX_TORSO_ANGLE) {
      targetBodyRotation =
          std::min(targetBodyRotation + TORSO_ANGLE_INCREMENT, MAX_TORSO_ANGLE);
      currentBodyRotationIncrement =
          (targetBodyRotation - currentBodyRotation) / TICKS_PER_ANIMATION;
    }
    glutPostRedisplay();
    break;
  case SIT_DOWN_MENU_OPTION:
    if (targetBodyRotation > MIN_TORSO_ANGLE) {
      targetBodyRotation =
          std::max(targetBodyRotation - TORSO_ANGLE_INCREMENT, MIN_TORSO_ANGLE);
      currentBodyRotationIncrement =
          (targetBodyRotation - currentBodyRotation) / TICKS_PER_ANIMATION;
    }
    glutPostRedisplay();
    break;
  case LOOK_UP_MENU_OPTION:
    if (targetNeckRotation < MAX_NECK_ANGLE) {
      targetNeckRotation =
          std::min(targetNeckRotation + NECK_ANGLE_INCREMENT, MAX_NECK_ANGLE);
      currentNeckRotationIncrement =
          (targetNeckRotation - currentNeckRotation) / TICKS_PER_ANIMATION;
    }
    glutPostRedisplay();
    break;
  case LOOK_DOWN_MENU_OPTION:
    if (targetNeckRotation > MIN_NECK_ANGLE) {
      targetNeckRotation =
          std::max(targetNeckRotation - NECK_ANGLE_INCREMENT, MIN_NECK_ANGLE);
      currentNeckRotationIncrement =
          (targetNeckRotation - currentNeckRotation) / TICKS_PER_ANIMATION;
    }
    glutPostRedisplay();
    break;
  case PRINT_TOOLTIP_TO_CONSOLE_MENU_OPTION:
    std::cout << "Click one of the first 2 menu options to change the question "
                 "solution shown. The data of the other questions will be "
                 "saved.\n";
    std::cout << "Click \"Reset Camera\" to bring the camera to the default "
                 "position.\n";
    std::cout << "Click \"Toggle Collision Energy Losses\" to make the "
                 "particles lose speed on every collision.\n";
    std::cout << "Click \"Toggle Wind\" to enable or disable a constant wind "
                 "acting upon the particles.\n";
    std::cout << "Click \"Front Leg Up\" to lift the front leg up, while a "
                 "maximum angle applies.\n";
    std::cout << "Click \"Front Leg Down\" to lower the front leg down, while "
                 "a minimum allowed angle applies.\n";
    std::cout << "Click \"Stand Up\" to make the model stand up, while a "
                 "maximum allowed angle applies.\n";
    std::cout << "Click \"Sit Down\" to make the model sit down, while a "
                 "minimum allowed angle applies.\n";
    std::cout << "Click \"Look Up\" to make the model look up up to a maximum "
                 "allowed angle.\n";
    std::cout << "Click \"Look Down\" to make the model look down, while a "
                 "minimum allowed angle applies.\n";
    std::cout << "Click \"Clear All Particles\" to make all currently "
                 "displayed particles disappear.\n";
    std::cout << "Hold SHIFT and use the mouse or the arrow keys to move the "
                 "objects left/right/top/bottom.\n";
    std::cout << "Hold SHIFT+Z and use the up/down arrow keys or move the "
                 "mouse vertically, or hold SHIFT and use the mouse wheel to "
                 "move the objects on the Z-axis.\n";
    std::cout << "Hold CTRL and use the mouse or the arrow keys to rotate the "
                 "objects around the X and Y axes.\n";
    std::cout << "Hold CTRL+Z and use the arrow keys or move the mouse "
                 "circularly, or hold CTRL and use the mouse wheel to rotate "
                 "the objects around the Z-axis.\n";
    std::cout << "The title of the window changes to reflect the currently "
                 "viewed question.\n"
              << std::flush;
    break;
  default:
    std::cerr << "Invalid menu option selected.\n";
    break;
  }
}

// Create all right-click menus
static void createMenus() {
  int hierarchicalModelMenuID = glutCreateMenu(menuHandler);
  glutAddMenuEntry("Hierarchical Model", HIERARCHICAL_MODEL_MENU_OPTION);
  glutAddMenuEntry("Particle System", PARTICLE_SYSTEM_MENU_OPTION);
  glutAddMenuEntry("Front Leg Up", FRONT_LEG_UP_MENU_OPTION);
  glutAddMenuEntry("Front Leg Down", FRONT_LEG_DOWN_MENU_OPTION);
  glutAddMenuEntry("Stand Up", STAND_UP_MENU_OPTION);
  glutAddMenuEntry("Sit Down", SIT_DOWN_MENU_OPTION);
  glutAddMenuEntry("Look Up", LOOK_UP_MENU_OPTION);
  glutAddMenuEntry("Look Down", LOOK_DOWN_MENU_OPTION);
  glutAddMenuEntry("Reset Camera", RESET_CAMERA_MENU_OPTION);
  glutAddMenuEntry("Reset Model", RESET_MODEL_MENU_OPTION);
  glutAddMenuEntry(
      "Print Tooltip To Console", PRINT_TOOLTIP_TO_CONSOLE_MENU_OPTION);

  rightClickMenuIDs[HIERARCHICAL_MODEL_QUESTION_ID] = hierarchicalModelMenuID;

  int particleSystemMenuID = glutCreateMenu(menuHandler);
  glutAddMenuEntry("Hierarchical Model", HIERARCHICAL_MODEL_MENU_OPTION);
  glutAddMenuEntry("Particle System", PARTICLE_SYSTEM_MENU_OPTION);
  glutAddMenuEntry("Reset Camera", RESET_CAMERA_MENU_OPTION);
  glutAddMenuEntry("Toggle Collision Energy Losses",
      TOGGLE_COLLISION_ENERGY_LOSSES_MENU_OPTION);
  glutAddMenuEntry("Toggle Wind", TOGGLE_WIND_MENU_OPTION);
  glutAddMenuEntry("Clear All Particles", CLEAR_ALL_PARTICLES_MENU_OPTION);
  glutAddMenuEntry(
      "Print Tooltip To Console", PRINT_TOOLTIP_TO_CONSOLE_MENU_OPTION);

  rightClickMenuIDs[PARTICLE_SYSTEM_QUESTION_ID] = particleSystemMenuID;
}

int main(int argc, char **argv) {
  glutInit(&argc, argv);

  glutInitDisplayMode(GLUT_DOUBLE | GLUT_DEPTH | GLUT_MULTISAMPLE);
  // GLUT_MULTISAMPLE: Make lines smoother and points rounded
  // Defaults: GLUT_RGBA

  glutSetOption(GLUT_MULTISAMPLE, MSAA_SAMPLE_COUNT); // Request MSAA

  glutInitWindowSize(INITIAL_WINDOW_WIDTH, INITIAL_WINDOW_HEIGHT);
  glutCreateWindow("OpenGL Project 2 Remastered");

  glEnable(GL_MULTISAMPLE);
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  glClearColor(BACKGROUND_CLEAR_COLOR[0], BACKGROUND_CLEAR_COLOR[1],
      BACKGROUND_CLEAR_COLOR[2], BACKGROUND_CLEAR_COLOR[3]);
  glClearDepth(1.0); // Done by default already

  glEnable(GL_LIGHTING);
  glEnable(GL_LIGHT0);
  glEnable(GL_COLOR_MATERIAL);
  glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
  glLightfv(GL_LIGHT0, GL_POSITION, LIGHT_POSITION.data());
  glLightfv(GL_LIGHT0, GL_AMBIENT, LIGHT_AMBIENT_COLOR.data());
  glLightfv(GL_LIGHT0, GL_DIFFUSE, LIGHT_DIFFUSE_COLOR.data());

  glutDisplayFunc(display);
  glutReshapeFunc(windowResized);
  glutMouseFunc(mouse);
  glutMouseWheelFunc(mouseWheel);
  glutMotionFunc(motion);
  glutKeyboardFunc(keyboard);
  glutKeyboardUpFunc(keyboardUp);
  glutSpecialFunc(special);
  glutSpecialUpFunc(specialUp);
  glutMenuStatusFunc(menuStatus);
  createMenus();
  glutTimerFunc(PARTICLE_SPAWN_INTERVAL_MILLISECONDS, spawnParticleTimer,
      PARTICLE_SYSTEM_QUESTION_ID);

  windowResized(INITIAL_WINDOW_WIDTH, INITIAL_WINDOW_HEIGHT);

  initQuadric();

  glutCloseFunc([]() {
    if (globalQuad.has_value()) {
      gluDeleteQuadric(globalQuad.value());
      globalQuad.reset();
    }
  });

  menuHandler(INITIAL_PROJECT_QUESTION_ID);

  glutMainLoop();
  return 0;
}
