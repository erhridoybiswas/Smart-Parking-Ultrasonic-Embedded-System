# Smart Parking System using Ultrasonic Sensors

## Overview
An embedded system project that uses ultrasonic sensors to detect vehicle presence in parking slots, count available spaces, and provide visual/audible guidance. Built with Arduino/ESP32 and HC-SR04 sensors.

## Problem Statement
Traditional parking management relies on manual monitoring, causing inefficiency, wasted time, and congestion. There is a need for an automated system that provides real-time slot availability.

## Objectives
- Detect occupancy of each parking slot using ultrasonic sensors.
- Display free/occupied status per slot and total available slots.
- Indicate slot status using LEDs.
- Alert when parking is full with a buzzer.
- Optionally control an entry gate with a servo motor.

## Industry Relevance
Used in malls, airports, hospitals, smart cities, etc., to reduce search time, improve space utilization, and automate monitoring.

## Features
- 4-slot monitoring (expandable).
- Real-time distance measurement.
- Per-slot red/green LED indicators.
- I2C LCD display.
- Buzzer alert for full parking.
- Optional servo gate control.
- Serial monitor debugging.

## Components Used
- Arduino UNO / ESP32
- 4 × HC-SR04 Ultrasonic Sensor
- 4 × Green LED, 4 × Red LED
- 8 × 220Ω resistors
- Buzzer
- 16x2 I2C LCD
- Servo Motor (optional)
- Breadboard and jumper wires
- Power supply (USB)

## Embedded Systems Concepts
GPIO, timers, ultrasonic sensing, threshold logic, I2C communication, PWM (servo), state tracking, input/output control.

## System Architecture
Inputs: 4 ultrasonic sensors. Processing: distance measurement, occupancy classification, free slot counting. Outputs: LEDs, LCD, buzzer, optional servo.

## Circuit Diagram
![Circuit Diagram](circuit_diagram/circuit.png)

## Pin Configuration
| Component | Pin (ESP32) |
|-----------|-------------|
| Sensor 1 TRIG/ECHO | 5 / 18 |
| Sensor 2 TRIG/ECHO | 19 / 21 |
| Sensor 3 TRIG/ECHO | 22 / 23 |
| Sensor 4 TRIG/ECHO | 25 / 26 |
| Green LEDs | 32,14,12,15 |
| Red LEDs | 33,27,13,16 |
| Buzzer | 17 |
| Servo | 4 |
| LCD SDA/SCL | 21/22 |

## Distance Calculation
Distance (cm) = (echo time (µs) × 0.0343) / 2

## Parking Slot Logic
If distance < 20 cm → Occupied; else Free.

## Folder Structure
Smart-Parking-Ultrasonic-Embedded-System/
├── src/ # Main code
├── simulation/ # Wokwi project
├── circuit_diagram/ # Diagram images
├── test_cases/ # Test documentation
├── outputs/ # Sample serial logs
├── screenshots/ # Proof screenshots
├── reports/ # Project report
├── README.md
└── .gitignore


## Installation
1. Install Arduino IDE.
2. Install libraries: LiquidCrystal_I2C, Servo.
3. Clone this repository.
4. Open `src/smart_parking.ino` in Arduino IDE.
5. Select board and port, upload.

## How to Run
Real Hardware
Install Arduino IDE from arduino.cc.

Install required libraries: Go to Sketch → Include Library → Manage Libraries. Search and install:

LiquidCrystal_I2C by Frank de Brabander

Servo (built-in)

Select board: Tools → Board → Arduino UNO (or ESP32 Dev Module).

Select COM port: Tools → Port → select the correct port.

Connect components as per circuit diagram.

Upload the code.

Open Serial Monitor (Tools → Serial Monitor) and set baud rate to 115200 (ESP32) or 9600 (Arduino UNO).

Place objects (toy cars, books) under the sensors to simulate parking.

Observe LEDs, LCD, and buzzer behavior.

Virtual Simulation (Wokwi/Tinkercad)
Open Wokwi or Tinkercad Circuits.

Create the circuit as described.

Paste the code.

Start simulation.

Modify sensor distances (using sliders or setting values).

Verify slot states, LCD, LEDs, and buzzer.

Capture screenshots.

## Test Cases
See `test_cases/test_cases.md`.

## Sample Output
=== Parking Status ===
Slot 1: FREE
Slot 2: OCCUPIED


## Screenshots
(Add screenshots from the `screenshots/` folder)

## Results
The system successfully detects occupancy, updates LEDs and LCD in real time, and alerts when full.

## Limitations
- Ultrasonic sensors may be affected by environmental factors (temperature, obstacles).
- Limited range and beam angle.
- Basic system without cloud connectivity.

## Future Improvements
- Add WiFi/Bluetooth for remote monitoring.
- Integrate with mobile app.
- Use more robust sensors (IR, magnetic).
- Add camera-based detection.

## Learning Outcomes
- Interfacing ultrasonic sensors with microcontrollers.
- Implementing threshold-based decision logic.
- Managing multiple inputs/outputs.
- Using I2C LCD and PWM servo.
- Building a complete embedded project.

## Author
** Hridoy Biswas **