#pragma once
#include <GL/freeglut.h>
#include <array>
#include <cstddef>
#include <optional>
#include <random>
#include <vector>

enum QuestionID : int {
  HIERARCHICAL_MODEL_QUESTION_ID = 0,
  PARTICLE_SYSTEM_QUESTION_ID,
  QUESTION_ID_COUNT
};
inline constexpr QuestionID INITIAL_PROJECT_QUESTION_ID =
    HIERARCHICAL_MODEL_QUESTION_ID;
static_assert(INITIAL_PROJECT_QUESTION_ID >= 0 &&
                  INITIAL_PROJECT_QUESTION_ID < QUESTION_ID_COUNT,
    "Initial project question ID must be a valid QuestionID.");

enum MenuOption : int {
  HIERARCHICAL_MODEL_MENU_OPTION = HIERARCHICAL_MODEL_QUESTION_ID,
  PARTICLE_SYSTEM_MENU_OPTION = PARTICLE_SYSTEM_QUESTION_ID,
  TOGGLE_COLLISION_ENERGY_LOSSES_MENU_OPTION = QUESTION_ID_COUNT,
  TOGGLE_WIND_MENU_OPTION,
  RESET_MODEL_MENU_OPTION,
  RESET_CAMERA_MENU_OPTION,
  CLEAR_ALL_PARTICLES_MENU_OPTION,
  FRONT_LEG_UP_MENU_OPTION,
  FRONT_LEG_DOWN_MENU_OPTION,
  STAND_UP_MENU_OPTION,
  SIT_DOWN_MENU_OPTION,
  LOOK_UP_MENU_OPTION,
  LOOK_DOWN_MENU_OPTION,
  PRINT_TOOLTIP_TO_CONSOLE_MENU_OPTION
};

inline constexpr int INITIAL_WINDOW_WIDTH = 1200;
inline constexpr int INITIAL_WINDOW_HEIGHT = 800;
static_assert(INITIAL_WINDOW_WIDTH > 0 && INITIAL_WINDOW_HEIGHT > 0,
    "Initial window dimensions must be > 0.");
inline constexpr int MSAA_SAMPLE_COUNT = 8;
static_assert(MSAA_SAMPLE_COUNT >= 0, "MSAA sample count cannot be negative.");

inline constexpr bool DEFAULT_COLLISION_ENERGY_LOSSES = false;
inline constexpr bool DEFAULT_WIND = false;

inline constexpr double MAX_TORSO_ANGLE = 65.0;
inline constexpr double MIN_TORSO_ANGLE = 0.0;
inline constexpr double TORSO_ANGLE_INCREMENT = 15.0;
inline constexpr double MAX_NECK_ANGLE = 25.0;
inline constexpr double MIN_NECK_ANGLE = -25.0;
inline constexpr double NECK_ANGLE_INCREMENT = 15.0;
inline constexpr double MAX_THIGH_ANGLE = 50.0;
inline constexpr double MIN_THIGH_ANGLE = 0.0;
inline constexpr double THIGH_ANGLE_INCREMENT = 20.0;
inline constexpr double MAX_FRONT_SHIN_ANGLE = 50.0;
inline constexpr double MIN_FRONT_SHIN_ANGLE = 0.0;
inline constexpr double FRONT_SHIN_ANGLE_INCREMENT = 20.0;
inline constexpr double MAX_FRONT_FOOT_ANGLE = 37.5;
inline constexpr double MIN_FRONT_FOOT_ANGLE = 0.0;
inline constexpr double FRONT_FOOT_ANGLE_INCREMENT = 15.0;
inline constexpr double TAIL_DOWNWARD_ANGLE_DEGREES = 25.0;
inline constexpr double TICKS_PER_ANIMATION = 100.0;
static_assert(
    MAX_TORSO_ANGLE >= MIN_TORSO_ANGLE && MAX_NECK_ANGLE >= MIN_NECK_ANGLE &&
        MAX_THIGH_ANGLE >= MIN_THIGH_ANGLE &&
        MAX_FRONT_SHIN_ANGLE >= MIN_FRONT_SHIN_ANGLE &&
        MAX_FRONT_FOOT_ANGLE >= MIN_FRONT_FOOT_ANGLE &&
        TORSO_ANGLE_INCREMENT > 0.0 && NECK_ANGLE_INCREMENT > 0.0 &&
        THIGH_ANGLE_INCREMENT > 0.0 && FRONT_SHIN_ANGLE_INCREMENT > 0.0 &&
        FRONT_FOOT_ANGLE_INCREMENT > 0.0 &&
        TAIL_DOWNWARD_ANGLE_DEGREES >= 0.0 &&
        TAIL_DOWNWARD_ANGLE_DEGREES < 90.0 && TICKS_PER_ANIMATION > 0.0,
    "Model angle bounds, increments, and animation ticks must be valid.");
