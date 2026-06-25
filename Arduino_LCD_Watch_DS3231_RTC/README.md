# DS3231 RTC Arduino LCD Watch

Open `Arduino_LCD_Watch_DS3231_RTC.ino` in Arduino IDE.

Install:

- LiquidCrystal_I2C
- RTClib by Adafruit

The DS3231 and LCD share SDA and SCL. On Arduino Uno/Nano these pins are A4 and A5.

Install a working backup battery in the DS3231 module so it retains time while the Arduino is powered off.
