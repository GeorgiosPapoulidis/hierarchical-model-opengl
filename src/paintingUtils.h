#pragma once

void cylinderUpwardsPaint(double radius, double height);

void cylinderToTheRightPaint(double radius, double height);

void updateParticleAxisWithCollision(double &position, double &velocity,
    double windVelocity, double collisionBound, double energyKept,
    double maxAxisSpeed);
