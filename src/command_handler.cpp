#include <Arduino.h>

#include "arm.h"
#include "command_handler.h"
#include "config.h"
#include "motors.h"

static unsigned long lastDriveCommandMs = 0;
static char currentDriveCommand = COMMAND_STOP;
static bool rosConnected = false;

char getCurrentDriveCommand() {
  return currentDriveCommand;
}

void setRosConnected(bool connected) {
  if (rosConnected == connected) {
    return;
  }

  rosConnected = connected;

  if (connected) {
    Serial.println("ROS2 host connected and has control");
    return;
  }

  stopMotors();
  Serial.println("ROS2 host disconnected, gamepad has control");
}

bool rosHasControl() {
  return rosConnected;
}

static void handleCommand(char command) {
  switch (command) {
    case COMMAND_DRIVE_FORWARD:
      driveForward();
      currentDriveCommand = command;
      lastDriveCommandMs = millis();
      break;
    case COMMAND_DRIVE_BACKWARD:
      driveBackward();
      currentDriveCommand = command;
      lastDriveCommandMs = millis();
      break;
    case COMMAND_TURN_LEFT:
      turnLeft();
      currentDriveCommand = command;
      lastDriveCommandMs = millis();
      break;
    case COMMAND_TURN_RIGHT:
      turnRight();
      currentDriveCommand = command;
      lastDriveCommandMs = millis();
      break;
    case COMMAND_STOP:
      stopMotors();
      currentDriveCommand = command;
      lastDriveCommandMs = millis();
      break;
    case COMMAND_STRAFE_LEFT:
      strafeLeft();
      currentDriveCommand = command;
      lastDriveCommandMs = millis();
      break;
    case COMMAND_STRAFE_RIGHT:
      strafeRight();
      currentDriveCommand = command;
      lastDriveCommandMs = millis();
      break;
    case COMMAND_SHOULDER_UP:
      moveShoulder(ARM_ANGLE_STEP);
      break;
    case COMMAND_SHOULDER_DOWN:
      moveShoulder(-ARM_ANGLE_STEP);
      break;
    case COMMAND_ELBOW_UP:
      moveElbow(ARM_ANGLE_STEP);
      break;
    case COMMAND_ELBOW_DOWN:
      moveElbow(-ARM_ANGLE_STEP);
      break;
    case COMMAND_GRIPPER_OPEN:
      openGripper();
      break;
    case COMMAND_GRIPPER_CLOSE:
      closeGripper();
      break;
    default:
      Serial.print("Unknown command: ");
      Serial.println(command);
      break;
  }
}

static void handleSpeedCommand(
    char command,
    int8_t forwardPercent,
    int8_t strafePercent,
    int8_t turnPercent) {
  driveWithStrafe(forwardPercent, strafePercent, turnPercent);
  currentDriveCommand = command;
  lastDriveCommandMs = millis();
}

// The signed bytes that follow a speed command: the forward speed and the
// turn after V, the forward speed, strafe and turn after M
static size_t speedByteCount(char command) {
  if (command == COMMAND_SPEED) {
    return 2;
  }

  if (command == COMMAND_MECANUM_SPEED) {
    return 3;
  }

  return 0;
}

// The bytes after a speed command are consumed here rather than read as
// commands.
void handleCommands(const char *commands, size_t length) {
  for (size_t index = 0; index < length; index++) {
    char command = commands[index];
    size_t byteCount = speedByteCount(command);

    if (byteCount == 0) {
      handleCommand(command);
      continue;
    }

    if (index + byteCount >= length) {
      Serial.println("Speed command is missing its speed bytes");
      return;
    }

    const int8_t *speeds = (const int8_t *)&commands[index + 1];

    if (command == COMMAND_SPEED) {
      handleSpeedCommand(command, speeds[0], 0, speeds[1]);
    } else {
      handleSpeedCommand(command, speeds[0], speeds[1], speeds[2]);
    }

    index += byteCount;
  }
}

void updateDriveTimeout() {
  if (rosConnected) {
    return;
  }

  if (!motorsAreRunning()) {
    return;
  }

  if (millis() - lastDriveCommandMs < DRIVE_COMMAND_TIMEOUT_MS) {
    return;
  }

  stopMotors();
  Serial.println("Drive command timed out, motors stopped");
}
