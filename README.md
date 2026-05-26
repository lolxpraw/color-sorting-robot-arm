# STM32 Color-Based Robotic Arm Sorting System

## Overview

This project implements a color-based robotic arm sorting system using the STM32F103C8T6 microcontroller. The system detects object colors, displays system status on an I2C LCD, controls servo motors using PWM signals, and communicates through an HC-05 Bluetooth module.

The project was developed using STM32CubeIDE and STM32 HAL libraries.

## Features

- Color detection for object classification
- Robotic arm control using servo motors
- PWM signal generation for servo motor control
- I2C communication for LCD display
- UART communication with HC-05 Bluetooth module
- Object sorting based on detected color
- LCD status display for system feedback

## Hardware Used

- STM32F103C8T6 microcontroller
- Color sensor
- SG90 servo motors
- 16x2 I2C LCD
- HC-05 Bluetooth module
- Robotic arm frame
- External 5V power supply for servo motors

## Software and Tools

- STM32CubeIDE
- STM32CubeMX
- STM32 HAL Library
- Embedded C
- Git / GitHub

## System Architecture

The system uses the STM32F103C8T6 as the main controller. The color sensor detects object colors, the LCD displays system information, the servo motors move the robotic arm, and the Bluetooth module provides wireless communication.

Basic system flow:

1. The color sensor reads the object color.
2. The STM32 processes the color data.
3. The detected color is displayed on the LCD.
4. The STM32 generates PWM signals to control the servo motors.
5. The robotic arm moves the object to the corresponding sorting position.
6. The HC-05 Bluetooth module is used for communication or monitoring.

## Project Structure

```text
Core/
  Inc/        Header files
  Src/        Main application source code

Drivers/
  CMSIS/
  STM32F1xx_HAL_Driver/

Startup/
  Startup assembly file

DAUDAU.ioc
  STM32CubeMX configuration file