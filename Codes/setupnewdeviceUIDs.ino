#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10   // SDA pin of RFID
#define RST_PIN 9   // RST pin of RFID

MFRC522 rfid(SS_PIN, RST_PIN);  // Create MFRC522 instance
LiquidCrystal_I2C lcd(0x27, 16, 2); // LCD address 0x27, 16 chars, 2 lines

void setup() {
  Serial.begin(9600);
  SPI.begin();         // Init SPI bus
  rfid.PCD_Init();     // Init MFRC522
  lcd.init();          // Init LCD
  lcd.backlight();     // Turn on backlight

  lcd.setCursor(0, 0);
  lcd.print("Scan your card");
}

void loop() {
  // Look for new cards
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial())
    return;

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Card UID:");

  Serial.print("Card UID: ");
  String uidStr = "";

  for (byte i = 0; i < rfid.uid.size; i++) {
    char hexChar[3];
    sprintf(hexChar, "%02X", rfid.uid.uidByte[i]);
    uidStr += hexChar;
    Serial.print(hexChar);
    Serial.print(" ");
  }

  Serial.println();
  lcd.setCursor(0, 1);
  lcd.print(uidStr);  // Print UID on LCD

  delay(2000); // Wait before next scan
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Scan your card");

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}
//new nfc and rfid uid