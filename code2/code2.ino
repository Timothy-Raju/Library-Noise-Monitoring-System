#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SOUND_SENSOR A0
#define THRESHOLD 200   // Adjust this based on your environment
#define LED_PIN 7       // LED connected to pin 7

LiquidCrystal_I2C lcd(0x27, 16, 2);  // LCD address (0x27 or 0x3F usually)

// ------------------- SETUP -------------------
void setup() {
  Serial.begin(9600);

  // LCD setup
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Library Monitor");
  delay(2000);
  lcd.clear();

  // LED setup
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW); // Start with LED OFF
}

// ------------------- LOOP -------------------
void loop() {
  int soundLevel = analogRead(SOUND_SENSOR);  // Read sound level
  Serial.println(soundLevel);                 // Debugging in Serial Monitor

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Noise Level:");
  lcd.setCursor(0, 1);
  lcd.print(soundLevel);

  if (soundLevel > THRESHOLD) {
    // Too noisy → Show warning + Turn LED ON
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Too Noisy !!!");
    Serial.println("Noise threshold exceeded!");
    digitalWrite(LED_PIN, HIGH);  // LED ON
    delay(3000); // Keep warning for 3s
  } else {
    digitalWrite(LED_PIN, LOW);   // LED OFF
  }

  delay(500);
}
