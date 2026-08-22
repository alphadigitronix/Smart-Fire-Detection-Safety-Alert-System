# 🔥 Smart Fire Detection & Safety Alert System

A beginner-friendly Arduino project that detects fire using a **Flame Sensor** and monitors temperature using a **DHT11 sensor**.

When a flame or unusually high temperature is detected, the Arduino activates a **buzzer, red LED, relay module, and servo motor** while displaying the fire warning on an **I2C LCD**.

This project is designed for students using the **ADS Arduino Inventor Kit**.

---

## 📌 Project Overview

The **Smart Fire Detection & Safety Alert System** is an Arduino-based safety monitoring project.

The Flame Sensor is used to detect the presence of a flame. The DHT11 sensor monitors the surrounding temperature.

Under normal conditions, the system displays the temperature and safety status on the LCD.

When a flame is detected or the temperature exceeds the predefined safety limit, the Arduino enters **Fire Alert Mode**.

During Fire Alert Mode:

* 🔴 Red LED turns ON
* 🟢 Green LED turns OFF
* 🔊 Buzzer sounds
* ⚡ Relay module activates
* 🔄 Servo motor moves to the safety position
* 📺 LCD displays a fire warning

This project demonstrates how sensors can be combined with multiple output devices to create a basic safety automation system.

> ⚠️ **Safety Note:** The relay in this student project should only be used with low-voltage demonstration loads. Do not connect mains electricity unless you are qualified to work with mains systems and have appropriate protection.

---

# 🎯 Objectives

By completing this project, students will learn:

* Flame detection
* Temperature measurement using DHT11
* Digital sensor input
* Servo motor control
* Relay module control
* I2C LCD programming
* LED control
* Buzzer control
* Conditional decision-making
* Basic safety automation
* Combining multiple sensors and actuators

---

# 🧰 Components Required

| Component            |    Quantity |
| -------------------- | ----------: |
| Arduino UNO          |           1 |
| Breadboard           |           1 |
| USB Cable            |           1 |
| Flame Sensor Module  |           1 |
| DHT11 Sensor         |           1 |
| Servo Motor SG90     |           1 |
| Relay Module         |           1 |
| I2C LCD Display 16×2 |           1 |
| Green LED            |           1 |
| Red LED              |           1 |
| Buzzer               |           1 |
| 220Ω Resistor        |           2 |
| Jumper Wires         | As required |

---

# 🔌 Circuit Connections

## 1. Flame Sensor

Use the **digital output (DO)** of the Flame Sensor module.

| Flame Sensor Pin | Arduino UNO |
| ---------------- | ----------- |
| VCC              | 5V          |
| GND              | GND         |
| DO               | D2          |

> **Note:** Many flame sensor modules output `LOW` when a flame is detected. The exact logic can vary by module.

---

## 2. DHT11 Sensor

| DHT11 Pin | Arduino UNO |
| --------- | ----------- |
| VCC       | 5V          |
| GND       | GND         |
| DATA      | D3          |

> This connection assumes a 3-pin DHT11 module. If using a bare 4-pin DHT11 sensor, follow the manufacturer's recommended pull-up resistor arrangement.

---

## 3. Green LED

| LED Pin     | Arduino UNO              |
| ----------- | ------------------------ |
| Anode (+)   | D4 through 220Ω resistor |
| Cathode (-) | GND                      |

The green LED indicates the **normal/safe condition**.

---

## 4. Red LED

| LED Pin     | Arduino UNO              |
| ----------- | ------------------------ |
| Anode (+)   | D5 through 220Ω resistor |
| Cathode (-) | GND                      |

The red LED indicates a **fire alert condition**.

---

## 5. Servo Motor SG90

| Servo Wire | Arduino UNO |
| ---------- | ----------- |
| Signal     | D6          |
| VCC        | 5V          |
| GND        | GND         |

The servo moves when the system enters fire alert mode.

> **Note:** If the servo causes Arduino resets or unstable operation, use a suitable regulated external 5V supply and connect the external supply GND to Arduino GND.

---

## 6. Relay Module

| Relay Pin | Arduino UNO |
| --------- | ----------- |
| VCC       | 5V          |
| GND       | GND         |
| IN        | D7          |

The relay is used as a demonstration output for activating an external **low-voltage safety device**.

---

## 7. Buzzer

| Buzzer Pin   | Arduino UNO |
| ------------ | ----------- |
| Positive (+) | D8          |
| Negative (-) | GND         |

The buzzer provides an audible fire warning.

---

## 8. I2C LCD Display

| LCD Pin | Arduino UNO |
| ------- | ----------- |
| VCC     | 5V          |
| GND     | GND         |
| SDA     | A4          |
| SCL     | A5          |

---

# 📌 Complete Pin Configuration

| Device       | Pin      | Arduino UNO |
| ------------ | -------- | ----------- |
| Flame Sensor | DO       | D2          |
| DHT11        | DATA     | D3          |
| Green LED    | Anode    | D4          |
| Red LED      | Anode    | D5          |
| Servo Motor  | Signal   | D6          |
| Relay Module | IN       | D7          |
| Buzzer       | Positive | D8          |
| I2C LCD      | SDA      | A4          |
| I2C LCD      | SCL      | A5          |

