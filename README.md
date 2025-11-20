# WiFi-Controlled Autonomous Line-Following Car

An embedded systems project featuring a TI MSP430FR2355 microcontroller-based autonomous vehicle with WiFi control, line-following capabilities, and real-time sensor processing.

## Overview

This project implements a fully autonomous robotic car system that combines remote WiFi control with intelligent line-following navigation. The system demonstrates real-time embedded control, sensor fusion, and IoT communication protocols using a low-power MSP430 microcontroller.

## Key Features

- **WiFi Remote Control**: Real-time command execution via ESP8266 WiFi module
- **Autonomous Line Following**: IR sensor-based black line detection and tracking
- **Dual-Mode Operation**: Manual WiFi control and autonomous navigation modes
- **Real-Time Sensor Processing**: Multi-channel ADC with interrupt-driven sampling
- **PWM Motor Control**: Precise speed and direction control via hardware timers
- **LCD Display Interface**: Real-time status and debugging information
- **State Machine Architecture**: Robust control flow with multiple operational states
- **Safety Systems**: Conflict detection preventing simultaneous forward/reverse commands

## Hardware Components

- **Microcontroller**: TI MSP430FR2355 (16-bit, ultra-low power)
- **WiFi Module**: ESP8266 (UART communication at 115,200 baud)
- **Motors**: Dual DC motors with independent PWM control
- **Sensors**: 
  - Dual IR reflectance sensors (left/right line detection)
  - Thumbwheel potentiometer (manual calibration)
- **Display**: 4-line LCD with SPI interface
- **Power Management**: Integrated voltage reference and DAC for sensor calibration

## System Architecture

### Core Components

1. **Main Control Loop** (`main.c`)
   - Background-foreground operating system architecture
   - State machine for course navigation
   - Real-time command processing

2. **WiFi Communication** (`serial_interrupts.c`, `init_serial.c`)
   - Dual UART channels (UCA0: ESP8266, UCA1: USB debug)
   - Circular buffer implementation for reliable data handling
   - AT command parsing for ESP8266 configuration
   - IP address extraction and display

3. **Motor Control** (`motors.c`, `timed_movement.c`)
   - Hardware PWM via Timer B3 (6 channels)
   - Independent left/right wheel control
   - Timed movement sequences (forward, reverse, turns)
   - Precise angle control (45° and 90° turns)

4. **Line Following** (`follow.c`, `ADC.c`)
   - Multi-channel ADC with interrupt-driven sampling
   - Real-time IR sensor calibration (white/black detection)
   - Proportional control algorithm for line tracking
   - Autonomous course navigation state machine

5. **Timer Management** (`timers.c`, `initialize_timers.c`)
   - Multiple timer modules for various functions
   - Real-time clock for timed operations
   - PWM generation for motor control

## Command Protocol

The system accepts WiFi commands in the format: `^[COMMAND][PARAMETER]`

### Available Commands

| Command | Description | Example |
|---------|-------------|---------|
| `^F1` | Forward for 1 second | `^F1` |
| `^F2` | Forward for 2 seconds | `^F2` |
| `^B` | Reverse for 1 second | `^B` |
| `^S` | Continuous forward | `^S` |
| `^H` | Halt all movement | `^H` |
| `^L` | Turn left 45° | `^L` |
| `^L9` | Turn left 90° | `^L9` |
| `^R` | Turn right 45° | `^R` |
| `^R9` | Turn right 90° | `^R9` |
| `^I` | Increment course counter | `^I` |
| `^D` | Decrement course counter | `^D` |
| `^P` | Prepare for line intercept | `^P` |
| `^E` | Exit autonomous mode | `^E` |

## Autonomous Navigation States

The system implements a state machine for autonomous course navigation:

1. **CALIBRATION**: IR sensor calibration mode
2. **WAIT_STEP**: Waiting for command initiation
3. **AUTO_COURSE**: Autonomous forward movement and positioning
4. **FIND_LINE**: Searching for black line to intercept
5. **ON_LINE**: Line detected, preparing for following
6. **BL_TURN**: Black line turn execution
7. **FOLLOW_LINE**: Active line following mode
8. **EXITING**: Exiting line following course
9. **COMPLETED**: Course completion state

## Technical Highlights

### Embedded Systems Concepts

- **Interrupt-Driven Architecture**: ADC, UART, and timer interrupts for real-time responsiveness
- **Low-Power Design**: MSP430's ultra-low power modes and efficient clock management
- **Hardware Abstraction**: Modular design with clear separation of concerns
- **Real-Time Constraints**: Deterministic timing for motor control and sensor sampling

### Communication Protocols

- **UART**: 115,200 baud communication with ESP8266
- **SPI**: LCD display interface
- **PWM**: Hardware-generated motor control signals
- **AT Commands**: ESP8266 WiFi module configuration

### Sensor Processing

- **Multi-Channel ADC**: Sequential sampling of left/right IR sensors and thumbwheel
- **Calibration System**: Dynamic white/black threshold detection
- **Noise Filtering**: Bit-shifting and threshold adjustments for reliable readings

## Project Structure

```
Proj 10c/
├── main.c                 # Main control loop and state machine
├── motors.c               # Motor control functions
├── follow.c               # Line following algorithm
├── commands.c             # WiFi command parsing
├── serial_interrupts.c    # UART interrupt handlers
├── init_serial.c          # Serial communication initialization
├── ADC.c                  # Analog-to-digital conversion
├── timers.c               # Timer management
├── timed_movement.c       # Timed movement sequences
├── ports.c                # GPIO and peripheral configuration
├── globals.h              # Global variable declarations
├── functions.h            # Function prototypes
├── macros.h               # System-wide definitions
└── ports.h                # Port and pin definitions
```

## Development Environment

- **IDE**: Texas Instruments Code Composer Studio v12.6.0
- **Compiler**: MSP430 GCC Toolchain
- **Target**: MSP430FR2355 LaunchPad Development Kit
- **Language**: Embedded C (C99)

## Key Algorithms

### Line Following Algorithm

The line-following system uses a proportional control approach:

1. Continuously samples left and right IR sensors
2. Compares readings against calibrated white/black thresholds
3. Adjusts motor speeds based on sensor differential:
   - Both sensors on white: Forward straight
   - Left sensor on black: Reverse left wheel (turn right)
   - Right sensor on black: Reverse right wheel (turn left)

### Command Processing

1. WiFi commands received via UART interrupt
2. Stored in circular buffer for processing
3. Parsed for command character following `^` delimiter
4. Executed through state machine with safety checks
5. Status displayed on LCD in real-time

## Safety Features

- **Conflict Detection**: Prevents simultaneous forward/reverse commands
- **Watchdog Protection**: System reset on software hang
- **Buffer Overflow Protection**: Circular buffer wraparound handling
- **State Validation**: Command execution only in valid states


## Author

**Sean Hankins**

Built as part of ECE306 Embedded Systems course project.


