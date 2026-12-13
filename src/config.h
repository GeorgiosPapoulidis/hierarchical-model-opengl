#pragma once
#include <GL/freeglut.h>
#include <array>
#include <map>
#include <random>
#include <vector>

inline constexpr unsigned int HIERARCHICAL_MODEL_QUESTION_ID = 0;
inline constexpr unsigned int PARTICLE_SYSTEM_QUESTION_ID = 1;
inline constexpr unsigned int INITIAL_PROJECT_QUESTION_ID =
    HIERARCHICAL_MODEL_QUESTION_ID;
inline constexpr unsigned int allQuestionIDs[] = {
    HIERARCHICAL_MODEL_QUESTION_ID, PARTICLE_SYSTEM_QUESTION_ID};

inline constexpr unsigned int INITIAL_WINDOW_WIDTH = 1200;
inline constexpr unsigned int INITIAL_WINDOW_HEIGHT = 800;

inline constexpr bool DEFAULT_COLLISION_ENERGY_LOSSES = false;
inline constexpr bool DEFAULT_WIND = false;

inline constexpr unsigned int HIERARCHICAL_MODEL_MENU_OPTION_ID = 0;
inline constexpr unsigned int PARTICLE_SYSTEM_MENU_OPTION_ID = 1;
inline constexpr unsigned int TOGGLE_COLLISION_ENERGY_LOSSES_MENU_OPTION_ID = 3;
inline constexpr unsigned int TOGGLE_WIND_MENU_OPTION_ID = 4;
inline constexpr unsigned int RESET_MODEL_MENU_OPTION_ID = 5;
inline constexpr unsigned int RESET_CAMERA_MENU_OPTION_ID = 6;
inline constexpr unsigned int CLEAR_ALL_PARTICLES_MENU_OPTION_ID = 7;
inline constexpr unsigned int FRONT_LEG_UP_MENU_OPTION_ID = 8;
inline constexpr unsigned int FRONT_LEG_DOWN_MENU_OPTION_ID = 9;
inline constexpr unsigned int STAND_UP_MENU_OPTION_ID = 10;
inline constexpr unsigned int SIT_DOWN_MENU_OPTION_ID = 11;
inline constexpr unsigned int LOOK_UP_MENU_OPTION_ID = 12;
inline constexpr unsigned int LOOK_DOWN_MENU_OPTION_ID = 13;
inline constexpr unsigned int PRINT_TOOLTIP_TO_CONSOLE_MENU_OPTION_ID = 14;

inline constexpr double MAX_TORSO_ANGLE = 65.0;
inline constexpr double MIN_TORSO_ANGLE = 0.0;
inline constexpr double TORSO_ANGLE_INCREMENT = 15;
inline constexpr double MAX_NECK_ANGLE = 25.0;
inline constexpr double MIN_NECK_ANGLE = -25.0;
inline constexpr double NECK_ANGLE_INCREMENT = 15;
inline constexpr double MAX_THIGH_ANGLE = 25.0;
inline constexpr double MIN_THIGH_ANGLE = 0.0;
inline constexpr double THIGH_ANGLE_INCREMENT = 10;
inline constexpr double TICKS_PER_ANIMATION = 100;

inline constexpr double Y_LEVEL_OF_BODY = 100;
inline constexpr double TORSO_RADIUS = 100;
inline constexpr double TORSO_LENGTH = 350;
inline constexpr double THIGH_RADIUS = 30;
inline constexpr double THIGH_LENGTH = 130 + (double)TORSO_RADIUS / 2;
inline constexpr double SHIN_RADIUS = 20;
inline constexpr double SHIN_LENGTH = 100;
inline constexpr double FOOT_RADIUS = 10;
inline constexpr double FOOT_LENGTH = 80;
inline constexpr double NECK_RADIUS = 20;
inline constexpr double NECK_LENGTH = 180 + (double)NECK_RADIUS / 2;
inline constexpr double HEAD_RADIUS = 60;

extern double targetBodyRotation;
extern double targetNeckRotation;
extern double targetFrontLegRotation;
extern double currentBodyRotation;
extern double currentNeckRotation;
extern double currentFrontLegRotation;
extern double currentBodyRotationIncrement;
extern double currentNeckRotationIncrement;
extern double currentFrontLegRotationIncrement;

inline constexpr double X_AXIS_MOVEMENT_INCREMENT = 10;
inline constexpr double Y_AXIS_MOVEMENT_INCREMENT = 10;
inline constexpr double Z_AXIS_MOVEMENT_INCREMENT = 10;

inline constexpr double X_AXIS_ROTATION_INCREMENT = 10;
inline constexpr double Y_AXIS_ROTATION_INCREMENT = 10;
inline constexpr double Z_AXIS_ROTATION_INCREMENT = 10;

inline constexpr double MOUSE_DRAG_SENSITIVITY = 5;

inline constexpr double MINIMUM_PARTICLE_SPEED = 1;
inline constexpr double MAXIMUM_PARTICLE_SPEED = 10;

extern std::map<int, std::array<GLdouble, 16>> modelviewMatricesMap;
extern std::map<int, std::array<GLdouble, 16>> modelviewOldMatricesMap;

extern std::mt19937 globalRNG;
extern std::uniform_real_distribution<float> positionDistribution;
extern std::uniform_real_distribution<float> colorDistribution;
extern std::uniform_real_distribution<float> speedDistribution;

extern std::map<int, int> rightClickMenuIDsMap;

extern int currentQuestionID;

extern bool leftButtonHeldDown;
extern bool zButtonHeldDown;
extern int keyboardModifiers;

extern bool collisionLossesEnabled;
extern bool windEnabled;

extern int previousMouseWindowX;
extern int previousMouseWindowY;

inline constexpr GLfloat lightBrown1[3] = {0.87f, 0.72f, 0.53f};
inline constexpr GLfloat lightBrown2[3] = {0.78f, 0.65f, 0.47f};
inline constexpr GLfloat lightBrown3[3] = {0.70f, 0.58f, 0.41f};
inline constexpr GLfloat lightBrown4[3] = {0.62f, 0.52f, 0.36f};

extern GLUquadric *globalQuad;

struct Particle {
  float x, y, z;
  float velocityX, velocityY, velocityZ;
  GLfloat color[3];
};
extern std::vector<Particle> particles;

// clang-format off
inline constexpr std::array<GLfloat, 16> identityMatrixGLfloat = {
	1.0, 0.0, 0.0, 0.0,
	0.0, 1.0, 0.0, 0.0,
	0.0, 0.0, 1.0, 0.0,
	0.0, 0.0, 0.0, 1.0
};;

inline constexpr std::array<GLdouble, 16> identityMatrixGLdouble = {
	1.0, 0.0, 0.0, 0.0,
	0.0, 1.0, 0.0, 0.0,
	0.0, 0.0, 1.0, 0.0,
	0.0, 0.0, 0.0, 1.0
};
// clang-format on
