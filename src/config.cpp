#include "config.h"
#include <GL/freeglut.h>
#include <array>
#include <optional>
#include <random>
#include <vector>

static constexpr std::array<std::array<GLdouble, 16>, QUESTION_ID_COUNT>
createInitialModelviewMatrices() {
  std::array<std::array<GLdouble, 16>, QUESTION_ID_COUNT> matrices{};
  matrices.fill(IDENTITY_MATRIX_GLDOUBLE);
  return matrices;
}

double targetBodyRotation = 0.0;
double targetNeckRotation = 0.0;
double targetFrontLegRotation = 0.0;
double currentBodyRotation = 0.0;
double currentNeckRotation = 0.0;
double currentFrontLegRotation = 0.0;
double currentBodyRotationIncrement = 0.0;
double currentNeckRotationIncrement = 0.0;
double currentFrontLegRotationIncrement = 0.0;

std::array<std::array<GLdouble, 16>, QUESTION_ID_COUNT> modelviewMatrices =
    createInitialModelviewMatrices();
std::array<std::array<GLdouble, 16>, QUESTION_ID_COUNT>
    previousModelviewMatrices = createInitialModelviewMatrices();

std::mt19937 globalRNG(std::random_device{}());
std::uniform_real_distribution<double> positionDoubleDistribution(
    -PARTICLE_COLLISION_BOUND, PARTICLE_COLLISION_BOUND);
std::uniform_real_distribution<GLfloat> globalNormalizedFloatDistribution(
    0.0f, 1.0f);
std::uniform_real_distribution<double> speedDoubleDistribution(
    MINIMUM_PARTICLE_SPEED, MAXIMUM_PARTICLE_SPEED);

std::array<int, QUESTION_ID_COUNT> rightClickMenuIDs;

QuestionID currentQuestionID = INITIAL_PROJECT_QUESTION_ID;

bool leftMouseButtonHeldDown = false;
bool zKeyHeldDown = false;
bool leftShiftKeyHeldDown = false;
bool rightShiftKeyHeldDown = false;
bool leftCtrlKeyHeldDown = false;
bool rightCtrlKeyHeldDown = false;
int keyboardModifiers = 0;

bool collisionLossesEnabled = DEFAULT_COLLISION_ENERGY_LOSSES;
bool windEnabled = DEFAULT_WIND;

int previousMouseWindowX = -1;
int previousMouseWindowY = -1;

std::optional<GLUquadric *> globalQuad = std::nullopt;

std::vector<Particle> particles;
