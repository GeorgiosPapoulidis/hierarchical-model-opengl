#include "config.h"
#include <GL/freeglut.h>
#include <array>
#include <map>
#include <random>
#include <vector>

double targetBodyRotation = 0;
double targetNeckRotation = 0;
double targetFrontLegRotation = 0;
double currentBodyRotation = 0;
double currentNeckRotation = 0;
double currentFrontLegRotation = 0;
double currentBodyRotationIncrement = 0;
double currentNeckRotationIncrement = 0;
double currentFrontLegRotationIncrement = 0;

std::map<int, std::array<GLdouble, 16>> modelviewMatricesMap;
;
std::map<int, std::array<GLdouble, 16>> modelviewOldMatricesMap;
;

std::mt19937 globalRNG(std::random_device{}());
std::uniform_real_distribution<float> positionDistribution(-250.0, 250.0);
std::uniform_real_distribution<float> colorDistribution(0.0, 1.0);
std::uniform_real_distribution<float> speedDistribution(
    MINIMUM_PARTICLE_SPEED, MAXIMUM_PARTICLE_SPEED);

std::map<int, int> rightClickMenuIDsMap;

int currentQuestionID = INITIAL_PROJECT_QUESTION_ID;

bool leftButtonHeldDown = false;
bool zButtonHeldDown = false;
int keyboardModifiers = 0;
;

bool collisionLossesEnabled = DEFAULT_COLLISION_ENERGY_LOSSES;
bool windEnabled = DEFAULT_WIND;

int previousMouseWindowX = -1;
int previousMouseWindowY = -1;

GLUquadric *globalQuad = nullptr;

std::vector<Particle> particles;
