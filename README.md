# Autonomous Hazard Detection & Sentry Rover

An Arduino-powered autonomous rover designed for **hazard detection, surveillance, and intelligent navigation**. The system integrates multiple sensors to detect **fire, combustible gases, obstacles, and motion**, while supporting both **autonomous patrol** and **Bluetooth-controlled manual operation**.

## Features

* **Fire Detection**

  * Detects flames using an IR flame sensor.
  * Immediately halts movement and triggers audible/visual alarms.

* **Gas Leak Detection**

  * Monitors combustible gases using an MQ-2 sensor.
  * Activates warning buzzer and LED when gas concentration exceeds the configured threshold.

* **Motion Surveillance**

  * Uses a PIR sensor to detect human or animal movement.
  * Stops the rover and performs a servo-mounted laser scanning sequence to investigate.

* **Autonomous Obstacle Avoidance**

  * Measures distance with an HC-SR04 ultrasonic sensor.
  * Reverses, scans left and right, and selects the safest path automatically.

* **Bluetooth Manual Override**

  * Switch between **Autonomous Mode** and **Manual Mode** using serial/Bluetooth commands.
  * Manual controls include Forward, Backward, Left, Right, and Stop.

* **Priority-Based Decision System**

  * Fire Detection (Highest Priority)
  * Gas Leak Detection
  * Motion Detection
  * Obstacle Avoidance
  * Normal Patrol

---

## Hardware Components

* Arduino Uno
* MQ-2 Gas Sensor
* IR Flame Sensor
* HC-SR04 Ultrasonic Sensor
* PIR Motion Sensor
* SG90 Servo Motor
* Laser Module
* L298N Motor Driver
* 4 DC BO Motors
* Active Buzzer
* Status LED
* HC-05 Bluetooth Module
* Robot Chassis & Power Supply

---

## Pin Configuration

| Component          | Arduino Pin |
| ------------------ | ----------- |
| MQ-2 Gas Sensor    | A0          |
| Flame Sensor       | D10         |
| PIR Motion Sensor  | A5          |
| Ultrasonic Trigger | D13         |
| Ultrasonic Echo    | D12         |
| Buzzer             | D5          |
| Status LED         | D4          |
| Laser Module       | A4          |
| Servo Motor        | D9          |
| Motor ENA          | D3          |
| Motor IN1          | D2          |
| Motor IN2          | D7          |
| Motor IN3          | D8          |
| Motor IN4          | A1          |
| Motor ENB          | D6          |

---

## Bluetooth Commands

| Command | Action                    |
| ------- | ------------------------- |
| `A`     | Switch to Autonomous Mode |
| `M`     | Switch to Manual Mode     |
| `F`     | Move Forward              |
| `B`     | Move Backward             |
| `L`     | Turn Left                 |
| `R`     | Turn Right                |
| `S`     | Stop                      |

---

## Autonomous Workflow

1. Continuously monitor all sensors.
2. If fire is detected:

   * Stop immediately.
   * Trigger buzzer and LED alerts.
3. If a gas leak is detected:

   * Activate warning alarms.
4. If motion is detected:

   * Stop movement.
   * Perform laser-assisted scanning using the servo turret.
5. If an obstacle is detected:

   * Reverse slightly.
   * Scan left and right.
   * Choose the clearer path and continue navigation.
6. Otherwise:

   * Continue autonomous forward patrol.

---

## Project Structure

```
.
├── sentry_rover.ino      # Main Arduino firmware
├── README.md             # Project documentation
└── assets/               # Images, diagrams, or videos (optional)
```

---

## Getting Started

1. Clone the repository

2. Open the `.ino` file in the Arduino IDE.

3. Install the required library:

   * `Servo.h` (included with the Arduino IDE)

4. Connect all components according to the pin mapping.

5. Upload the code to the Arduino Uno.

6. Pair the HC-05 Bluetooth module (optional) and start controlling the rover.

---

## Future Improvements

* Wi-Fi/IoT integration for remote monitoring
* ESP32-CAM live video streaming
* SLAM-based mapping and navigation
* GPS-assisted outdoor operation
* Automated notification system
* AI-powered object or person detection

---


## 👥 Contributors

* Devansh Rana
* Muskaan Makkar
* Panav Gohil

Contributions, suggestions, and improvements are welcome!
