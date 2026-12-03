#pragma once

// Wheel positions, for getWheelSpeed()
enum Wheel {
  WHEEL_FRONT_LEFT,
  WHEEL_FRONT_RIGHT,
  WHEEL_REAR_LEFT,
  WHEEL_REAR_RIGHT,
  WHEEL_COUNT,
};

void setupMotors();
void driveForward();
void driveBackward();
void turnLeft();
void turnRight();
void strafeLeft();
void strafeRight();
void stopMotors();
void driveWithSpeed(int forwardPercent, int turnPercent);
void driveWithStrafe(int forwardPercent, int strafePercent, int turnPercent);
bool motorsAreRunning();
int getLeftSpeed();
int getRightSpeed();
int getWheelSpeed(int wheel);
