# 🤖 ESP32 Expressive Robot

An interactive ESP32-based robotic head that responds to touch using randomized eye and mouth movements.

The project demonstrates servo motor control, touch sensor integration, and expressive robotic movements using C++ and the ESP32 microcontroller.

## 📌 Project Overview

The ESP32 Expressive Robot is designed to simulate simple human-like expressions through mechanical movements.

When the touch sensor is activated, the robot performs a series of randomized eye and mouth movements to create a shy or surprised reaction.

After completing its reaction, the robot automatically returns to its normal position.

## ✨ Features

- Touch-activated robotic expressions
- Smooth horizontal eye movements
- Smooth vertical eye movements
- Randomized mouth opening and closing
- Multiple eye movement patterns
- Combined eye and mouth reactions
- Automatic return to neutral position
- Randomized reaction sequences
- Servo-based robotic animation

## 🛠️ Hardware Components

- ESP32 Development Board
- 4 Servo Motors
- Digital Touch Sensor Module
- External Servo Power Supply
- Jumper Wires
- Robotic Head Mechanism

## 🔌 Pin Configuration

| Component | ESP32 GPIO |
|-----------|------------|
| Mouth Servo | GPIO 12 |
| Vertical Eye Servo | GPIO 27 |
| Horizontal Eye Servo | GPIO 14 |
| Neck Servo | GPIO 25 |
| Touch Sensor | GPIO 33 |

## ⚙️ Technologies Used

- C++
- Arduino IDE
- ESP32 Microcontroller
- ESP32Servo Library
- Servo Motor Control
- Digital Sensor Input

## 🧠 Working Principle

1. The ESP32 initializes all servo motors.
2. The robot moves to its default position.
3. The touch sensor continuously monitors for activation.
4. When touch is detected, the shy reaction function starts.
5. The robot randomly selects eye and mouth movements.
6. Movements are repeated between 4 and 8 times.
7. The robot returns to its neutral expression.
8. The system waits for the touch sensor to be released.

## 👀 Eye Movement Patterns

The robot supports six eye movement patterns:

1. Look left and return to center.
2. Look right and return to center.
3. Look upward and return to center.
4. Look downward and return to center.
5. Look left, then right, and return to center.
6. Look up, then down, and return to center.

Eye movements are performed using gradual changes in servo angles.

## 👄 Mouth Movement

The mouth servo performs randomized opening and closing movements.

- Closed Position: 40°
- Open Position: 110°
- Random Movement Cycles: 2–5
- Randomized Movement Delays

This creates variation in robotic expressions.

## 🤖 Shy Reaction

The primary feature of this project is its touch-triggered shy reaction.

When activated, the ESP32 randomly selects between:

- Eye movements
- Mouth movements
- Combined eye and mouth reactions

The randomized behavior helps make the robot's expressions less repetitive.

## 📚 Required Library

ESP32Servo

The library is used to control servo motors through the ESP32 microcontroller.

## 🚀 Getting Started

1. Install Arduino IDE.
2. Install ESP32 board support.
3. Install the ESP32Servo library.
4. Connect the servo motors and touch sensor.
5. Open the `.ino` file in Arduino IDE.
6. Select the appropriate ESP32 board and port.
7. Upload the program.
8. Activate the touch sensor to trigger a reaction.

## ⚠️ Important Notes

- Servo motors should use a suitable power supply.
- Connect the servo power supply ground to ESP32 ground.
- The current program initializes the neck servo but does not animate it.
- The touch sensor is assumed to provide a HIGH signal when activated.
- Servo angles may require adjustment depending on the robotic mechanism.

## 🔮 Future Improvements

Potential improvements include:

- Neck movement during expressions
- Additional emotional reactions
- Voice-controlled expressions
- More natural synchronized servo movements
- Improved non-blocking motion control
- Additional touch interaction patterns

## 📄 License

This project is licensed under the MIT License.

See the LICENSE file for details.
