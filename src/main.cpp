#include "camera.h"
#include "config.h"
#include "keyboard.h"

#include "mouse.h"
#include "paintings.h"
#include "utils.h"
#include <GL/freeglut.h>
#include <iostream>

void spawnParticleTimer(int value) {
  if (currentQuestionID == PARTICLE_SYSTEM_QUESTION_ID &&
      particles.size() < 10) {
    Particle p;

    p.x = positionDistribution(globalRNG);
    p.y = positionDistribution(globalRNG);
    p.z = positionDistribution(globalRNG);

    float speedX = speedDistribution(globalRNG);
    float speedY = speedDistribution(globalRNG);
    float speedZ = speedDistribution(globalRNG);

    p.velocityX = (colorDistribution(globalRNG) > 0.5f) ? speedX : -speedX;
    p.velocityY = (colorDistribution(globalRNG) > 0.5f) ? speedY : -speedY;
    p.velocityZ = (colorDistribution(globalRNG) > 0.5f) ? speedZ : -speedZ;

    p.color[0] = colorDistribution(globalRNG);
    p.color[1] = colorDistribution(globalRNG);
    p.color[2] = colorDistribution(globalRNG);

    particles.push_back(p);

    glutPostRedisplay();
  }

  // Ο timer συνεχίζει να "κουρδίζεται" κάθε 3 δεύτερα στο παρασκήνιο,
  // αλλά θα γεννάει σωματίδια μόνο αν το ID είναι το σωστό
  glutTimerFunc(3000, spawnParticleTimer, 0);
}

void cleanup() {
  if (globalQuad != nullptr) {
    gluDeleteQuadric(globalQuad);
    globalQuad = nullptr;
  }
}

void display() {
  switch (currentQuestionID) {
  case HIERARCHICAL_MODEL_QUESTION_ID:
    hierarchicalModelPaint();
    break;
  case PARTICLE_SYSTEM_QUESTION_ID:
    particleSystemPaint();
    break;
  default:
    // printTextBox("Option selected is
    // invalid",0,INITIAL_WINDOW_WIDTH,0,INITIAL_WINDOW_HEIGHT,0,HORIZONTAL_TEXT_BOX_MARGIN,VERTICAL_TEXT_BOX_MARGIN,DEFAULT_FONT_SIZE,DEFAULT_TEXT_RED_CHANNEL_VALUE,DEFAULT_TEXT_GREEN_CHANNEL_VALUE,DEFAULT_TEXT_ALPHA_CHANNEL_VALUE);
    std::cout << "Option selected is invalid" << std::endl;
    // optional: handle unexpected values
    break;
  }
  glutSwapBuffers();
}

