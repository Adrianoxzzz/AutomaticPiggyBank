# Automatic Piggy Bank 🤖💰

An Arduino-based smart piggy bank designed to encourage consistent saving through a **365-day savings challenge**. The system assigns daily savings amounts, tracks accumulated money, and provides an interactive interface to monitor progress toward a financial goal.

## ✨ Features

- **365-Day Savings Challenge:** A predefined schedule of daily savings amounts, encouraging users to save consistently throughout the year.
- **Automatic Savings Tracking:** Calculates and stores the accumulated savings.
- **LCD Interface:** Displays daily savings amounts, total savings, remaining money to reach the goal, and progress.
- **Servo-Controlled Mechanism:** Controls access to the piggy bank through a servo motor.
- **Infrared Remote Control:** Allows users to interact with the system wirelessly.
- **Persistent Data Storage:** Uses Arduino EEPROM to preserve savings information between power cycles.
- **Motivational Messages:** Displays randomly selected motivational phrases to encourage saving habits.

## 🛠️ Hardware Components

- Arduino microcontroller
- 16x2 LCD display
- Servo motor
- Infrared receiver
- Infrared remote control
- Money storage compartment

## 💻 Software & Libraries

The project is programmed in C++ using the Arduino environment.

Libraries used:
- `LiquidCrystal.h` – LCD display control.
- `EEPROM.h` – Persistent data storage.
- `Servo.h` – Servo motor control.
- `IRremote.hpp` – Infrared remote communication.

## 🎮 Remote Control Functions

| Button | Function |
|---|---|
| DOWN | Open the savings compartment |
| UP | Close the savings compartment |
| EQ | Display savings percentage and progress bar |
| STOP | Display current savings and target |
| REPT | Show a motivational message |
| POWER | Display the main menu |
| 9 | Update daily savings amount |

## ⚙️ How It Works

1. On startup, the Arduino initializes the savings schedule and retrieves previously stored data from EEPROM.
2. The user opens the compartment using the infrared remote.
3. After adding money, the user closes the compartment.
4. The system updates the daily savings amount and accumulated total.
5. The LCD displays the current savings information and progress toward the target.
6. Savings records are stored in EEPROM to preserve data after the device is switched off.

## 🚀 Project Purpose

The main goal of this project is to combine embedded systems, electronics, and automation to create an interactive savings tool that makes personal finance more engaging through a structured daily challenge.

---

**Technologies:** Arduino · C++ · Embedded Systems · Electronics · Servo Control · Infrared Communication · EEPROM
 
