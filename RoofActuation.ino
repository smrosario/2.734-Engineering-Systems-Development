#include <Servo.h>

Servo rightMotor;
Servo leftMotor;

int rightMotorPin = 9;
int leftMotorPin = 10;

int rightOpenAngle = 215;
int rightCloseAngle = 35;

int leftOpenAngle = 40;
int leftCloseAngle = 225;

// 🔹 Speed (1–100)
int speedPercent = 50;

// 🔹 Track current positions manually (IMPORTANT for stability)
int rightCurrent = map(rightOpenAngle, 0, 270, 0, 180);
int leftCurrent = map(leftOpenAngle, 0, 270, 0, 180);

void setup() {
  Serial.begin(9600);

  rightMotor.attach(rightMotorPin);
  leftMotor.attach(leftMotorPin);

  // ✅ Set a known starting position (prevents random jump)
  rightMotor.write(rightCurrent);
  leftMotor.write(leftCurrent);

  delay(500); // let servos settle

  Serial.println("Ready:");
  Serial.println("c = close | o = open | sXX = speed (1-100)");
}

void loop() {
  if (Serial.available() > 0) {
    String command = Serial.readStringUntil('\n');
    command.trim();

    Serial.print("Command: ");
    Serial.println(command);

    delay(1000);  // 1-second delay before action

    // 🔹 CLOSE
    if (command == "c") {
      closedPosition();
    } 

    // 🔹 OPEN
    else if (command == "o") {
      openPosition();
    }

    // 🔹 SPEED COMMAND (e.g., s75)
    else if (command.startsWith("s")) {
      int newSpeed = command.substring(1).toInt();

      if (newSpeed >= 1 && newSpeed <= 100) {
        speedPercent = newSpeed;
        Serial.print("Speed set to: ");
        Serial.println(speedPercent);
      } else {
        Serial.println("Invalid speed (1-100)");
      }
    }
  }
}

// 🔹 Convert 1–100 → delay
int getDelayFromSpeed(int speedVal) {
  speedVal = constrain(speedVal, 1, 100);
  return map(speedVal, 1, 100, 50, 2);
}

// 🔹 Smooth movement using tracked positions
void moveServosSmooth(int rightTarget, int leftTarget) {
  int steps = max(abs(rightTarget - rightCurrent), abs(leftTarget - leftCurrent));
  int delayTime = getDelayFromSpeed(speedPercent);

  for (int i = 0; i <= steps; i++) {
    int rightPos = rightCurrent + (rightTarget - rightCurrent) * i / steps;
    int leftPos  = leftCurrent  + (leftTarget  - leftCurrent)  * i / steps;

    rightMotor.write(rightPos);
    leftMotor.write(leftPos);

    delay(delayTime);
  }

  // ✅ Update tracked position
  rightCurrent = rightTarget;
  leftCurrent = leftTarget;
}

void closedPosition() {
  Serial.println("Closing...");

  int leftTarget  = map(leftCloseAngle, 0, 270, 0, 180);
  int rightTarget = map(rightCloseAngle, 0, 270, 0, 180);

  moveServosSmooth(rightTarget, leftTarget);
}

void openPosition() {
  Serial.println("Opening...");

  int leftTarget  = map(leftOpenAngle, 0, 270, 0, 180);
  int rightTarget = map(rightOpenAngle, 0, 270, 0, 180);

  moveServosSmooth(rightTarget, leftTarget);
}