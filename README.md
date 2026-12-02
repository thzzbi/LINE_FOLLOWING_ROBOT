# Line Following Robot with Arduino Nano

An autonomous line-following robot built with an **Arduino Nano**, **two infrared (IR) line sensors**, an **HC-SR04 ultrasonic sensor** for obstacle detection, and an **L298N dual H-bridge motor driver** controlling two DC geared motors.

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Hardware Components](#hardware-components)
- [Circuit & Wiring Diagram](#circuit--wiring-diagram)
- [Pin Configuration](#pin-configuration)
- [Working Principle](#working-principle)
- [Getting Started & Initialization](#getting-started--initialization)
- [Calibration & Testing](#calibration--testing)
- [Project Structure](#project-structure)
- [Documentation](#documentation)
- [Applications](#applications)

---

## Overview

The robot follows a contrasting path (such as a dark line on a light floor) by reading digital signals from left and right IR sensors mounted at the front of the chassis. An HC-SR04 ultrasonic sensor continuously monitors the path ahead for obstacles within **15 cm**. Motor direction and PWM speed are managed via an L298N motor driver controlled by the Arduino Nano.

---

## Features

- **Dual IR Line Tracking**: Detects line contrast on left and right sides to move forward, steer left, steer right, or stop.
- **Ultrasonic Obstacle Sensing**: Measures front distance in centimeters using the HC-SR04 (`<= 15 cm` threshold).
- **PWM Motor Speed Control**: Uses `analogWrite()` on `ENA` and `ENB` (configured at `motorspeed = 65` out of `255` in [`LINE_FOLLOWING_ROBOT.ino`](./LINE_FOLLOWING_ROBOT.ino)).
- **Serial Telemetry**: Prints movement and sensor states to the Arduino Serial Monitor at **9600 baud**.

---

## Hardware Components

| Component | Quantity | Purpose |
| :--- | :---: | :--- |
| Arduino Nano (V3.0) | 1 | Main microcontroller reading sensors and driving control logic |
| L298N Motor Driver Module | 1 | Controls DC motor direction (`IN1`–`IN4`) and PWM speed (`ENA`, `ENB`) |
| HC-SR04 Ultrasonic Sensor | 1 | Measures distance to obstacles in front of the robot |
| IR Line Sensor Modules | 2 | Detect surface contrast (left and right sides of the line) |
| DC Geared Motors with Wheels | 2 | Differential drive propulsion and steering |
| Castor Wheel | 1 | Passive front/rear support wheel for balance and smooth turning |
| Robot Chassis | 1 | Mechanical frame holding motors, sensors, controller, and battery |
| 3.7V 18650 Li-ion Batteries | 2 | Wired in series (`7.4V` pack) to power the L298N and Arduino |
| Jumper Wires & Mounting Hardware | As needed | Electrical interconnects and mechanical assembly |

---

## Circuit & Wiring Diagram

![Line Following Robot Wiring Diagram](./Wiring%20Diagram.png)

> **Power Notes:**
> - The `7.4V` battery pack (`2 × 3.7V 18650` in series) connects to the L298N `12V` (`+`) and `GND` (`-`) screw terminals.
> - Ensure a **common ground (`GND`)** is shared between the battery pack, L298N, Arduino Nano, and all sensors.
> - In the diagram above, the L298N `5V` terminal feeds Arduino `VIN` (or connect a regulated `5V` supply directly to the `5V` pin if bypassing the Nano's onboard regulator). Remove USB power or lift the robot wheels off the ground before testing motor power.

---

## Pin Configuration

Pin assignments declared in [`LINE_FOLLOWING_ROBOT.ino`](./LINE_FOLLOWING_ROBOT.ino):

| Variable | Arduino Nano Pin | Connected Module & Pin | Function |
| :--- | :---: | :--- | :--- |
| `mt1` | `D5` | L298N `IN1` | Left motor direction control |
| `mt2` | `D6` | L298N `IN2` | Left motor direction control |
| `mt3` | `D7` | L298N `IN3` | Right motor direction control |
| `mt4` | `D8` | L298N `IN4` | Right motor direction control |
| `ENA` | `D9` (PWM) | L298N `ENA` | Left motor speed control |
| `ENB` | `D10` (PWM) | L298N `ENB` | Right motor speed control |
| `IRL` | `D2` | Left IR Sensor `OUT` | Digital input from left IR sensor |
| `IRR` | `D11` | Right IR Sensor `OUT` | Digital input from right IR sensor |
| `trig` | `D3` | HC-SR04 `TRIG` | Ultrasonic trigger output pulse |
| `echo` | `D4` | HC-SR04 `ECHO` | Ultrasonic echo pulse input |

> **Tip:** Verify your physical IR sensor connections match `IRL = D2` (Left) and `IRR = D11` (Right) as coded in [`LINE_FOLLOWING_ROBOT.ino`](./LINE_FOLLOWING_ROBOT.ino). If your robot turns away from the line instead of into it, swap the `D2` and `D11` wires or adjust the sensor pin definitions.

---

## Working Principle

### 1. Ultrasonic Distance Measurement
In each iteration of `loop()`, the Arduino sends a trigger pulse on `trig` (`D3`) and measures the echo return duration on `echo` (`D4`) using `pulseIn(echo, HIGH)`:

```text
distance (cm) = (time * 0.034) / 2
```

- When `distance <= 15`, the robot calls `stop()` to halt both motors and prints `"stopped ULTRA SONIC"` to Serial.

### 2. IR Line Tracking Logic
When `distance > 15`, the sketch evaluates the digital states (`0` = `LOW`, `1` = `HIGH`) of `obstR` (`IRR`) and `obstL` (`IRL`):

| Right IR (`obstR`) | Left IR (`obstL`) | Action in `LINE_FOLLOWING_ROBOT.ino` | Serial Output |
| :---: | :---: | :--- | :--- |
| `0` (`LOW`) | `0` (`LOW`) | `forward()` — Both motors forward | `"moving forward"` |
| `0` (`LOW`) | `1` (`HIGH`) | `turnright()` — Spin turn right | `"turning right"` |
| `1` (`HIGH`) | `0` (`LOW`) | `turnleft()` — Spin turn left | `"turning left"` |
| `1` (`HIGH`) | `1` (`HIGH`) | `stop()` — Both motors off | `"stopped IR"` |

---

## Getting Started & Initialization

### Prerequisites
1. **Arduino IDE** (1.8.x or 2.x) installed on your computer — [arduino.cc/en/software](https://www.arduino.cc/en/software).
2. **USB Cable** compatible with your Arduino Nano (Mini-B or Type-C depending on board revision).
3. **CH340 USB-to-Serial Driver** (only needed if you are using a third-party Arduino Nano clone and your PC does not detect a COM port).

### Step 1: Clone or Download the Repository
```bash
git clone https://github.com/thzzbi/LINE_FOLLOWING_ROBOT.git
```
> **Important:** Arduino IDE requires the sketch file (`LINE_FOLLOWING_ROBOT.ino`) to reside inside a folder of the exact same name (`LINE_FOLLOWING_ROBOT`).

### Step 2: Open the Sketch in Arduino IDE
1. Launch **Arduino IDE**.
2. Go to **File → Open...** and select `LINE_FOLLOWING_ROBOT/LINE_FOLLOWING_ROBOT.ino`.

### Step 3: Configure Board & Port
1. Go to **Tools → Board → Arduino AVR Boards → Arduino Nano**.
2. Go to **Tools → Processor** and select **ATmega328P** (if uploading fails with a sync error, try **ATmega328P (Old Bootloader)**).
3. Connect the Arduino Nano to your computer via USB and select its port under **Tools → Port**.

### Step 4: Verify & Upload
1. Click **Verify** (checkmark icon) to compile the sketch and confirm there are no errors.
2. Disconnect battery power from the L298N (or place the robot on a stand so the wheels are off the ground).
3. Click **Upload** (right-arrow icon) to flash the code to the Arduino Nano.

### Step 5: Monitor Output (Optional)
1. Open **Tools → Serial Monitor**.
2. Set the baud rate to **9600**.
3. Move your hand in front of the ultrasonic sensor and over the IR sensors to confirm the printed status messages.

---

## Calibration & Testing

1. **IR Sensor Sensitivity**: Each IR module has a blue potentiometer. Place the robot over your track's dark line and light surface, then adjust the potentiometer until the sensor's indicator LED toggles cleanly between the line and the floor.
2. **Motor Polarity Check**: Run the robot on a raised stand first. If a wheel spins backward during `forward()`, swap that motor's two wires on the L298N (`OUT1`/`OUT2` for the left motor, `OUT3`/`OUT4` for the right motor).
3. **Speed Tuning**: Adjust `int motorspeed = 65;` in [`LINE_FOLLOWING_ROBOT.ino`](./LINE_FOLLOWING_ROBOT.ino) (range `0`–`255`) if the motors stall on low battery or overshoot tight turns.
4. **Ultrasonic Trigger Note**: In the current sketch, `trig` is held `HIGH` for `delay(500)` before `pulseIn()`. You can reduce this to `delayMicroseconds(10)` if you want faster loop responsiveness.

---

## Project Structure

```text
LINE_FOLLOWING_ROBOT/
├── LINE_FOLLOWING_ROBOT.ino           # Arduino Nano source code
├── Wiring Diagram.png                 # Hardware circuit & wiring diagram
├── docs/
│   └── Line_Following_Robot_Report.pdf # Detailed project report & documentation
├── .gitignore                         # Ignores build and OS temporary files
└── README.md                          # Project overview and setup instructions
```

---

## Documentation

Full technical write-up, component breakdown, and project report:
- [Line Following Robot Report (PDF)](./docs/Line_Following_Robot_Report.pdf)

---

## Applications

- **Educational Robotics**: Demonstrates digital/ultrasonic sensor integration, conditional control logic, and PWM motor driving.
- **Automated Guided Vehicle (AGV) Prototypes**: Foundational path-following and proximity-stop behavior.
- **Robotics Competitions & Demonstrations**: Ready-to-extend base platform for line-tracking challenges.
