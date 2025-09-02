#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);  

#define trigPin 9
#define echoPin 10
#define buzzerPin 11
#define redLED 2
#define yellowLED 3
#define greenLED 4

void setup() {
  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(redLED, OUTPUT);
  pinMode(yellowLED, OUTPUT);
  pinMode(greenLED, OUTPUT);

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print(" Water Level ");
}

void loop() {
  long duration;
  float distance;
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);
  distance = (duration * 0.0343) / 2; 
  Serial.println(distance);
  float waterLevel = 12 - distance;
  if(waterLevel < 0) waterLevel = 0;
  if(waterLevel > 12) waterLevel = 12;
  float waterlvl = waterLevel * 8.33;
  Serial.print("Water Level: ");
  Serial.print(waterlvl);
  Serial.println("%");
  lcd.setCursor(0, 1);
  lcd.print("Level: ");
  lcd.print((int)waterLevel);
  lcd.print(" %   ");

  if(waterLevel < 3) {
    digitalWrite(redLED, HIGH);
    digitalWrite(yellowLED, LOW);
    digitalWrite(greenLED, LOW);
    digitalWrite(buzzerPin, HIGH); 
  }
  else if(waterLevel >= 3 && waterLevel <= 9) {
    digitalWrite(redLED, LOW);
    digitalWrite(yellowLED, HIGH);
    digitalWrite(greenLED, LOW);
    digitalWrite(buzzerPin, LOW);
  }
  else if(waterLevel > 9) {
    digitalWrite(redLED, LOW);
    digitalWrite(yellowLED, LOW);
    digitalWrite(greenLED, HIGH);
    digitalWrite(buzzerPin, HIGH); 
  }

  delay(1000);
}
