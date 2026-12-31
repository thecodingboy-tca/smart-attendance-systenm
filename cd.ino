#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// RFID CONNECTIONS
#define SS_PIN 10
#define RST_PIN 9

// LED AND BUZZER PINS
#define GREEN_LED 4
#define RED_LED 5
#define BUZZER 6

// LCD ADDRESS
LiquidCrystal_I2C lcd(0x27, 16, 2);

// RFID OBJECT
MFRC522 rfid(SS_PIN, RST_PIN);

// STUDENT DATABASE
String studentUID[] = {
  "8AD3904F","8985F43C"
};

// STUDENT NAMES
String studentName[] = {"RAJ","RAJA",};

// TOTAL STUDENTS
const int totalStudents = 2;

// ATTENDANCE STATUS
bool attendance[totalStudents] = { false, false};

int attendanceCount = 0;


// SUCCESS BUZZER
void successBeep() {
  digitalWrite(BUZZER, HIGH);
  delay(200);
  digitalWrite(BUZZER, LOW);
}

// ERROR BUZZER
void errorBeep(int times) {

  for (int i = 0; i < times; i++) {

    digitalWrite(BUZZER, HIGH);
    delay(150);

    digitalWrite(BUZZER, LOW);
    delay(150);
  }
}


// SETUP
void setup() {

  Serial.begin(9600);

  // LED AND BUZZER SETUP
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);

  // LCD SETUP
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("RFID ATTENDANCE");

  lcd.setCursor(0, 1);
  lcd.print("Initializing...");

  // RFID SETUP
  SPI.begin();
  rfid.PCD_Init();

  delay(1500);

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("System Ready!");

  lcd.setCursor(0, 1);
  lcd.print("Scan Your Card");

  Serial.println("==========================");
  Serial.println("RFID ATTENDANCE SYSTEM");
  Serial.println("Arduino UNO R3");
  Serial.println("==========================");
  Serial.println("System Ready!");
  Serial.println("Scan Your Card");
}
// MAIN LOOP
void loop() {
  // CHECK RFID CARD
  if (!rfid.PICC_IsNewCardPresent()) {
    return;
  }

  if (!rfid.PICC_ReadCardSerial()) {
    return;
  }

  // READ UID
  String scannedUID = "";

  for (byte i = 0; i < rfid.uid.size; i++) {

    if (rfid.uid.uidByte[i] < 0x10) {
      scannedUID += "0";
    }

    scannedUID += String(
      rfid.uid.uidByte[i], HEX
    );
  }
  scannedUID.toUpperCase();

  Serial.println();
  Serial.println("CARD DETECTED!");

  Serial.print("UID: ");
  Serial.println(scannedUID);

  bool studentFound = false;

  // SEARCH STUDENT DATABASE
  for (int i = 0; i < totalStudents; i++) {

    if (scannedUID == studentUID[i]) {

      studentFound = true;

      Serial.print("Student: ");
      Serial.println(studentName[i]);

      // DUPLICATE ATTENDANCE CHECK
      if (attendance[i] == false) {

        attendance[i] = true;
        attendanceCount++;

        // GREEN LED ON
        digitalWrite(GREEN_LED, HIGH);
        digitalWrite(RED_LED, LOW);

        // BUZZER
        successBeep();

        // LCD DISPLAY
        lcd.clear();

        lcd.setCursor(0, 0);
        lcd.print("Welcome ");
        lcd.print(studentName[i]);

        lcd.setCursor(0, 1);
        lcd.print("P:");
        lcd.print(attendanceCount);

        lcd.print(" A:");
        lcd.print(totalStudents - attendanceCount);

        Serial.println("Attendance: PRESENT");
        Serial.println("Attendance Marked!");

      }

      else {

        // DUPLICATE ENTRY
        digitalWrite(GREEN_LED, LOW);
        digitalWrite(RED_LED, HIGH);

        errorBeep(2);

        lcd.clear();

        lcd.setCursor(0, 0);
        lcd.print(studentName[i]);

        lcd.setCursor(0, 1);
        lcd.print("Already Marked");

        Serial.println("Attendance: ALREADY MARKED");
        Serial.println("Duplicate Entry Not Allowed!");

      }

      break;
    }
  }

  // UNKNOWN CARD
  if (studentFound == false) {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);

    errorBeep(3);

    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("Unknown Card!");

    lcd.setCursor(0, 1);
    lcd.print("Access Denied");

    Serial.println("UNKNOWN CARD!");
    Serial.println("Student Not Registered.");

  }

  // ATTENDANCE SUMMARY
  Serial.println("--------------------------");

  Serial.print("Total Students: ");
  Serial.println(totalStudents);

  Serial.print("Present: ");
  Serial.println(attendanceCount);

  Serial.print("Absent: ");
  Serial.println(totalStudents - attendanceCount);

  Serial.println("--------------------------");

  // STOP RFID COMMUNICATION
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(2000);

  // TURN OFF LEDS
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  // RETURN TO HOME SCREEN
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("RFID Attendance");

  lcd.setCursor(0, 1);
  lcd.print("Scan Your Card");

  delay(500);

}