static_assert(
    (MAX_FRONT_SHIN_ANGLE - MIN_FRONT_SHIN_ANGLE) * THIGH_ANGLE_INCREMENT ==
        (MAX_THIGH_ANGLE - MIN_THIGH_ANGLE) * FRONT_SHIN_ANGLE_INCREMENT,
    "Front shin max angle and increment must stay proportional to thigh.");
static_assert(
    (MAX_FRONT_FOOT_ANGLE - MIN_FRONT_FOOT_ANGLE) * THIGH_ANGLE_INCREMENT ==
        (MAX_THIGH_ANGLE - MIN_THIGH_ANGLE) * FRONT_FOOT_ANGLE_INCREMENT,
    "Front foot max angle and increment must stay proportional to thigh.");

inline constexpr double Y_LEVEL_OF_BODY = 100.0;
inline constexpr double TORSO_RADIUS = 100.0;
inline constexpr double TORSO_LENGTH = 350.0;
inline constexpr double THIGH_RADIUS = 30.0;
inline constexpr double THIGH_LENGTH = 130.0 + TORSO_RADIUS / 2.0;
inline constexpr double SHIN_RADIUS = 20.0;
inline constexpr double SHIN_LENGTH = 100.0;
inline constexpr double FOOT_RADIUS = 10.0;
inline constexpr double FOOT_LENGTH = 80.0;
inline constexpr double NECK_RADIUS = 20.0;
inline constexpr double NECK_LENGTH = 180.0 + NECK_RADIUS / 2.0;
inline constexpr double HEAD_RADIUS = 60.0;
inline constexpr double TAIL_RADIUS = 15.0;
inline constexpr double TAIL_LENGTH = 150.0 + TAIL_RADIUS / 2.0;
static_assert(TORSO_RADIUS > 0.0 && TORSO_LENGTH > 0.0 && THIGH_RADIUS > 0.0 &&
                  THIGH_LENGTH > 0.0 && SHIN_RADIUS > 0.0 &&
                  SHIN_LENGTH > 0.0 && FOOT_RADIUS > 0.0 && FOOT_LENGTH > 0.0 &&
                  NECK_RADIUS > 0.0 && NECK_LENGTH > 0.0 && HEAD_RADIUS > 0.0 &&
                  TAIL_RADIUS > 0.0 && TAIL_LENGTH > 0.0,
    "All model dimensions must be > 0.");

inline constexpr double X_AXIS_MOVEMENT_INCREMENT = 10.0;
inline constexpr double Y_AXIS_MOVEMENT_INCREMENT = 10.0;
inline constexpr double Z_AXIS_MOVEMENT_INCREMENT = 10.0;

inline constexpr double X_AXIS_ROTATION_INCREMENT_DEGREES = 10.0;
inline constexpr double Y_AXIS_ROTATION_INCREMENT_DEGREES = 10.0;
inline constexpr double Z_AXIS_ROTATION_INCREMENT_DEGREES = 10.0;
static_assert(X_AXIS_MOVEMENT_INCREMENT > 0.0 &&
                  Y_AXIS_MOVEMENT_INCREMENT > 0.0 &&
                  Z_AXIS_MOVEMENT_INCREMENT > 0.0 &&
                  X_AXIS_ROTATION_INCREMENT_DEGREES > 0.0 &&
                  Y_AXIS_ROTATION_INCREMENT_DEGREES > 0.0 &&
                  Z_AXIS_ROTATION_INCREMENT_DEGREES > 0.0,
    "All axis movement and rotation increments must be > 0.");

