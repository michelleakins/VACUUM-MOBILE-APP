#include <IRremote.h>

// ---------------- IR ----------------
const int RECV_PIN = 3;

// ---------------- Motors ----------------
const int backleft1 = 4;
const int mbackleft2 = 5;
const int backright1 = 8;
const int backright2 = 9;
const int frontleft1 = 6;
const int frontleft2 = 7;
const int frontright1 = 10;
const int frontright2 = 11;

const int opendoors1 = 12;
const int opendoors2 = 13;

// -------- BUTTON (replaces ultrasonic)
int buttonpin = A5;
int buttonstate = 0;

// -------------- Logic --------------
int currentCommand = 0;
bool doorClosing = false;
bool motorsRunning = false;

// ---------------- Setup ----------------
void setup() {
  Serial.begin(9600);
  IrReceiver.begin(RECV_PIN, ENABLE_LED_FEEDBACK);

  pinMode(backleft1, OUTPUT);
  pinMode(mbackleft2, OUTPUT);
  pinMode(backright1, OUTPUT);
  pinMode(backright2, OUTPUT);
  pinMode(frontleft1, OUTPUT);
  pinMode(frontleft2, OUTPUT);
  pinMode(frontright1, OUTPUT);
  pinMode(frontright2, OUTPUT);

  pinMode(opendoors1, OUTPUT);
  pinMode(opendoors2, OUTPUT);

  // ---- BUTTON SETUP ----
  pinMode(buttonpin, INPUT);

  stopMotors();
  Serial.println("SYSTEM READY");
}

// ---------------- Loop ----------------
void loop() {

  // ------------------------------
  // BUTTON CHECK (replaces ultrasonic)
  // ------------------------------
  buttonstate = analogRead(buttonpin);

  if (doorClosing) {
    if (buttonstate > 200) {
      // STOP DOOR IMMEDIATELY
      digitalWrite(opendoors1, LOW);
      digitalWrite(opendoors2, LOW);
      Serial.println("BUTTON STOP - DOOR STOPPED");
      doorClosing = false;
    } else {
      // keep closing
      digitalWrite(opendoors1, LOW);
      digitalWrite(opendoors2, HIGH);
    }
  }

  // ----------------------------------------
  // IR SIGNAL DETECTION
  // ----------------------------------------
  if (IrReceiver.decode()) {

    bool isRepeat = IrReceiver.decodedIRData.flags & IRDATA_FLAGS_IS_REPEAT;

    if (!isRepeat) {
      int cmd = IrReceiver.decodedIRData.command;
      Serial.print("CMD: ");
      Serial.println(cmd);

      currentCommand = cmd;

      // ----- TRASH PIECE PICKED UP (CMD 66) -----
      if (cmd == 66) {
        Serial.println("TRASH");
        doorOpen1Second();
        doorClosing = false;
      }

      // ----- LOAD PICKED UP (CMD 82) -----
      if (cmd == 82) {
        Serial.println("LOAD");
        doorOpen1Second();
        doorClosing = false;
      }

      // ----- START DOOR CLOSING -----
      if (cmd == 74) {
        Serial.println("STARTING DOOR CLOSE MODE");
        doorClose();
        doorClosing = true;   // button will stop it
      }
    }

    IrReceiver.resume();
  }

  // ----------------------------------------
  // 3. DRIVE MOTOR CONTROL
  // ----------------------------------------
  switch (currentCommand) {
    case 24: moveForward(); break;
    case 28: moveBackward(); break;
    case 8:  turnLeft();    break;
    case 90: turnRight();   break;
    default: stopMotors();  break;
  }
}

// --------- DOOR FUNCTIONS ---------
void doorOpen1Second() {
  Serial.println("DOOR OPENING 1 SECOND");
  digitalWrite(opendoors1, HIGH);
  digitalWrite(opendoors2, LOW);
  delay(1000);
  digitalWrite(opendoors1, LOW);
  digitalWrite(opendoors2, LOW);
}

void doorClose() {
  Serial.println("DOOR CLOSING 1 SECOND");
  digitalWrite(opendoors1, LOW);
  digitalWrite(opendoors2, HIGH);
  delay(1000);
  digitalWrite(opendoors1, LOW);
  digitalWrite(opendoors2, LOW);
}

// --------- DRIVE FUNCTIONS ---------
void moveForward() {
  digitalWrite(backleft1, HIGH);
  digitalWrite(mbackleft2, LOW);
  digitalWrite(backright1, HIGH);
  digitalWrite(backright2, LOW);
  digitalWrite(frontleft1, HIGH);
  digitalWrite(frontleft2, LOW);
  digitalWrite(frontright1, HIGH);
  digitalWrite(frontright2, LOW);
  delay(1000);
}

void moveBackward() {
  digitalWrite(backleft1, LOW);
  digitalWrite(mbackleft2, HIGH);
  digitalWrite(backright1, LOW);
  digitalWrite(backright2, HIGH);
  digitalWrite(frontleft1, LOW);
  digitalWrite(frontleft2, HIGH);
  digitalWrite(frontright1, LOW);
  digitalWrite(frontright2, HIGH);
  delay(1000);
}

void turnLeft() {
  digitalWrite(backleft1, LOW);
  digitalWrite(mbackleft2, LOW);
  digitalWrite(frontleft1, LOW);
  digitalWrite(frontleft2, LOW);
  digitalWrite(backright1, HIGH);
  digitalWrite(backright2, LOW);
  digitalWrite(frontright1, HIGH);
  digitalWrite(frontright2, LOW);
  delay(1000);
}

void turnRight() {
  digitalWrite(backleft1, HIGH);
  digitalWrite(mbackleft2, LOW);
  digitalWrite(frontleft1, HIGH);
  digitalWrite(frontleft2, LOW);
  digitalWrite(backright1, LOW);
  digitalWrite(backright2, LOW);
  digitalWrite(frontright1, LOW);
  digitalWrite(frontright2, LOW);
  delay(1000);
}

void stopMotors() {
  digitalWrite(backleft1, LOW);
  digitalWrite(mbackleft2, LOW);
  digitalWrite(backright1, LOW);
  digitalWrite(backright2, LOW);
  digitalWrite(frontleft1, LOW);
  digitalWrite(frontleft2, LOW);
  digitalWrite(frontright1, LOW);
  digitalWrite(frontright2, LOW);
}
