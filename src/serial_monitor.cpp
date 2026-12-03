#include <Arduino.h>

#include "arm.h"
#include "ble_service.h"
#include "command_handler.h"
#include "config.h"
#include "gamepad_control.h"
#include "motors.h"
#include "serial_monitor.h"

static unsigned long lastStatusMs = 0;
static bool statusEnabled = true;

static const char *controlSourceName() {
  if (rosHasControl()) {
    return "ros2";
  }

  if (gamepadIsConnected()) {
    return "gamepad";
  }

  return "none";
}

static void printHelp() {
  Serial.println();
  Serial.println("Serial debug console");
  Serial.println("  F B L R S   drive forward, back, left, right, stop");

  if (MECANUM_WHEELS) {
    Serial.println("  Q E         slide left, slide right");
  }

  Serial.println("  + -         shoulder up, shoulder down");
  Serial.println("  X H         elbow up, elbow down");
  Serial.println("  o c         gripper open, gripper close");
  Serial.println("  ?           show this help");
  Serial.println("  !           toggle the periodic status line");
  Serial.println();
  Serial.println("Typed commands run immediately at full speed. While a");
  Serial.println("ROS2 host has control its keepalive overwrites drive");
  Serial.println("commands with its own speeds.");
  Serial.println();
}

// A mecanum robot shows every wheel: front left, front right, rear left and
// rear right. Other robots show one speed per side.
static void printWheelSpeeds() {
  if (!MECANUM_WHEELS) {
    Serial.print(" left=");
    Serial.print(getLeftSpeed());
    Serial.print("% right=");
    Serial.print(getRightSpeed());
    Serial.print("%");
    return;
  }

  Serial.print(" wheels=");

  for (int wheel = 0; wheel < WHEEL_COUNT; wheel++) {
    Serial.print(wheel == 0 ? "" : ",");
    Serial.print(getWheelSpeed(wheel));
  }

  Serial.print("%");
}

static void printStatus() {
  Serial.print("[");
  Serial.print(millis() / 1000.0, 1);
  Serial.print("s] name=");
  Serial.print(getBleDeviceName());
  Serial.print(" control=");
  Serial.print(controlSourceName());
  Serial.print(" drive=");
  Serial.print(getCurrentDriveCommand());
  printWheelSpeeds();
  Serial.print(" gamepad=");
  Serial.print(gamepadIsConnected() ? "yes" : "no");
  Serial.print(" shoulder=");
  Serial.print(getShoulderAngle());
  Serial.print(" elbow=");
  Serial.print(getElbowAngle());
  Serial.print(" gripper=");
  Serial.println(gripperIsPowered() ? "moving" : "idle");
}

static void handleTypedCharacter(char character) {
  if (character == '\n' || character == '\r' || character == ' ') {
    return;
  }

  if (character == '?') {
    printHelp();
    return;
  }

  if (character == '!') {
    statusEnabled = !statusEnabled;
    Serial.print("Status line ");
    Serial.println(statusEnabled ? "enabled" : "disabled");
    return;
  }

  Serial.print("Serial command: ");
  Serial.println(character);

  handleCommands(&character, 1);
}

void setupSerialMonitor() {
  printHelp();
  lastStatusMs = millis();
}

void updateSerialMonitor() {
  while (Serial.available() > 0) {
    handleTypedCharacter((char)Serial.read());
  }

  if (!statusEnabled) {
    return;
  }

  if (millis() - lastStatusMs < SERIAL_STATUS_INTERVAL_MS) {
    return;
  }

  lastStatusMs = millis();
  printStatus();
}