inline constexpr double MOUSE_DRAG_SENSITIVITY = 5.0;
static_assert(
    MOUSE_DRAG_SENSITIVITY > 0.0, "Mouse drag sensitivity must be > 0.");
inline constexpr double MOUSE_CIRCULAR_ROTATION_MINIMUM_RADIUS_SQUARED = 1.0;
static_assert(MOUSE_CIRCULAR_ROTATION_MINIMUM_RADIUS_SQUARED > 0.0,
    "Circular rotation minimum radius squared must be > 0.");

inline constexpr double MINIMUM_PARTICLE_SPEED = 1.0;
inline constexpr double MAXIMUM_PARTICLE_SPEED = 10.0;
static_assert(MINIMUM_PARTICLE_SPEED > 0.0 &&
                  MAXIMUM_PARTICLE_SPEED >= MINIMUM_PARTICLE_SPEED,
    "Particle speed bounds must be positive and ordered.");
inline constexpr std::size_t MAX_PARTICLES = 10;
static_assert(MAX_PARTICLES > 0, "Maximum particle count must be > 0.");
inline constexpr unsigned int PARTICLE_SPAWN_INTERVAL_MILLISECONDS = 3000;
static_assert(PARTICLE_SPAWN_INTERVAL_MILLISECONDS > 0,
    "Particle spawn interval must be > 0.");
inline constexpr double PARTICLE_SPAWN_BOX_HALF_EXTENT = 250.0;
static_assert(PARTICLE_SPAWN_BOX_HALF_EXTENT > 0.0,
    "Particle spawn box half-extent must be > 0.");
inline constexpr double PARTICLE_RADIUS = 3.0;
static_assert(
    PARTICLE_RADIUS > 0.0 && PARTICLE_RADIUS < PARTICLE_SPAWN_BOX_HALF_EXTENT,
    "Particle radius must be in (0, PARTICLE_SPAWN_BOX_HALF_EXTENT).");
inline constexpr double PARTICLE_COLLISION_BOUND =
    PARTICLE_SPAWN_BOX_HALF_EXTENT - PARTICLE_RADIUS;
inline constexpr double MAXIMUM_PARTICLE_AXIS_SPEED = 50.0;
static_assert(MAXIMUM_PARTICLE_AXIS_SPEED >= MAXIMUM_PARTICLE_SPEED &&
                  MAXIMUM_PARTICLE_AXIS_SPEED <= PARTICLE_COLLISION_BOUND,
    "Maximum particle axis speed must be in [MAXIMUM_PARTICLE_SPEED, "
    "PARTICLE_COLLISION_BOUND].");
inline constexpr double WIND_VELOCITY_X = 5.0;
inline constexpr double WIND_VELOCITY_Y = 0.0;
inline constexpr double WIND_VELOCITY_Z = 3.0;
inline constexpr double COLLISION_ENERGY_KEPT_WITH_LOSSES = 0.8;
inline constexpr double COLLISION_ENERGY_KEPT_ELASTIC = 1.0;
static_assert(COLLISION_ENERGY_KEPT_WITH_LOSSES > 0.0 &&
                  COLLISION_ENERGY_KEPT_WITH_LOSSES <= 1.0 &&
                  COLLISION_ENERGY_KEPT_ELASTIC > 0.0 &&
                  COLLISION_ENERGY_KEPT_ELASTIC <= 1.0,
    "Collision energy kept multipliers must be in (0.0, 1.0].");
inline constexpr GLfloat PARTICLE_BOX_FACE_ALPHA = 0.08f;
static_assert(
    PARTICLE_BOX_FACE_ALPHA >= 0.0f && PARTICLE_BOX_FACE_ALPHA <= 1.0f,
    "Particle box face alpha must be in [0.0, 1.0].");

inline constexpr std::array<GLfloat, 4> BACKGROUND_CLEAR_COLOR = {
    1.0f, 1.0f, 1.0f, 1.0f};
