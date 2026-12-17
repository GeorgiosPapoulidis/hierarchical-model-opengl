#pragma once
#include <GL/freeglut.h>
#include <array>

void hierarchicalModelPaint(const std::array<GLdouble, 16> &modelviewMatrix);

void torsoPaint();

void neckPaint();

void headPaint();

void tailPaint();

void frontLeftThighPaint();

void frontLeftShinPaint();

void frontRightThighPaint();

void frontRightShinPaint();

void backThighPaint();

void backShinPaint();

void footPaint();

void particleSystemPaint(const std::array<GLdouble, 16> &modelviewMatrix);
