#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define SOUND_SENSOR A0
#define THRESHOLD 200   // Adjust based on environment

LiquidCrystal_I2C lcd(0x27, 16, 2);  // 0x27 or 0x3F depending on your LCD

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Library Monitor");
  delay(2000);
}

void loop() {
  int soundLevel = analogRead(SOUND_SENSOR);  // Read from A0
  Serial.println(soundLevel);  // For debugging

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Noise Level:");
  lcd.setCursor(0,1);
  lcd.print(soundLevel);

  if (soundLevel > THRESHOLD) {
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Too Noisy !!!");
    Serial.println("Noise threshold exceeded!");
    delay(3000); // Show warning for 3s
  }

  delay(500);
}
