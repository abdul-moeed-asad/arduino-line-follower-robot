# Arduino Line Follower Robot | 5 IR Sensors + L298N

![Arduino](https://img.shields.io/badge/Arduino-UNO-00979D?logo=arduino&logoColor=white)
![Language](https://img.shields.io/badge/Language-C%2B%2B-blue)
![Motor Driver](https://img.shields.io/badge/Motor%20Driver-L298N-red)
![Sensors](https://img.shields.io/badge/IR%20Sensors-5-orange)
![Hardware](https://img.shields.io/badge/Hardware-Author%20Tested-brightgreen)
![License](https://img.shields.io/badge/License-MIT-yellow)

## Overview

A hardware-tested, open-source Arduino line follower robot using Arduino UNO, an L298N motor driver, five digital IR sensors and two DC geared motors.

This project provides complete Arduino source code, hardware connections, motor control logic, speed configuration and automatic line recovery without requiring a complex PID controller or external Arduino libraries.

The implementation has been physically tested on multiple student-built and competition line follower robots using compatible hardware.

## Key Features

- Accurate black-line tracking on a white surface
- Straight-line movement
- L-shaped and 90-degree turns
- Sharp left and right turns
- Smooth curved and round turns
- Zigzag track handling
- Missing-line detection
- Automatic line recovery
- Last-direction memory
- Configurable motor speeds
- PWM-based motor control
- Differential-drive steering
- Automatic stopping when line recovery fails
- Lightweight rule-based feedback algorithm
- No external libraries required
- No PID tuning required

## Project Objective

The purpose of this project is to help robotics students, engineers, hobbyists, educators and competition participants build reliable line follower robots without spending unnecessary time developing and troubleshooting their control algorithms from scratch.

The implementation was developed through practical experimentation, hardware testing and repeated improvements.

## Robot Photographs

![Arduino UNO line follower robot top view showing battery holder and DC geared motors](assets/robot-top-view.webp.jpeg)

![Five-channel IR sensor line follower robot bottom view showing sensor arrangement and L298N motor driver](assets/robot-bottom-view.webp.jpeg)

![Complete Arduino line follower robot assembled on an acrylic chassis](assets/robot-perspective-view.webp.jpeg)


## Hardware Requirements

| Component | Quantity |
|---|---:|
| Arduino UNO | 1 |
| L298N dual H-bridge motor driver | 1 |
| Five-channel digital IR sensor array | 1 |
| TT DC geared motors | 2 |
| Rubber wheels | 2 |
| Caster wheel | 1 |
| Acrylic robot chassis | 1 |
| Suitable battery and battery holder | 1 |
| Jumper wires | As required |

## Complete Wiring Connections

### IR Sensor Array to Arduino UNO

| IR Sensor Output | Position | Arduino Pin |
|---|---|---|
| OUT1 | Far left | D10 |
| OUT2 | Left | D11 |
| OUT3 | Center | D12 |
| OUT4 | Right | D13 |
| OUT5 | Far right | D8 |
| VCC | Power | 5V |
| GND | Ground | GND |

Verify the physical sensor order before operation. The firmware assumes LOW on black and HIGH on white.

### L298N Motor Driver to Arduino UNO

| Physical L298N Pin | Arduino Pin |
|---|---|
| IN1 | D3 |
| IN2 | D5 |
| IN3 | D6 |
| IN4 | D9 |
| ENA | Jumper installed |
| ENB | Jumper installed |
| GND | Arduino GND |

### Motor Connections

| Motor | L298N Output |
|---|---|
| Left motor | OUT3 and OUT4 |
| Right motor | OUT1 and OUT2 |

Motor polarity may vary between builds. If a motor rotates in the wrong direction, switch its two output wires with the power disconnected.

### Power Supply

Use a battery and regulated power supply appropriate for the voltage and current ratings of your motors, Arduino and motor driver.

All components must share a common ground. Do not connect unregulated battery voltage directly to the Arduino 5V pin. Use suitable battery protection and charging equipment for lithium-ion cells.

## Arduino Source Code

[View and download the complete Arduino line follower code](firmware/line_follower/line_follower.ino)

The source code requires no additional Arduino libraries.

## Getting Started

1. Assemble the robot chassis and install both motors.
2. Mount the five-channel IR sensor array at the front.
3. Connect the Arduino UNO and L298N motor driver according to the wiring tables.
4. Download the Arduino sketch from this repository.
5. Open the sketch using Arduino IDE.
6. Select Arduino UNO from the board menu.
7. Select the correct COM port.
8. Upload the sketch.
9. Verify motor directions with the wheels lifted off the ground.
10. Place the robot on a black-line track and test its performance.

## Working Principle

The robot continuously reads five digital infrared sensors to determine the position of the black line.

The sensor readings are combined into a five-bit binary pattern using bitwise left-shift and OR operations.

A switch-case statement evaluates the resulting pattern and selects the appropriate movement function.

When the center sensor detects the line, both motors move forward. When the line moves toward either side, the controller adjusts the individual motor speeds.

For sharp turns, one motor moves forward while the other moves backward, allowing the robot to rotate approximately around its center.

## Sensor Pattern Logic

In the following patterns, 1 represents black-line detection and 0 represents white-surface detection.

| Sensor Pattern | Robot Action |
|---|---|
| 00100 | Move forward |
| 01100 | Slight left |
| 01000 | Larger left correction |
| 00110 | Slight right |
| 00010 | Larger right correction |
| 11000 | Sharp left |
| 11100 | Sharp left |
| 11110 | Sharp left |
| 10000 | Sharp left |
| 10100 | Sharp left |
| 00011 | Sharp right |
| 00111 | Sharp right |
| 01111 | Sharp right |
| 00001 | Sharp right |
| 00101 | Sharp right |
| 11111 | Continue forward |
| 00000 | Automatic line recovery |

Other sensor patterns default to forward movement.

## Motor Speed Configuration

The original hardware-tested firmware uses the following settings:

| Parameter | Value | Purpose |
|---|---:|---|
| SPEED | 100 | Straight-line movement |
| SLIGHT_SLOW | 85 | Small directional correction |
| GENTLE_SLOW | 77 | Larger directional correction |
| TURN_SPEED | 90 | Sharp turns and line recovery |
| LOST_TIME | 800 ms | Maximum line-search duration |

Motor speed is controlled through PWM signals ranging from 0 to 255.

These settings can be adjusted for different motors, battery voltages, chassis designs and track conditions.

## Automatic Line Recovery

Unlike basic line follower implementations that stop immediately after losing the line, this algorithm includes a recovery mechanism.

The controller remembers the last detected direction using the lastDir variable.

When all five sensors detect white:

- The robot records the time at which the line was lost.
- It searches toward the last recorded direction.
- It continuously checks whether the line has been recovered.
- Normal tracking resumes when a sensor detects the line.
- Both motors stop if the search exceeds approximately 800 milliseconds.

If no previous direction is available, the robot stops.

## Control Algorithm

This project uses a closed-loop, rule-based feedback control system rather than a PID controller.

The Arduino continuously receives feedback from the infrared sensors and adjusts the motor commands based on predefined sensor patterns.

This approach provides a straightforward implementation suitable for compatible five-sensor line follower robots.

## Hardware Testing and Validation

The implementation has been physically tested by the project author on multiple line follower robots, including student-built and competition robots.

| Test Scenario | Author-Reported Result |
|---|---|
| Straight-line tracking | Passed |
| Left and right turns | Passed |
| L-shaped corners | Passed |
| Sharp turns | Passed |
| Round turns | Passed |
| Curved tracks | Passed |
| Zigzag tracks | Passed |
| Missing-line handling | Passed |
| Automatic line recovery | Passed |
| Multiple student-built robots | Passed |
| Compatible competition robots | Passed |

The reported results represent practical hardware observations. Performance may vary depending on motor characteristics, sensor calibration, track geometry, battery voltage and mechanical construction.

The firmware does not implement a formal shortest-path or maze-solving algorithm.

## Frequently Asked Questions

### Can I build a line follower robot using Arduino UNO and L298N?

Yes. This repository provides the Arduino source code, hardware requirements and complete wiring connections for this configuration.

### Can a line follower robot work without PID?

Yes. This implementation uses predefined digital sensor patterns and rule-based feedback control instead of PID gains.

### Does this code support 90-degree turns?

Yes. The algorithm includes dedicated sharp-turn functions for left and right corners.

### Can this robot follow curved and zigzag tracks?

The implementation has been physically tested by the author on curved, round and zigzag track configurations.

### What happens when the robot loses the black line?

The robot searches in its last recorded direction and stops if it cannot recover the line within the configured timeout.

### Does this project require external Arduino libraries?

No. The implementation uses standard Arduino functions.

### Can I use this project in robotics competitions?

Yes, provided the hardware and implementation comply with the competition rules.

### Why is my robot moving backward?

Check the polarity of both motors and verify the motor driver connections.

### Why is my robot moving away from the black line?

Verify the sensor output polarity, physical sensor order, motor direction and speed settings.

### Is this code compatible with every line follower robot?

The implementation is designed for Arduino UNO, L298N and five digital IR sensors. Other hardware configurations may require modifications.

## Applications

- University robotics projects
- Arduino learning projects
- Embedded systems laboratories
- Autonomous mobile robotics
- Robotics competitions
- Engineering demonstrations
- Educational robotics
- Differential-drive control experiments

## Contributing

Contributions, hardware testing reports, bug reports and documentation improvements are welcome.

If this project helps you build your robot, consider starring the repository and sharing your implementation with the robotics community.

## License

This project is released under the MIT License. See the LICENSE file for details.

## Author

**Abdul Moeed Asad**

Robotics and Intelligent Systems | Embedded Systems | Software Development

- Website: https://moeedasad.com
- GitHub: https://github.com/abdul-moeed-asad

Developed and shared to make practical robotics more accessible to students, engineers and developers worldwide.
