#pragma once

#ifndef ROBOT_ID
#define ROBOT_ID 1
#endif

#define BLE_NAME_PREFIX     "Robogame"
#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"

#define MOTOR_SLEEP_PIN 4

// First motor connector (J2), the front wheels
#define MOTOR_LEFT_FORWARD_PIN   14
#define MOTOR_LEFT_BACKWARD_PIN  13
#define MOTOR_RIGHT_FORWARD_PIN  18
#define MOTOR_RIGHT_BACKWARD_PIN 19

// Second motor connector (J3), the rear wheels on a four motor robot. A
// normal robot drives each rear wheel like the front wheel on its side, so a
// robot with a second pair of wheels drives all four. With MECANUM_WHEELS
// every wheel gets its own speed. Unconnected pins do no harm. Channel D
// (GPIO 32, 33) drives the left wheel and channel C (GPIO 16, 17) the right.
#define MOTOR_SECOND_LEFT_FORWARD_PIN   33
#define MOTOR_SECOND_LEFT_BACKWARD_PIN  32
#define MOTOR_SECOND_RIGHT_FORWARD_PIN  16
#define MOTOR_SECOND_RIGHT_BACKWARD_PIN 17

// Set to true if F drives the robot backwards in the serial monitor. It
// flips every drive command. A single robot can be flipped with
// -D DRIVE_REVERSED=true in its platformio.ini build_flags.
#ifndef DRIVE_REVERSED
#define DRIVE_REVERSED false
#endif

// Set to true if F is right but L turns the robot right. It swaps the left
// and right motors on both connectors. A single robot can be changed with
// -D SWAP_LEFT_RIGHT=true in its platformio.ini build_flags.
#ifndef SWAP_LEFT_RIGHT
#define SWAP_LEFT_RIGHT false
#endif

// Set to true on a robot with mecanum wheels, so it can slide sideways. The
// robot tells the NUC how it drives when the NUC connects, and the NUC only
// sends sideways speeds to robots that say mecanum. A single robot is changed
// with -D MECANUM_WHEELS=true in its platformio.ini build_flags.
#ifndef MECANUM_WHEELS
#define MECANUM_WHEELS false
#endif

// Set to true if a mecanum robot slides right when Q should slide it left.
// That happens when all four wheels are on in the mirrored pattern, or when
// the front and rear motor connectors are swapped.
#ifndef STRAFE_REVERSED
#define STRAFE_REVERSED false
#endif

#define MOTOR_PWM_FREQUENCY  20000
#define MOTOR_PWM_RESOLUTION 8

// Slowest speed as a percentage of full power. 0 gives power in proportion
// to the stick, as in the arm test sketch. If the motors hum without turning
// at low speeds, raise it (the original firmware used 35).
#define MOTOR_MIN_DUTY_PERCENT 0

// The arm: two servos wired straight to ESP32 pins, as in the arm test
// sketch. + and - (Triangle and Cross) move the pin 21 servo, X and H
// (Circle and Square) the pin 22 servo. Each servo has its own PWM channel,
// because channels 0 to 7 drive the motors.
#define SHOULDER_SERVO_PIN     21
#define SHOULDER_SERVO_CHANNEL 8
#define ELBOW_SERVO_PIN        22
#define ELBOW_SERVO_CHANNEL    9

// Servo pulse lengths for 0 and 180 degrees
#define SERVO_PULSE_MIN_US 500
#define SERVO_PULSE_MAX_US 2400

// Start angle and travel limits of each servo, in degrees
#define SHOULDER_START_ANGLE 100
#define SHOULDER_MIN_ANGLE   120
#define SHOULDER_MAX_ANGLE   180
#define ELBOW_START_ANGLE    0
#define ELBOW_MIN_ANGLE      10
#define ELBOW_MAX_ANGLE      110

// As in the arm test sketch, a servo moves one degree every SERVO_STEP_MS
// while its button is held. The NUC repeats a held button's command every
// 0.15 s, and each command lets the servo run up to ARM_ANGLE_STEP degrees,
// so 8 keeps it moving between commands and stops it within 8 degrees of the
// button being let go.
#define SERVO_STEP_MS  20
#define ARM_ANGLE_STEP 8

#define DRIVE_COMMAND_TIMEOUT_MS 750

// Lets a PS4 controller pair straight to the robot, for driving without
// ROS2. Off by default, because a robot that is switched on grabs any
// controller put into pairing mode nearby before the ROS2 host can see it.
// Turn it on with -D ALLOW_DIRECT_GAMEPAD_PAIRING=true in build_flags.
#ifndef ALLOW_DIRECT_GAMEPAD_PAIRING
#define ALLOW_DIRECT_GAMEPAD_PAIRING false
#endif

#define GAMEPAD_DEADZONE         120
#define GAMEPAD_ARM_REPEAT_MS    150

#define SERIAL_STATUS_INTERVAL_MS 2000

#define COMMAND_DRIVE_FORWARD  'F'
#define COMMAND_DRIVE_BACKWARD 'B'
#define COMMAND_TURN_LEFT      'L'
#define COMMAND_TURN_RIGHT     'R'
#define COMMAND_STOP           'S'
#define COMMAND_STRAFE_LEFT    'Q'
#define COMMAND_STRAFE_RIGHT   'E'
#define COMMAND_SPEED          'V'
#define COMMAND_MECANUM_SPEED  'M'
#define COMMAND_SHOULDER_UP    '+'
#define COMMAND_SHOULDER_DOWN  '-'
#define COMMAND_ELBOW_UP       'X'
#define COMMAND_ELBOW_DOWN     'H'
#define COMMAND_GRIPPER_OPEN   'o'
#define COMMAND_GRIPPER_CLOSE  'c'
