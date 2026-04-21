# Temperature-Based Load Control System (ESP32)

## Overview
This project demonstrates a temperature-based load control system using an ESP32 microcontroller, an NTC thermistor, and a MOSFET.

## Features
- Temperature sensing using thermistor
- MOSFET-based load switching
- Real-time control using ESP32
- Scalable for high-power applications

## Hardware Used
- ESP32
- IRLZ44N MOSFET
- NTC Thermistor (10k)
- Resistors (10k, 220Ω)
- LED (as load)

## Working Principle
The thermistor forms a voltage divider and provides analog input to the ESP32. When the temperature exceeds a threshold, the ESP32 activates the MOSFET to control the load.

## Project Structure
- `/code` → ESP32 program
- `/hardware` → KiCad files
- `/images` → Prototype photos
- `/docs` → Project writeup

## Demo
https://drive.google.com/file/d/18u0AcyDn0IhB52GyA-3o1XADFl4YecuX/view?usp=sharing

## Author
Sounak Guha Thakurta