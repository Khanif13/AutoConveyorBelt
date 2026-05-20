#define BLYNK_TEMPLATE_ID "TMPL6dkBghRPq"
#define BLYNK_TEMPLATE_NAME "Smart Conveyor"
#define BLYNK_AUTH_TOKEN "DyjW_0UQyFJkTMjBmPZYMZt1pF_qMtff"

// --------------------------------------------------

#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

char ssid[] = "Xiaomi 14T Pro";
char pass[] = "12345678";

LiquidCrystal_I2C lcd(0x27, 16, 2); 
const int sensorPin = 15; 

int objectCount = 0;
int currentState = 1;     
int previousState = 1;    

void setup() {
  Serial.begin(115200); 
  pinMode(sensorPin, INPUT);

  lcd.init();           
  lcd.backlight();      

  lcd.setCursor(0, 0);
  lcd.print("Connecting WiFi.");
  
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Total Barang:");
  updateLCD(); 
}

void loop() {
  Blynk.run(); 

  currentState = digitalRead(sensorPin);

  if (currentState != previousState) {
    if (currentState == LOW) { 
      objectCount++; 
      
      Serial.print("Barang terdeteksi! Total: ");
      Serial.println(objectCount);
      
      updateLCD(); 
      
      Blynk.virtualWrite(V0, objectCount);
    }
    delay(50); 
  }
  previousState = currentState;
}

void updateLCD() {
  lcd.setCursor(0, 1);
  lcd.print("Count: ");
  lcd.print(objectCount);
  lcd.print("       "); 
}