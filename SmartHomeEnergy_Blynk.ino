#define BLYNK_TEMPLATE_ID "YOUR_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "Smart Home Energy"
#define BLYNK_AUTH_TOKEN "YOUR_AUTH_TOKEN"
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const int PIR_PIN = 27;
const int RELAY_PIN = 26;
const int ACS_PIN = 34;
const int ZMPT_PIN = 35;
const int BOARD_LED = 2;

const unsigned long OFF_DELAY_MS = 30000;
unsigned long lastMotionTime = 0;
bool bulbOn = false;
bool manualMode = false;
double energyWh = 0;
unsigned long lastEnergyTime = 0;

float readRmsVoltage() {
  long sum = 0;
  const int samples = 500;
  for (int i = 0; i < samples; i++) {
    int raw = analogRead(ZMPT_PIN);
    long centered = raw - 2048;
    sum += centered * centered;
    delayMicroseconds(200);
  }
  float rmsCounts = sqrt((float)sum / samples);
  return rmsCounts * 0.85;
}

float readRmsCurrent() {
  long sum = 0;
  const int samples = 500;
  for (int i = 0; i < samples; i++) {
    int raw = analogRead(ACS_PIN);
    long centered = raw - 3100;
    sum += centered * centered;
    delayMicroseconds(200);
  }
  float rmsCounts = sqrt((float)sum / samples);
  float rmsVolts = rmsCounts * 3.3 / 4095.0;
  float current = rmsVolts / 0.185;
  if (current < 0.03) current = 0;
  return current;
}

void setBulb(bool on) {
  bulbOn = on;
  digitalWrite(RELAY_PIN, on ? LOW : HIGH);
  digitalWrite(BOARD_LED, on ? HIGH : LOW);
}

BLYNK_WRITE(V0) {
  int value = param.asInt();
  manualMode = (value == 1);
  setBulb(value == 1);
  if (value == 1) lastMotionTime = millis();
}

void setup() {
  pinMode(PIR_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BOARD_LED, OUTPUT);
  analogReadResolution(12);
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Home");
  lcd.setCursor(0, 1);
  lcd.print("Energy System");
  delay(2000);
  setBulb(false);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  lastEnergyTime = millis();
}

void loop() {
  Blynk.run();
  bool motion = digitalRead(PIR_PIN) == HIGH;
  if (!manualMode && motion) {
    lastMotionTime = millis();
    if (!bulbOn) setBulb(true);
  }
  if (!manualMode && bulbOn && millis() - lastMotionTime > OFF_DELAY_MS) {
    setBulb(false);
  }
  float voltage = bulbOn ? readRmsVoltage() : 0;
  float current = bulbOn ? readRmsCurrent() : 0;
  float power = voltage * current;
  unsigned long now = millis();
  energyWh += power * (now - lastEnergyTime) / 3600000.0;
  lastEnergyTime = now;
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(bulbOn ? "Bulb: ON " : "Bulb: OFF");
  lcd.print(power, 1);
  lcd.print("W");
  lcd.setCursor(0, 1);
  lcd.print(voltage, 0);
  lcd.print("V ");
  lcd.print(current, 2);
  lcd.print("A ");
  lcd.print(energyWh, 2);
  lcd.print("Wh");
  Blynk.virtualWrite(V1, voltage);
  Blynk.virtualWrite(V2, current);
  Blynk.virtualWrite(V3, power);
  Blynk.virtualWrite(V4, energyWh);
  Blynk.virtualWrite(V5, motion ? 1 : 0);
  Blynk.virtualWrite(V6, bulbOn ? 1 : 0);
  delay(1000);
}
