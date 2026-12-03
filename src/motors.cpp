#include <Arduino.h>

#include "config.h"
#include "motors.h"

struct Motor {
  int forwardPin;
  int backwardPin;
  bool onLeft;
  bool atFront;
};

static const Motor motors[] = {
    {MOTOR_LEFT_FORWARD_PIN, MOTOR_LEFT_BACKWARD_PIN, true, true},
    {MOTOR_RIGHT_FORWARD_PIN, MOTOR_RIGHT_BACKWARD_PIN, false, true},
    {MOTOR_SECOND_LEFT_FORWARD_PIN, MOTOR_SECOND_LEFT_BACKWARD_PIN, true, false},
    {MOTOR_SECOND_RIGHT_FORWARD_PIN, MOTOR_SECOND_RIGHT_BACKWARD_PIN, false, false},
};

static const int MOTOR_COUNT = sizeof(motors) / sizeof(motors[0]);
static const int MAX_DUTY = (1 << MOTOR_PWM_RESOLUTION) - 1;

// The speed asked of each wheel in percent, before DRIVE_REVERSED and
// SWAP_LEFT_RIGHT are applied
static int wheelSpeeds[WHEEL_COUNT] = {0, 0, 0, 0};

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

// The wheel a motor turns, once SWAP_LEFT_RIGHT is applied
static Wheel wheelOf(const Motor &motor) {
  bool left = motor.onLeft != SWAP_LEFT_RIGHT;

  if (motor.atFront) {
    return left ? WHEEL_FRONT_LEFT : WHEEL_FRONT_RIGHT;
  }

  return left ? WHEEL_REAR_LEFT : WHEEL_REAR_RIGHT;
}

// As in the arm test sketch, the motor driver sleeps while the robot is
// stopped, and wakes once the new speeds are set.
static void applyWheelSpeeds() {
  bool stopped = !motorsAreRunning();

  if (stopped) {
    digitalWrite(MOTOR_SLEEP_PIN, LOW);
  }

  int direction = DRIVE_REVERSED ? -1 : 1;

  for (int motor = 0; motor < MOTOR_COUNT; motor++) {
    int speed = wheelSpeeds[wheelOf(motors[motor])];
    setMotorSpeed(motor, speed * direction);
  }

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
  driveWithStrafe(100, 0, 0);
}

void driveBackward() {
  driveWithStrafe(-100, 0, 0);
}

void turnLeft() {
  driveWithStrafe(0, 0, 100);
}

void turnRight() {
  driveWithStrafe(0, 0, -100);
}

void strafeLeft() {
  driveWithStrafe(0, 100, 0);
}

void strafeRight() {
  driveWithStrafe(0, -100, 0);
}

void stopMotors() {
  driveWithStrafe(0, 0, 0);
}

void driveWithSpeed(int forwardPercent, int turnPercent) {
  driveWithStrafe(forwardPercent, 0, turnPercent);
}

// Mixes a forward speed, a strafe and a turn into a speed for each wheel. All
// three are percentages from -100 to 100, and a positive strafe or turn goes
// left. The strafe is ignored unless the robot has MECANUM_WHEELS, which
// leaves the front and rear wheels on each side at the same speed. When the
// mix asks a wheel for more than full speed, every wheel is scaled down by the
// same factor so the robot keeps the same path.
void driveWithStrafe(int forwardPercent, int strafePercent, int turnPercent) {
  int forward = constrain(forwardPercent, -100, 100);
  int strafe = MECANUM_WHEELS ? constrain(strafePercent, -100, 100) : 0;
  int turn = constrain(turnPercent, -100, 100);

  if (STRAFE_REVERSED) {
    strafe = -strafe;
  }

  int speeds[WHEEL_COUNT];
  speeds[WHEEL_FRONT_LEFT] = forward - strafe - turn;
  speeds[WHEEL_FRONT_RIGHT] = forward + strafe + turn;
  speeds[WHEEL_REAR_LEFT] = forward + strafe - turn;
  speeds[WHEEL_REAR_RIGHT] = forward - strafe + turn;

  int largest = 100;

  for (int wheel = 0; wheel < WHEEL_COUNT; wheel++) {
    largest = max(largest, abs(speeds[wheel]));
  }

  for (int wheel = 0; wheel < WHEEL_COUNT; wheel++) {
    wheelSpeeds[wheel] = speeds[wheel] * 100 / largest;
  }

  applyWheelSpeeds();
}

bool motorsAreRunning() {
  for (int wheel = 0; wheel < WHEEL_COUNT; wheel++) {
    if (wheelSpeeds[wheel] != 0) {
      return true;
    }
  }

  return false;
}

int getLeftSpeed() {
  return wheelSpeeds[WHEEL_FRONT_LEFT];
}

int getRightSpeed() {
  return wheelSpeeds[WHEEL_FRONT_RIGHT];
}

int getWheelSpeed(int wheel) {
  if (wheel < 0 || wheel >= WHEEL_COUNT) {
    return 0;
  }

  return wheelSpeeds[wheel];
}