---

# 📐 Block Diagram

```text
                    ┌──────────────────┐
                    │   Flame Sensor   │
                    └────────┬─────────┘
                             │
                             ▼
                    ┌──────────────────┐
                    │     DHT11        │
                    │ Temperature      │
                    └────────┬─────────┘
                             │
                             ▼
                       ┌─────────────┐
                       │             │
                       │ Arduino UNO │
                       │             │
                       └──────┬──────┘
                              │
          ┌───────────────────┼────────────────────┐
          │          │        │        │           │
          ▼          ▼        ▼        ▼           ▼
      ┌────────┐ ┌────────┐ ┌─────┐ ┌───────┐ ┌─────────┐
      │ I2C    │ │ Servo  │ │Relay│ │Buzzer │ │  LEDs   │
      │ LCD    │ │ SG90   │ │     │ │       │ │Red/Green│
      └────────┘ └────────┘ └─────┘ └───────┘ └─────────┘
```

---

# 📚 Libraries Required

| Library               | Purpose                    | Installation           |
| --------------------- | -------------------------- | ---------------------- |
| `Wire.h`              | I2C communication          | Built into Arduino IDE |
| `Servo.h`             | SG90 servo control         | Built into Arduino IDE |
| `DHT.h`               | DHT11 temperature/humidity | Install separately     |
| `LiquidCrystal_I2C.h` | I2C LCD control            | Install separately     |

---

## 📦 Libraries Used in the Code

```cpp
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>
#include <DHT.h>
```

---

## 📥 Installing Libraries

Open:

```text
Arduino IDE
    ↓
Sketch
    ↓
Include Library
    ↓
Manage Libraries...
```

Search for and install:

```text
DHT sensor library
```

Install the **DHT sensor library by Adafruit**.

Also install:

```text
LiquidCrystal I2C
```

The DHT library may also require:

```text
Adafruit Unified Sensor
```

`Wire.h` and `Servo.h` are normally included with the Arduino IDE.

---

# ⚙️ Working Principle

## Step 1 — System Start

When the Arduino starts, the LCD displays:

```text
SMART FIRE
System Starting
```

After initialization, the system enters normal monitoring mode.

---

## Step 2 — Normal Condition

When there is no flame and the temperature is within the safe range:

```text
Flame: SAFE
Temperature: Normal
```

The system operates in normal mode.

### Outputs

```text
Green LED → ON
Red LED   → OFF
Buzzer    → OFF
Relay     → OFF
```

---

## Step 3 — Flame Detection

The Flame Sensor continuously monitors the surroundings.

When a flame is detected, the Arduino immediately activates the fire alert system.

The LCD displays:

```text
FIRE DETECTED!
EVACUATE NOW
```

The system activates:

```text
Red LED   → ON
Green LED → OFF
Buzzer    → ON
Relay     → ON
Servo     → Safety Position
```

---

## Step 4 — Temperature Monitoring

The DHT11 continuously measures:

* Temperature
* Humidity

If the temperature reaches the predefined high-temperature threshold, the Arduino also enters the alert condition.

Example:

```text
HIGH TEMP!
35°C
```

---

## Step 5 — Safety Action

During the alert condition, the servo moves to its programmed safety position.

The relay output can be used with a suitable **low-voltage demonstration load**, such as a small DC fan or indicator.

---

# 🖥️ LCD Messages

| Condition          | LCD Display            |
| ------------------ | ---------------------- |
| Startup            | `SMART FIRE`           |
| Starting           | `System Starting`      |
| Normal             | `SYSTEM SAFE`          |
| Flame detected     | `FIRE DETECTED!`       |
| Fire warning       | `EVACUATE NOW`         |
| High temperature   | `HIGH TEMP!`           |
| Temperature status | Temperature + Humidity |

---

# 🚨 Fire Alert Logic

The basic decision logic is:

```text
          Flame Sensor
               │
               ▼
        Flame Detected?
          /          \
        NO            YES
        │              │
        ▼              ▼
   Check Temp      FIRE ALERT
        │              │
        ▼              ├── Red LED ON
   Temperature        ├── Buzzer ON
     Normal?          ├── Relay ON
      /    \          ├── Servo Move
    YES     NO        └── LCD Warning
    │        │
    ▼        ▼
  SAFE    FIRE ALERT
```

---

# 🚀 How to Upload

1. Connect the Arduino UNO to the computer using the USB cable.
2. Open `Smart_Fire_Safety.ino`.
3. Open **Arduino IDE**.
4. Select:

```text
Tools → Board → Arduino UNO
```

5. Select the correct COM port.
6. Click **Upload**.
7. Open the **Serial Monitor**.
8. Set the baud rate according to the code, normally:

```text
9600 baud
```

---

# 🧪 Testing

## Test 1 — Normal Condition

