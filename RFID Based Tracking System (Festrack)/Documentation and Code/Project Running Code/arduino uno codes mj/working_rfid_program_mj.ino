#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 10  // SS pin for RFID
#define RST_PIN 9  // RST pin for RFID
#define BUZZER 3   // Buzzer connected to pin 3

MFRC522 mfrc522(SS_PIN, RST_PIN);

void setup() {
    Serial.begin(9600);
    SPI.begin();
    mfrc522.PCD_Init();
    pinMode(BUZZER, OUTPUT);
    Serial.println("Scan your RFID card...");
}

void loop() {
    // Check for a new RFID card
    if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
        return;
    }

    Serial.print("RFID UID: ");
    String uid = "";
    for (byte i = 0; i < mfrc522.uid.size; i++) {
        Serial.print(mfrc522.uid.uidByte[i], HEX);
        uid += String(mfrc522.uid.uidByte[i], HEX);
    }
    Serial.println();

    // **Activate the buzzer for confirmation**
    digitalWrite(BUZZER, HIGH);
    delay(200);
    digitalWrite(BUZZER, LOW);
    delay(100);
    digitalWrite(BUZZER, HIGH);
    delay(200);
    digitalWrite(BUZZER, LOW);

    // Halt the card for the next scan
    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
}