void menuHandler(int menuOption) {
  switch (menuOption) {
  case HIERARCHICAL_MODEL_MENU_OPTION_ID: {
    currentQuestionID = HIERARCHICAL_MODEL_QUESTION_ID;
    glutSetMenu(rightClickMenuIDsMap[currentQuestionID]);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
    std::string title = "Ιεραρχικό Μοντέλο";
    glutSetWindowTitle(title.c_str());
    break;
  }
  case PARTICLE_SYSTEM_MENU_OPTION_ID: {
    currentQuestionID = PARTICLE_SYSTEM_QUESTION_ID;
    glutSetMenu(rightClickMenuIDsMap[currentQuestionID]);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
    std::string title = "Σύστημα Σωματιδίων";
    glutSetWindowTitle(title.c_str());
    break;
  }
  case RESET_CAMERA_MENU_OPTION_ID:
    modelviewMatricesMap[currentQuestionID] = identityMatrixGLdouble;
    modelviewOldMatricesMap[currentQuestionID] = identityMatrixGLdouble;
    break;
  case TOGGLE_COLLISION_ENERGY_LOSSES_MENU_OPTION_ID:
    collisionLossesEnabled = !collisionLossesEnabled;
    break;
  case TOGGLE_WIND_MENU_OPTION_ID:
    windEnabled = !windEnabled;
    break;
  case RESET_MODEL_MENU_OPTION_ID:
    currentBodyRotation = 0;
    currentFrontLegRotation = 0;
    currentNeckRotation = 0;
    targetBodyRotation = 0;
    targetFrontLegRotation = 0;
    targetNeckRotation = 0;
    break;
  case CLEAR_ALL_PARTICLES_MENU_OPTION_ID:
    particles.clear();
    break;
  case FRONT_LEG_UP_MENU_OPTION_ID:
    if (targetFrontLegRotation < MAX_THIGH_ANGLE) {
      targetFrontLegRotation = std::min(
          targetFrontLegRotation + THIGH_ANGLE_INCREMENT, MAX_THIGH_ANGLE);
      currentFrontLegRotationIncrement =
          (double)(targetFrontLegRotation - currentFrontLegRotation) /
          TICKS_PER_ANIMATION;
    }
    break;
  case FRONT_LEG_DOWN_MENU_OPTION_ID:
    if (targetFrontLegRotation > MIN_THIGH_ANGLE) {
      targetFrontLegRotation = std::max(
          targetFrontLegRotation - THIGH_ANGLE_INCREMENT, MIN_THIGH_ANGLE);
      currentFrontLegRotationIncrement =
          (double)(targetFrontLegRotation - currentFrontLegRotation) /
          TICKS_PER_ANIMATION;
    }
    break;
  case STAND_UP_MENU_OPTION_ID:
    if (targetBodyRotation < MAX_TORSO_ANGLE) {
      targetBodyRotation =
          std::min(targetBodyRotation + TORSO_ANGLE_INCREMENT, MAX_TORSO_ANGLE);
      currentBodyRotationIncrement =
          (double)(targetBodyRotation - currentBodyRotation) /
          TICKS_PER_ANIMATION;
    }
    break;
  case SIT_DOWN_MENU_OPTION_ID:
    if (targetBodyRotation > MIN_TORSO_ANGLE) {
      targetBodyRotation =
          std::max(targetBodyRotation - TORSO_ANGLE_INCREMENT, MIN_TORSO_ANGLE);
      currentBodyRotationIncrement =
          (double)(targetBodyRotation - currentBodyRotation) /
          TICKS_PER_ANIMATION;
    }
    break;
  case LOOK_UP_MENU_OPTION_ID:
    if (targetNeckRotation < MAX_NECK_ANGLE) {
      targetNeckRotation =
          std::min(targetNeckRotation + NECK_ANGLE_INCREMENT, MAX_NECK_ANGLE);
      currentNeckRotationIncrement =
          (double)(targetNeckRotation - currentNeckRotation) /
          TICKS_PER_ANIMATION;
    };
    break;
  case LOOK_DOWN_MENU_OPTION_ID:
    if (targetNeckRotation > MIN_NECK_ANGLE) {
      targetNeckRotation =
          std::max(targetNeckRotation - NECK_ANGLE_INCREMENT, MIN_NECK_ANGLE);
      currentNeckRotationIncrement =
          (double)(targetNeckRotation - currentNeckRotation) /
          TICKS_PER_ANIMATION;
    }
    break;
  case PRINT_TOOLTIP_TO_CONSOLE_MENU_OPTION_ID:
    std::cout << "Click one of the first 2 menu options to change the question "
                 "solution shown. The data of the other questions will be saved"
              << std::endl;
    std::cout
        << "Click \"Reset Camera\" to bring the camera to the default position"
        << std::endl;
    std::cout << "Click \"Toggle Collision Energy Losses\" to make the "
                 "particles lose speed on every collision"
              << std::endl;
    std::cout << "Click \"Toggle Wind\" to enable or disable a constant wind "
                 "acting upon the particles"
              << std::endl;
    std::cout << "Click \"Front Leg Up\" to lift the front leg up, while a "
                 "maximum angle applies"
              << std::endl;
    std::cout << "Click \"Front Leg Down\" to lower the front leg down, while "
                 "a minimum allowed angle applies"
              << std::endl;
    std::cout << "Click \"Stand Up\" to make the model stand up, while a "
                 "maximum allowed angle applies"
              << std::endl;
    std::cout << "Click \"Sit Down\" to make the model sit down, while a "
                 "minimum allowed angle applies"
              << std::endl;
    std::cout << "Click \"Look Up\" to make the model look up up to a maximum "
                 "allowed angle"
              << std::endl;
    std::cout << "Click \"Look Down\" to make the model look down up, while a "
                 "minimum allowed angle applies"
              << std::endl;
    std::cout << "Click \"Clear All Particles\" to all currently displayed "
                 "particles disappear"
              << std::endl;
    break;
  }
  glutPostRedisplay();
}

