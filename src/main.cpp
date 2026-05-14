#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <HX711.h>
#include <ESP32Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
HX711 scale;
Servo sorterServo; 

// Konfigurasi Pin
const int LOADCELL_DOUT_PIN = 32;
const int LOADCELL_SCK_PIN = 33;
const int SENSOR_PIN = 18; 
const int RESET_PIN = 19;  
const int ESTOP_PIN = 13;  
const int POT_PIN = 34;    
const int BUZZER_PIN = 25; 
const int LED_CONVEYOR = 2; 
const int SERVO_PIN = 26; // Pin untuk Servo

// Variabel Global
volatile int objectCount = 0;
volatile bool emergencyMode = false;
float currentWeight = 0.0;
float calFactor = 420.0;

void IRAM_ATTR countObject() {
  static unsigned long lastInterruptTime = 0;
  if (!emergencyMode && (millis() - lastInterruptTime > 250)) {
    objectCount++;
    lastInterruptTime = millis();
  }
}

void IRAM_ATTR handleEStop() {
  emergencyMode = true;
}

void setup() {
  Serial.begin(115200);
  
  lcd.init();
  lcd.backlight();
  
  scale.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);
  scale.set_scale(calFactor);
  scale.tare(); 

  // Init Servo
  sorterServo.attach(SERVO_PIN);
  sorterServo.write(0); // Posisi awal (standby)

  pinMode(SENSOR_PIN, INPUT_PULLUP);
  pinMode(RESET_PIN, INPUT_PULLUP);
  pinMode(ESTOP_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_CONVEYOR, OUTPUT);
  
  attachInterrupt(digitalPinToInterrupt(SENSOR_PIN), countObject, FALLING);
  attachInterrupt(digitalPinToInterrupt(ESTOP_PIN), handleEStop, FALLING);

  lcd.setCursor(0,0); lcd.print("SMART CONVEYOR");
  lcd.setCursor(0,1); lcd.print("V5.0 READY!");
  delay(2000);
  lcd.clear();
}

void loop() {
  if (emergencyMode) {
    digitalWrite(LED_CONVEYOR, LOW);
    digitalWrite(BUZZER_PIN, HIGH);
    sorterServo.write(0); 
    lcd.setCursor(0,0); lcd.print("!!! EMERGENCY !!!");
    if (digitalRead(RESET_PIN) == LOW) {
      emergencyMode = false;
      objectCount = 0;
      digitalWrite(BUZZER_PIN, LOW);
      lcd.clear();
    }
    return;
  }

  // Baca Load Cell
  if (scale.is_ready()) {
    currentWeight = scale.get_units(1);
    if (currentWeight < 0.5) currentWeight = 0.0;
  }

  // Baca Target
  static int target = 5;
  if (objectCount == 0) target = map(analogRead(POT_PIN), 0, 4095, 1, 50);

  // LOGIKA SORTIR / FINISH
  if (objectCount >= target) {
    digitalWrite(LED_CONVEYOR, LOW);
    lcd.setCursor(0,0); lcd.print("DONE! SORTING...");
    
    // Gerakkan Servo untuk mendorong barang
    sorterServo.write(90); 
    digitalWrite(BUZZER_PIN, HIGH);
    delay(2000); // Tunggu proses dorong
    
    sorterServo.write(0); // Balik standby
    digitalWrite(BUZZER_PIN, LOW);
    
    // Reset hitungan otomatis setelah sortir (opsional)
    // objectCount = 0; 
  } else {
    digitalWrite(LED_CONVEYOR, HIGH);
    digitalWrite(BUZZER_PIN, LOW);
    sorterServo.write(0);
    
    lcd.setCursor(0,0);
    lcd.print("RUN W:"); lcd.print(currentWeight,1); lcd.print("g  ");
  }

  lcd.setCursor(0,1);
  lcd.print("Qty:"); lcd.print(objectCount);
  lcd.print("/"); lcd.print(target);
  lcd.print("   Tgt Ok");

  if (digitalRead(RESET_PIN) == LOW) {
    objectCount = 0;
    scale.tare();
    lcd.clear();
    delay(500);
  }

  delay(50);
}