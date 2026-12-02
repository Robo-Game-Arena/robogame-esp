#pragma once

void setupMotors();
void driveForward();
void driveBackward();
void turnLeft();
void turnRight();
void strafeLeft();
void strafeRight();
void stopMotors();
void driveWithSpeed(int forwardPercent, int strafePercent, int turnPercent);
bool motorsAreRunning();
int getFrontLeftSpeed();
int getFrontRightSpeed();
int getRearLeftSpeed();
int getRearRightSpeed();