// Create all right-click menus and attach the default one
void createMenus() {
  int hierarchicalModelMenuID = glutCreateMenu(menuHandler);
  glutAddMenuEntry("Hierarchical Model", HIERARCHICAL_MODEL_MENU_OPTION_ID);
  glutAddMenuEntry("Particle System", PARTICLE_SYSTEM_MENU_OPTION_ID);
  glutAddMenuEntry("Front Leg Up", FRONT_LEG_UP_MENU_OPTION_ID);
  glutAddMenuEntry("Front Leg Down", FRONT_LEG_DOWN_MENU_OPTION_ID);
  glutAddMenuEntry("Stand Up", STAND_UP_MENU_OPTION_ID);
  glutAddMenuEntry("Sit Down", SIT_DOWN_MENU_OPTION_ID);
  glutAddMenuEntry("Look Up", LOOK_UP_MENU_OPTION_ID);
  glutAddMenuEntry("Look Down", LOOK_DOWN_MENU_OPTION_ID);
  glutAddMenuEntry("Reset Camera", RESET_CAMERA_MENU_OPTION_ID);
  glutAddMenuEntry("Reset Model", RESET_MODEL_MENU_OPTION_ID);
  glutAddMenuEntry("Print Toolip", PRINT_TOOLTIP_TO_CONSOLE_MENU_OPTION_ID);

  rightClickMenuIDsMap[HIERARCHICAL_MODEL_QUESTION_ID] =
      hierarchicalModelMenuID;

  int particleSystemMenuID = glutCreateMenu(menuHandler);
  glutAddMenuEntry("Hierarchical Model", HIERARCHICAL_MODEL_MENU_OPTION_ID);
  glutAddMenuEntry("Particle System", PARTICLE_SYSTEM_MENU_OPTION_ID);
  glutAddMenuEntry("Reset Camera", RESET_CAMERA_MENU_OPTION_ID);
  glutAddMenuEntry("Toggle Collision Energy Losses",
      TOGGLE_COLLISION_ENERGY_LOSSES_MENU_OPTION_ID);
  glutAddMenuEntry("Toggle Wind", TOGGLE_WIND_MENU_OPTION_ID);
  glutAddMenuEntry("Clear All Particles", CLEAR_ALL_PARTICLES_MENU_OPTION_ID);
  glutAddMenuEntry("Print Toolip", PRINT_TOOLTIP_TO_CONSOLE_MENU_OPTION_ID);

  rightClickMenuIDsMap[PARTICLE_SYSTEM_QUESTION_ID] = particleSystemMenuID;

  glutSetMenu(rightClickMenuIDsMap[currentQuestionID]);
  glutAttachMenu(GLUT_RIGHT_BUTTON);
}

void initQuadric() {
  globalQuad = gluNewQuadric();

  gluQuadricDrawStyle(globalQuad, GLU_FILL);
  gluQuadricNormals(globalQuad, GLU_SMOOTH);
}

int main(int argc, char **argv) {
  glutInit(&argc, argv);

  glutInitDisplayMode(GLUT_DOUBLE | GLUT_DEPTH | GLUT_MULTISAMPLE);
  // GLUT_MULTISAMPLE: Make lines smoother and points rounded
  // Defaults: GLUT_RGBA

  glutSetOption(GLUT_MULTISAMPLE, 8); // Request 8x MSAA

  glutInitWindowSize(INITIAL_WINDOW_WIDTH, INITIAL_WINDOW_HEIGHT);
  glutCreateWindow("OpenGL Project 2 Remastered");

  glutReshapeFunc(windowResized);

  glEnable(GL_MULTISAMPLE);
  glEnable(GL_DEPTH_TEST);

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
  glClearDepth(1.0f); // Done by default already

  glEnable(GL_LIGHTING);
  glEnable(GL_LIGHT0);
  glEnable(GL_COLOR_MATERIAL);
  glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
  GLfloat lightPos[] = {0.0f, INITIAL_WINDOW_HEIGHT, 0.0f, 1.0f};
  glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
  GLfloat ambient[] = {0.3f, 0.3f, 0.3f, 1.0f};
  GLfloat diffuse[] = {1.0f, 1.0f, 1.0f, 1.0f};
  glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
  glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);

  glutDisplayFunc(display);
  glutMouseFunc(mouse);
  glutMouseWheelFunc(mouseWheel);
  glutMotionFunc(motion);
  glutKeyboardFunc(keyboard);
  glutKeyboardUpFunc(keyboardUp);
  glutSpecialFunc(special);
  glutSpecialUpFunc(specialUp);
  createMenus();
  glutTimerFunc(3000, spawnParticleTimer, 0);

  windowResized(INITIAL_WINDOW_WIDTH, INITIAL_WINDOW_HEIGHT);

  initModelviewMatrices();
  initQuadric();

  glutCloseFunc(cleanup);

  glutMainLoop();
  return 0;
}
