# Autonomous Hazard Detection & Sentry Rover

## Overview

An Arduino-based autonomous rover that combines hazard detection, obstacle avoidance, motion surveillance, and Bluetooth-controlled navigation. The system employs a priority-driven control architecture to ensure safety-critical events override all other operations.

## Features

* **Fire Detection:** IR flame sensor triggers immediate motor shutdown and audio-visual alerts.
* **Gas Leak Detection:** MQ-2 sensor monitors combustible gases and activates warning signals above a configurable threshold.
* **Motion Surveillance:** PIR sensor detects movement and initiates a servo-mounted laser scanning sequence.
* **Obstacle Avoidance:** HC-SR04 ultrasonic sensor enables autonomous path planning through distance-based scanning and directional decision-making.
* **Dual Operating Modes:** Supports autonomous patrol and Bluetooth-based manual control.
* **Priority Scheduling:** Fire → Gas → Motion → Obstacle Avoidance → Normal Navigation.

## Hardware

* Arduino Uno
* MQ-2 Gas Sensor
* IR Flame Sensor
* HC-SR04 Ultrasonic Sensor
* PIR Motion Sensor
* SG90 Servo Motor
* Laser Module
* L298N Motor Driver
* HC-05 Bluetooth Module
* 4× DC Gear Motors
* Active Buzzer
* Status LED

## Bluetooth Commands

| Command | Function        |
| ------- | --------------- |
| `A`     | Autonomous Mode |
| `M`     | Manual Mode     |
| `F`     | Forward         |
| `B`     | Backward        |
| `L`     | Left            |
| `R`     | Right           |
| `S`     | Stop            |

## Pin Mapping

| Component          | Pin |
| ------------------ | --- |
| MQ-2               | A0  |
| Flame Sensor       | D10 |
| PIR Sensor         | A5  |
| Ultrasonic Trigger | D13 |
| Ultrasonic Echo    | D12 |
| Servo              | D9  |
| Laser              | A4  |
| Buzzer             | D5  |
| LED                | D4  |
| Motor ENA          | D3  |
| Motor IN1          | D2  |
| Motor IN2          | D7  |
| Motor IN3          | D8  |
| Motor IN4          | A1  |
| Motor ENB          | D6  |

## Software Stack

* Arduino C++
* `Servo.h`
* PWM-based motor control
* Serial communication for Bluetooth interface

## Getting Started

1. Open the `.ino` file in the Arduino IDE.
2. Connect hardware according to the pin mapping.
3. Install the required `Servo` library (bundled with the Arduino IDE).
4. Upload the firmware to the Arduino Uno.
5. Pair the HC-05 module for optional manual control.

## Repository Structure

```text
.
├── sentry_rover.ino
└── README.md
```

## Future Enhancements

* ESP32/IoT integration
* Live video streaming
* AI-powered object detection