Power on the Arduino with no flame near the sensor.

### Expected Result

```text
Green LED → ON
Red LED   → OFF
Buzzer    → OFF
Relay     → OFF
```

LCD:

```text
SYSTEM SAFE
```

---

## Test 2 — Flame Sensor

For a controlled classroom demonstration, carefully place a small flame at an appropriate distance from the sensor and follow normal fire-safety precautions.

### Expected Result

```text
🔥 FIRE DETECTED
```

The following should activate:

* Red LED
* Buzzer
* Relay
* Servo

The LCD should display the fire warning.

> Never leave an open flame unattended. Keep combustible materials away from the demonstration area and have appropriate fire-safety equipment available.

---

## Test 3 — DHT11 Temperature

Observe the temperature and humidity values on the LCD or Serial Monitor.

### Expected Result

Example:

```text
Temperature: 29°C
Humidity: 64%
```

---

## Test 4 — High Temperature Simulation

The high-temperature threshold can be adjusted in the Arduino code.

For testing purposes, use a safe method and do not expose the DHT11 to excessive heat.

---

# 📝 Important Notes

* Connect all Arduino **GND** connections together.
* Use a **220Ω resistor** with each LED.
* Do not expose the DHT11 directly to a flame.
* Do not use the project as a certified fire-safety system.
* The Flame Sensor is intended for educational demonstration purposes.
* Flame sensor sensitivity varies between modules.
* Many Flame Sensor modules use `LOW` for flame detection.
* Relay modules can be active-LOW or active-HIGH depending on the module.
* The relay should only be tested with suitable low-voltage loads in this student project.
* Do not connect mains AC appliances to the relay unless you are qualified to work with mains electricity.
* Servo motors can require more current than the Arduino's USB supply can reliably provide.
* If the Arduino resets when the servo operates, use an appropriate external 5V supply with common ground.
* The LCD I2C address is commonly `0x27`, but some modules use `0x3F`.

---

# 🛠️ Troubleshooting

## LCD Is Blank

Try changing:

```cpp
LiquidCrystal_I2C lcd(0x27, 16, 2);
```

to:

```cpp
LiquidCrystal_I2C lcd(0x3F, 16, 2);
```

You can also use an I2C Scanner to identify the LCD address.

---

## Flame Sensor Is Not Detecting Flame

Check:

```text
VCC → 5V
GND → GND
DO  → D2
```

Adjust the sensitivity potentiometer on the Flame Sensor module.

Also check whether your module uses:

```text
LOW = Flame Detected
```

or:

```text
HIGH = Flame Detected
```

---

## DHT11 Shows an Error

Check:

```text
VCC  → 5V
GND  → GND
DATA → D3
```

Make sure the **DHT sensor library by Adafruit** is installed.

---

## Servo Is Not Moving

Check:

```text
Signal → D6
VCC    → 5V
GND    → GND
```

If the Arduino resets when the servo moves, check the power supply.

---

## Relay Is Not Activating

Check:

```text
Relay IN  → D7
Relay VCC → 5V
Relay GND → GND
```

Some relay modules are **active-LOW**.

If your module behaves opposite to the code, change the relay control logic accordingly.

---

# 🎓 Learning Outcome

After completing this project, students will understand how an Arduino can combine multiple sensors to create a basic automated safety system.

The fundamental concept is:

```text
SENSORS
   ↓
Arduino UNO
   ↓
DECISION
   ↓
ALERT
   ↓
ACTUATION
```

The project demonstrates:

**Detect → Process → Alert → Act**

---

# 🔮 Future Improvements

Students can extend this project by adding:

* ESP8266 Wi-Fi notification
* Mobile fire alert
* IoT cloud monitoring
* OLED display
* GSM SMS alert
* Smoke sensor
* Automatic exhaust fan
* Multiple flame sensors
* Temperature data logging
* Real-time clock
* Emergency push button
* Battery backup

---

# 📁 Project Files

```text
03-Smart-Fire-Detection/
│
├── Smart_Fire_Safety.ino
├── README.md
├── circuit_diagram.png
├── demo.jpg
└── LICENSE
```

---

# 🏷️ Project Information

| Category           | Details                              |
| ------------------ | ------------------------------------ |
| Project Level      | Beginner / Intermediate              |
| Platform           | Arduino UNO                          |
| Domain             | Embedded Systems / Safety Automation |
| Flame Sensor       | Flame Sensor Module                  |
| Temperature Sensor | DHT11                                |
| Actuator           | SG90 Servo                           |
| Switching          | Relay Module                         |
| Display            | I2C LCD 16×2                         |
| Alerts             | LED + Buzzer                         |
| Kit                | ADS Arduino Inventor Kit             |

---

## 👨‍💻 Developed For

**Alphadigitronix Solutions**

### ADS Arduino Inventor Kit — Student Mini Project Series

---

## 📄 License

This project is licensed under the **MIT License**.

Copyright © 2026 **Alphadigitronix Solutions**

See the [LICENSE](LICENSE) file for the complete license.
