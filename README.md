# Line Follower Robot Car

Simple Arduino Uno line-following robot firmware built for a **Control Systems** course team project at **Mansoura University, Faculty of Engineering** (December 2026).

The robot reads two digital infrared (IR) reflectance sensors mounted on either side of a black track and steers differential DC motors through an **L298N** dual H-bridge motor driver using PWM speed control.

---

## Hardware Components

- **Microcontroller:** Arduino Uno
- **Motor Driver:** L298N Dual H-Bridge
- **Sensors:** 2x Digital IR Reflectance Line Sensors (`HIGH` output on black surface)
- **Actuation:** DC geared motors (left & right channels) + robot chassis & battery pack

---

## Pin Mapping

| Signal | Arduino Uno Pin | Role |
| :--- | :---: | :--- |
| `ENA` | `D6` (PWM) | Right motor channel PWM speed |
| `IN1` | `D7` | Right motor direction input 1 |
| `IN2` | `D8` | Right motor direction input 2 |
| `IN3` | `D9` | Left motor direction input 1 |
| `IN4` | `D10` | Left motor direction input 2 |
| `ENB` | `D11` (PWM) | Left motor channel PWM speed |
| `IR_LEFT` | `D2` | Left digital IR line sensor |
| `IR_RIGHT` | `D4` | Right digital IR line sensor |

---

## Control Logic

Each loop iteration samples both digital IR sensors (`BLACK = HIGH`) and updates motor velocities via `drive(rightSpeed, leftSpeed)`:

| Left Sensor | Right Sensor | Action | Motor Output `(Right, Left)` |
| :---: | :---: | :--- | :--- |
| White (`LOW`) | Black (`HIGH`) | Turn right (`50 ms` hold) | `(0, 200)` |
| Black (`HIGH`) | White (`LOW`) | Turn left (`50 ms` hold) | `(200, 0)` |
| White (`LOW`) | White (`LOW`) | Drive straight forward | `(200, 200)` |
| Black (`HIGH`) | Black (`HIGH`) | Drive straight across intersection | `(200, 200)` |

`drive(int rightSpeed, int leftSpeed)` accepts signed PWM values (`-255` to `255`), setting the H-bridge direction pins automatically and applying `analogWrite` magnitudes to `ENA` and `ENB`.

---

## Tunable Constants (`main.ino`)

- `BLACK` (`HIGH`): Sensor active level over the black line (change to `LOW` if your IR module outputs `0` on black).
- `RIGHT_SPEED` / `LEFT_SPEED` (`200`): Base forward PWM duty cycle (`0–255`).
- `TURN_SPEED` (`200`): Outer-wheel PWM speed during corrective turns.
- `TURN_TIME` (`50` ms): Minimum turn hold duration per correction step.

---

## Getting Started

1. Open `main.ino` in the **Arduino IDE** (note: if Arduino IDE prompts to place `main.ino` inside a matching `main/` sketch folder, click **OK**).
2. Select **Tools → Board → Arduino AVR Boards → Arduino Uno** and choose your COM port.
3. Click **Upload**, place the robot straddling a black track on a light surface, and power on the L298N motor supply.

---

## License

Released under the [MIT License](LICENSE).
