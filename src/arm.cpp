#include <Arduino.h>

#include "arm.h"
#include "config.h"

// The servos are driven straight from ESP32 pins the same way as in the arm
// test sketch: 50 pulses a second on a 16-bit PWM channel.
static const int SERVO_FREQUENCY = 50;
static const int SERVO_PWM_RESOLUTION = 16;
static const uint32_t SERVO_PERIOD_US = 20000;
static const uint32_t SERVO_FULL_DUTY = 65535;

// Each servo moves one degree at a time toward its target angle. Commands
// move the target, and updateArm() moves the servo.
struct ArmServo {
  int pin;
  int channel;
  int minAngle;
  int maxAngle;
  int angle;
  int target;
};

static ArmServo shoulder = {
    SHOULDER_SERVO_PIN,
    SHOULDER_SERVO_CHANNEL,
    SHOULDER_MIN_ANGLE,
    SHOULDER_MAX_ANGLE,
    SHOULDER_START_ANGLE,
    SHOULDER_START_ANGLE,
};

static ArmServo elbow = {
    ELBOW_SERVO_PIN,
    ELBOW_SERVO_CHANNEL,
    ELBOW_MIN_ANGLE,
    ELBOW_MAX_ANGLE,
    ELBOW_START_ANGLE,
    ELBOW_START_ANGLE,
};

static unsigned long lastServoStepMs = 0;

static void writeServo(const ArmServo &servo) {
  uint32_t pulseUs = map(
      servo.angle,
      0,
      180,
      SERVO_PULSE_MIN_US,
      SERVO_PULSE_MAX_US);

  ledcWrite(servo.channel, pulseUs * SERVO_FULL_DUTY / SERVO_PERIOD_US);
}

static void startServo(ArmServo &servo) {
  ledcSetup(servo.channel, SERVO_FREQUENCY, SERVO_PWM_RESOLUTION);
  ledcAttachPin(servo.pin, servo.channel);

  // As in the sketch, a start angle outside the limits is pulled inside them
  servo.angle = constrain(servo.angle, servo.minAngle, servo.maxAngle);
  servo.target = servo.angle;
  writeServo(servo);
}

// The target never runs more than one command ahead of the servo, so the
// servo stops within ARM_ANGLE_STEP degrees of the button being let go.
static void moveTarget(ArmServo &servo, int angleStep) {
  int target = constrain(
      servo.target + angleStep,
      servo.angle - ARM_ANGLE_STEP,
      servo.angle + ARM_ANGLE_STEP);

  servo.target = constrain(target, servo.minAngle, servo.maxAngle);
}

static void stepTowardTarget(ArmServo &servo) {
  if (servo.angle < servo.target) {
    servo.angle++;
  } else if (servo.angle > servo.target) {
    servo.angle--;
  }
}

void setupArm() {
  startServo(shoulder);
  startServo(elbow);
}

// Like the sketch's loop: every SERVO_STEP_MS each servo moves one degree
// toward its target, and both servos are written.
void updateArm() {
  if (millis() - lastServoStepMs < SERVO_STEP_MS) {
    return;
  }

  lastServoStepMs = millis();

  stepTowardTarget(shoulder);
  stepTowardTarget(elbow);
  writeServo(shoulder);
  writeServo(elbow);
}

void moveShoulder(int angleStep) {
  moveTarget(shoulder, angleStep);
}

void moveElbow(int angleStep) {
  moveTarget(elbow, angleStep);
}

int getShoulderAngle() {
  return shoulder.angle;
}

int getElbowAngle() {
  return elbow.angle;
}

// This arm has no gripper, so o and c (R1 and L1) do nothing.

bool gripperIsPowered() {
  return false;
}

void openGripper() {
}

void closeGripper() {
}
