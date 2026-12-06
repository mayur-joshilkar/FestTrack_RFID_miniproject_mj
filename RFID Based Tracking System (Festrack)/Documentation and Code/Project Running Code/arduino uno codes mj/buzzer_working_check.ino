#define BUZZER 3

void setup() {
    pinMode(BUZZER, OUTPUT);
}

void loop() {
    digitalWrite(BUZZER, HIGH);
    delay(500);  // Buzzer ON for 500ms
    digitalWrite(BUZZER, LOW);
    delay(500);  // Buzzer OFF for 500ms
}
