/*
  Arduino LCD Digital Watch — DS3231 RTC Version
  Author: Tanmay Singh

  Hardware:
  - Arduino Uno/Nano
  - 16x2 I2C LCD
  - DS3231 RTC module with backup battery
  - Buzzer on digital pin 8

  Required libraries:
  - LiquidCrystal_I2C
  - RTClib by Adafruit

  The LCD and DS3231 share the Arduino I2C pins.
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <RTClib.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
RTC_DS3231 rtc;

const byte BUZZER_PIN = 8;

// Set true only when you intentionally want to overwrite the RTC
// with the sketch compilation date/time. Set it back to false afterward.
const bool FORCE_SET_RTC_TO_COMPILE_TIME = false;

const unsigned long DISPLAY_REFRESH_INTERVAL = 250UL;
const unsigned long MESSAGE_INTERVAL = 30000UL;

unsigned long lastDisplayRefresh = 0;
unsigned long lastMessageChange = 0;

const char* messages[] = {
  "Made by Tanmay",
  "Anand Sir",
  "Himanshu Sir",
  "Gopal Sir"
};

const byte MESSAGE_COUNT = sizeof(messages) / sizeof(messages[0]);
byte currentMessage = 0;

// Used to ensure the buzzer sounds only once at the start of each minute.
int lastBeepMinute = -1;

void setup() {
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  lcd.setCursor(0, 0);
  lcd.print("Starting RTC...");
  lcd.setCursor(0, 1);
  lcd.print("Please wait...");

  if (!rtc.begin()) {
    showFatalError("RTC not found");
  }

  // Set time automatically only if the RTC lost power,
  // or when FORCE_SET_RTC_TO_COMPILE_TIME is deliberately enabled.
  if (FORCE_SET_RTC_TO_COMPILE_TIME || rtc.lostPower()) {
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }

  delay(1200);
  lcd.clear();

  displayMessage();
  displayRtcTime();

  const unsigned long now = millis();
  lastDisplayRefresh = now;
  lastMessageChange = now;
}

void loop() {
  const unsigned long currentMillis = millis();

  // Read and display real time from the DS3231.
  if (currentMillis - lastDisplayRefresh >= DISPLAY_REFRESH_INTERVAL) {
    lastDisplayRefresh = currentMillis;
    displayRtcTime();
    handleMinuteBuzzer();
  }

  // Change the top-row message every 30 seconds.
  if (currentMillis - lastMessageChange >= MESSAGE_INTERVAL) {
    lastMessageChange += MESSAGE_INTERVAL;
    currentMessage = (currentMessage + 1) % MESSAGE_COUNT;
    displayMessage();
  }
}

void displayRtcTime() {
  const DateTime now = rtc.now();
  char timeText[17];

  snprintf(
    timeText,
    sizeof(timeText),
    "Time: %02d:%02d:%02d",
    now.hour(),
    now.minute(),
    now.second()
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

void handleMinuteBuzzer() {
  const DateTime now = rtc.now();

  // Beep once when a new minute starts.
  if (now.second() == 0 && now.minute() != lastBeepMinute) {
    lastBeepMinute = now.minute();
    beepBuzzer();
  }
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

void showFatalError(const char* message) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(message);
  lcd.setCursor(0, 1);
  lcd.print("Check wiring");

  Serial.println(message);

  while (true) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(100);
    digitalWrite(BUZZER_PIN, LOW);
    delay(900);
  }
}
