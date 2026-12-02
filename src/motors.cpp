#include <Arduino.h>

#include "config.h"
#include "motors.h"

struct Motor {
  int forwardPin;
  int backwardPin;
  bool onLeft;
};

static const Motor motors[] = {
    {MOTOR_LEFT_FORWARD_PIN, MOTOR_LEFT_BACKWARD_PIN, true}, //front left
    {MOTOR_RIGHT_FORWARD_PIN, MOTOR_RIGHT_BACKWARD_PIN, false}, //front right
    {MOTOR_SECOND_LEFT_FORWARD_PIN, MOTOR_SECOND_LEFT_BACKWARD_PIN, true}, //rear left
    {MOTOR_SECOND_RIGHT_FORWARD_PIN, MOTOR_SECOND_RIGHT_BACKWARD_PIN, false}, //rear right
};

static const int MOTOR_COUNT = sizeof(motors) / sizeof(motors[0]);
static const int MAX_DUTY = (1 << MOTOR_PWM_RESOLUTION) - 1;

static int frontLeftSpeed = 0;
static int frontRightSpeed = 0;
static int rearLeftSpeed = 0;
static int rearRightSpeed = 0;

// Each motor pin has its own PWM channel: motor N uses channels 2N and 2N+1.
static int forwardChannel(int motor) {
  return motor * 2;
}

static int backwardChannel(int motor) {
  return motor * 2 + 1;
}

static int dutyForSpeed(int speedPercent) {
  int magnitude = min(abs(speedPercent), 100);

  if (magnitude == 0) {
    return 0;
  }

  int dutyPercent = MOTOR_MIN_DUTY_PERCENT
      + (100 - MOTOR_MIN_DUTY_PERCENT) * magnitude / 100;

  return MAX_DUTY * dutyPercent / 100;
}

// As in the arm test sketch, both inputs are cleared before the new direction
// is set, so the driver never sees both at once.
static void setMotorSpeed(int motor, int speedPercent) {
  int duty = dutyForSpeed(speedPercent);

  ledcWrite(forwardChannel(motor), 0);
  ledcWrite(backwardChannel(motor), 0);

  if (speedPercent > 0) {
    ledcWrite(forwardChannel(motor), duty);
  } else if (speedPercent < 0) {
    ledcWrite(backwardChannel(motor), duty);
  }
}

// As in the arm test sketch, the motor driver sleeps while the robot is
// stopped, and wakes once the new speeds are set.
static void setChassisSpeeds(int frontLeft, int frontRight, int rearLeft, int rearRight) {
  frontLeftSpeed = constrain(frontLeft, -100, 100);
  frontRightSpeed = constrain(frontRight, -100, 100);
  rearLeftSpeed = constrain(rearLeft, -100, 100);
  rearRightSpeed = constrain(rearRight, -100, 100);

  bool stopped = !motorsAreRunning();

  if (stopped) {
    digitalWrite(MOTOR_SLEEP_PIN, LOW);
  }

  setMotorSpeed(0, frontLeftSpeed);
  setMotorSpeed(1, frontRightSpeed);
  setMotorSpeed(2, rearLeftSpeed);
  setMotorSpeed(3, rearRightSpeed);

  /*int direction = DRIVE_REVERSED ? -1 : 1;

  for (int motor = 0; motor < MOTOR_COUNT; motor++) {
    bool drivesLeft = motors[motor].onLeft != SWAP_LEFT_RIGHT;
    int speed = drivesLeft ? frontLeftSpeed : frontRightSpeed;
    setMotorSpeed(motor, speed * direction);
  }*/

  if (!stopped) {
    digitalWrite(MOTOR_SLEEP_PIN, HIGH);
  }
}

// As in the arm test sketch, each pin is held low before PWM takes it over.
static void setupMotorPin(int pin, int channel) {
  pinMode(pin, OUTPUT);
  digitalWrite(pin, LOW);
  ledcSetup(channel, MOTOR_PWM_FREQUENCY, MOTOR_PWM_RESOLUTION);
  ledcAttachPin(pin, channel);
  ledcWrite(channel, 0);
}

void setupMotors() {
  pinMode(MOTOR_SLEEP_PIN, OUTPUT);
  digitalWrite(MOTOR_SLEEP_PIN, LOW);

  for (int motor = 0; motor < MOTOR_COUNT; motor++) {
    setupMotorPin(motors[motor].forwardPin, forwardChannel(motor));
    setupMotorPin(motors[motor].backwardPin, backwardChannel(motor));
  }

  // Stopped, so the driver stays asleep until the first drive command
  stopMotors();
}

void driveForward() {
  setChassisSpeeds(100, 100, 100, 100);
}

void driveBackward() {
  setChassisSpeeds(-100, -100, -100, -100);
}

void turnLeft() {
  setChassisSpeeds(-100, 100, -100, 100);
}

void turnRight() {
  setChassisSpeeds(100, -100, 100, -100);
}

void strafeLeft() {
  setChassisSpeeds(-100, 100, 100, -100);
}

void strafeRight() {
  setChassisSpeeds(100, -100, -100, 100);
}

void stopMotors() {
  setChassisSpeeds(0, 0, 0, 0);
}

// Mixes a forward speed and a turn into left and right wheel speeds. Both
// are percentages from -100 to 100, and a positive turn turns left. When the
// mix asks a wheel for more than full speed, both wheels are scaled down
// together so the robot keeps the same curve.
void driveWithSpeed(int forwardPercent, int strafePercent, int turnPercent) {
  int forward = constrain(forwardPercent, -100, 100);
  int turn = constrain(turnPercent, -100, 100);
  int strafe = constrain(strafePercent, -100, 100);

  int frontLeft = forward - turn - strafe;
  int frontRight = forward + turn + strafe;
  int rearLeft = forward - turn + strafe;
  int rearRight = forward + turn - strafe;
  int largest = max(max(max(abs(frontLeft), abs(frontRight)), abs(rearLeft)), abs(rearRight));

  if (largest > 100) {
    frontLeft = frontLeft * 100 / largest;
    frontRight = frontRight * 100 / largest;
    rearLeft = rearLeft * 100 / largest;
    rearRight = rearRight * 100 / largest;
  }

  setChassisSpeeds(frontLeft, frontRight, rearLeft, rearRight);
}

bool motorsAreRunning() {
  return frontLeftSpeed != 0 || frontRightSpeed != 0 || rearLeftSpeed != 0 || rearRightSpeed != 0;
}

int getFrontLeftSpeed() {
  return frontLeftSpeed;
}

int getFrontRightSpeed() {
  return frontRightSpeed;
}

int getRearLeftSpeed() {
  return rearLeftSpeed;
}

int getRearRightSpeed() {
  return rearRightSpeed;
}
