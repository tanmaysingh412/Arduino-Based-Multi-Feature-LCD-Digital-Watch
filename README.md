# Arduino LCD Digital Watch — RTC and Non-RTC Versions

This repository contains two versions of Tanmay Singh's Arduino LCD watch/clock project.

## Included versions

### 1. Non-RTC software clock

Folder:

```text
Arduino_LCD_Watch_No_RTC/
```

This version uses Arduino's `millis()` function to count seconds.

**Advantages**

- Does not require an RTC module
- Simple and inexpensive
- Good for understanding timing logic

**Limitations**

- Time resets after restart or power loss
- It can slowly drift because it is not a precision real-time clock
- Starting time must be set in the source code before upload

### 2. DS3231 RTC clock

Folder:

```text
Arduino_LCD_Watch_DS3231_RTC/
```

This version reads time from a DS3231 real-time clock module.

**Advantages**

- Retains time after Arduino power loss when the RTC battery is installed
- More accurate than a `millis()` software clock
- Automatically handles the 24-hour time cycle

**Additional requirement**

Install **RTClib by Adafruit** through Arduino IDE's Library Manager.

## Common features

- 16×2 I2C LCD display
- Time in `HH:MM:SS` format
- Rotating names or custom messages
- Short buzzer reminder every minute
- Startup message
- Modular Arduino C/C++ code
- 24-hour clock display

## Hardware

### Non-RTC version

- Arduino Uno or Nano
- 16×2 I2C LCD
- Buzzer
- Breadboard and jumper wires

### RTC version

- Arduino Uno or Nano
- 16×2 I2C LCD
- DS3231 RTC module with backup battery
- Buzzer
- Breadboard and jumper wires

## Arduino Uno/Nano wiring

### I2C LCD

| LCD pin | Arduino |
|---|---|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

### DS3231 RTC

The DS3231 is only required for the RTC version.

| DS3231 pin | Arduino |
|---|---|
| VCC | 5V |
| GND | GND |
| SDA | A4 |
| SCL | A5 |

The LCD and DS3231 can share SDA and SCL because they normally use different I2C addresses.

### Buzzer

| Buzzer pin | Arduino |
|---|---|
| Positive | D8 |
| Negative | GND |

## Required libraries

Both versions:

- `LiquidCrystal_I2C`

RTC version additionally:

- `RTClib` by Adafruit

## Setting the time

### Non-RTC version

Edit these variables before uploading:

```cpp
byte hours = 13;
byte minutes = 33;
byte seconds = 0;
```

### RTC version

The sketch automatically sets the DS3231 from the computer's compilation date and time when the RTC reports that it lost power.

To force a fresh time setting, temporarily change:

```cpp
const bool FORCE_SET_RTC_TO_COMPILE_TIME = true;
```

Upload once, then set it back to `false` and upload again. This prevents every reset from overwriting the RTC time.

## LCD address

Both sketches use:

```cpp
LiquidCrystal_I2C lcd(0x27, 16, 2);
```

If the LCD does not display anything, scan for its I2C address. Some modules use `0x3F`.

## Genuine project description for portfolio

> Developed two versions of an Arduino-based LCD digital watch: a software-clock version using `millis()` and a battery-backed DS3231 RTC version. Implemented 24-hour time display, I2C LCD interfacing, rotating custom messages, buzzer alerts and hardware error handling.

## Author

**Tanmay Singh**