inline constexpr std::array<GLfloat, 4> LIGHT_POSITION = {
    0.0f, static_cast<GLfloat>(INITIAL_WINDOW_HEIGHT), 0.0f, 1.0f};
inline constexpr std::array<GLfloat, 4> LIGHT_AMBIENT_COLOR = {
    0.3f, 0.3f, 0.3f, 1.0f};
inline constexpr std::array<GLfloat, 4> LIGHT_DIFFUSE_COLOR = {
    1.0f, 1.0f, 1.0f, 1.0f};
inline constexpr std::array<GLfloat, 3> LIGHT_BROWN_1 = {0.87f, 0.72f, 0.53f};
inline constexpr std::array<GLfloat, 3> LIGHT_BROWN_2 = {0.78f, 0.65f, 0.47f};
inline constexpr std::array<GLfloat, 3> LIGHT_BROWN_3 = {0.70f, 0.58f, 0.41f};
inline constexpr std::array<GLfloat, 3> LIGHT_BROWN_4 = {0.62f, 0.52f, 0.36f};
template <std::size_t ChannelCount>
constexpr bool areColorChannelsInUnitRange(
    const std::array<GLfloat, ChannelCount> &color) {
  for (GLfloat channel : color) {
    if (channel < 0.0f || channel > 1.0f) {
      return false;
    }
  }
  return true;
}
static_assert(areColorChannelsInUnitRange(BACKGROUND_CLEAR_COLOR) &&
                  areColorChannelsInUnitRange(LIGHT_AMBIENT_COLOR) &&
                  areColorChannelsInUnitRange(LIGHT_DIFFUSE_COLOR) &&
                  areColorChannelsInUnitRange(LIGHT_BROWN_1) &&
                  areColorChannelsInUnitRange(LIGHT_BROWN_2) &&
                  areColorChannelsInUnitRange(LIGHT_BROWN_3) &&
                  areColorChannelsInUnitRange(LIGHT_BROWN_4),
    "All color channels must be in [0.0, 1.0].");

// clang-format off
inline constexpr std::array<GLdouble, 16> IDENTITY_MATRIX_GLDOUBLE = {
  1.0, 0.0, 0.0, 0.0,
  0.0, 1.0, 0.0, 0.0,
  0.0, 0.0, 1.0, 0.0,
  0.0, 0.0, 0.0, 1.0
};
// clang-format on

extern double targetBodyRotation;
extern double targetNeckRotation;
extern double targetFrontLegRotation;
extern double currentBodyRotation;
extern double currentNeckRotation;
extern double currentFrontLegRotation;
extern double currentBodyRotationIncrement;
extern double currentNeckRotationIncrement;
extern double currentFrontLegRotationIncrement;

extern std::array<std::array<GLdouble, 16>, QUESTION_ID_COUNT>
    modelviewMatrices;
extern std::array<std::array<GLdouble, 16>, QUESTION_ID_COUNT>
    previousModelviewMatrices;

extern std::mt19937 globalRNG;
extern std::uniform_real_distribution<double> positionDoubleDistribution;
extern std::uniform_real_distribution<GLfloat>
    globalNormalizedFloatDistribution;
extern std::uniform_real_distribution<double> speedDoubleDistribution;

extern std::array<int, QUESTION_ID_COUNT> rightClickMenuIDs;

extern QuestionID currentQuestionID;

extern bool leftMouseButtonHeldDown;
extern bool zKeyHeldDown;
extern bool leftShiftKeyHeldDown;
extern bool rightShiftKeyHeldDown;
extern bool leftCtrlKeyHeldDown;
extern bool rightCtrlKeyHeldDown;
extern int keyboardModifiers;

extern bool collisionLossesEnabled;
extern bool windEnabled;

extern int previousMouseWindowX;
extern int previousMouseWindowY;

extern std::optional<GLUquadric *> globalQuad;

struct Particle {
  double x = 0.0;
  double y = 0.0;
  double z = 0.0;
  double velocityX = 0.0;
  double velocityY = 0.0;
  double velocityZ = 0.0;
  std::array<GLfloat, 3> color = {0.0f, 0.0f, 0.0f};
};
extern std::vector<Particle> particles;
