/*
  Arduino LCD Digital Watch — Non-RTC Version
  Author: Tanmay Singh

  Hardware:
  - Arduino Uno/Nano
  - 16x2 I2C LCD
  - Buzzer on digital pin 8

  Important:
  This version uses millis() as a software clock.
  Time resets whenever the Arduino loses power or restarts.
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

const byte BUZZER_PIN = 8;

const unsigned long ONE_SECOND = 1000UL;
const unsigned long MESSAGE_INTERVAL = 30000UL; // 30 seconds
const unsigned long BUZZER_INTERVAL = 60000UL;  // 60 seconds

unsigned long lastClockTick = 0;
unsigned long lastMessageChange = 0;
unsigned long lastBuzzerAlert = 0;

// Set the initial time before uploading.
byte hours = 13;
byte minutes = 33;
byte seconds = 0;

const char* messages[] = {
  "Made by Tanmay",
  "Anand Sir",
  "Himanshu Sir",
  "Gopal Sir"
};

const byte MESSAGE_COUNT = sizeof(messages) / sizeof(messages[0]);
byte currentMessage = 0;

void setup() {
  lcd.init();
  lcd.backlight();

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  lcd.setCursor(0, 0);
  lcd.print("System Starting");
  lcd.setCursor(0, 1);
  lcd.print("Please wait...");
  delay(1500);
  lcd.clear();

  displayMessage();
  displayTime();

  const unsigned long now = millis();
  lastClockTick = now;
  lastMessageChange = now;
  lastBuzzerAlert = now;
}

void loop() {
  const unsigned long currentMillis = millis();

  // Update the software clock once per second.
  // The while loop catches up if a short delay occurs.
  while (currentMillis - lastClockTick >= ONE_SECOND) {
    lastClockTick += ONE_SECOND;
    updateSoftwareClock();
    displayTime();
  }

  // Change the top-row message every 30 seconds.
  if (currentMillis - lastMessageChange >= MESSAGE_INTERVAL) {
    lastMessageChange += MESSAGE_INTERVAL;
    currentMessage = (currentMessage + 1) % MESSAGE_COUNT;
    displayMessage();
  }

  // Short reminder beep every minute.
  if (currentMillis - lastBuzzerAlert >= BUZZER_INTERVAL) {
    lastBuzzerAlert += BUZZER_INTERVAL;
    beepBuzzer();
  }
}

void updateSoftwareClock() {
  seconds++;

  if (seconds >= 60) {
    seconds = 0;
    minutes++;
  }

  if (minutes >= 60) {
    minutes = 0;
    hours++;
  }

  if (hours >= 24) {
    hours = 0;
  }
}

void displayTime() {
  char timeText[17];

  snprintf(
    timeText,
    sizeof(timeText),
    "Time: %02u:%02u:%02u",
    hours,
    minutes,
    seconds
  );

  clearLcdRow(1);
  lcd.setCursor(0, 1);
  lcd.print(timeText);
}

void displayMessage() {
  clearLcdRow(0);
  lcd.setCursor(0, 0);
  lcd.print(messages[currentMessage]);
}

void clearLcdRow(byte row) {
  lcd.setCursor(0, row);
  lcd.print("                ");
}

void beepBuzzer() {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(200);
  digitalWrite(BUZZER_PIN, LOW);
}
