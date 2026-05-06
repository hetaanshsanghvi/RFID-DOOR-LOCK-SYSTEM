#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

#define SS_PIN 10
#define RST_PIN 9
#define SERVO_PIN 7
#define BUZZER_PIN 6

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo doorServo;

String allowedUIDs[] = { };// add your keycard/device UIDs

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Scan your card");
  lcd.setCursor(0, 1);
  lcd.print("to unlock door");

  doorServo.attach(SERVO_PIN);
  doorServo.write(0);  // Locked position

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
}

// ✅ Success beep
void successBeep() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(100);
  digitalWrite(BUZZER_PIN, LOW);
}

// ❌ Error beep (3 short beeps)
void errorBeep() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(150);
    digitalWrite(BUZZER_PIN, LOW);
    delay(150);
  }
}

// 🚪 Open & close door
void openDoor() {
  Serial.print("Door unlocking...");
  doorServo.write(90); // Open
  delay(3000);         // Keep open for 3s
  Serial.print("Door locking...");
  doorServo.write(0);  // Lock
  delay(500);          // Allow time to lock
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
    return;

  String uidStr = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    char buffer[3];
    sprintf(buffer, "%02X", rfid.uid.uidByte[i]);
    uidStr += buffer;
  }

  Serial.print("Scanned UID: ");
  Serial.println(uidStr);

  bool accessGranted = false;

  for (String uid : allowedUIDs) {
    if (uidStr == uid) {
      accessGranted = true;
      break;
    }
  }

  lcd.clear();
  if (accessGranted) {
    lcd.setCursor(0, 0);
    lcd.print("Access Granted");
    lcd.setCursor(0, 1);
    lcd.print("Door Opened");
    successBeep();
    openDoor();
  } else {
    lcd.setCursor(0, 0);
    lcd.print("Access Denied");
    lcd.setCursor(0, 1);
    lcd.print("Invalid Card");
    errorBeep();
    doorServo.write(0); // Ensure it's locked
    delay(3000);
  }

  // Reset message
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scan your card");
  lcd.setCursor(0, 1);
  lcd.print("to unlock door");

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}
