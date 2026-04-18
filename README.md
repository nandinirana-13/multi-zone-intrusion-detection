# Multi-Zone Intrusion Detection System

## Description
This project implements a low-cost intrusion detection system using:
- ESP32
- Ultrasonic Sensor (HC-SR04)
- Servo Motor
- PIR Sensor
- Blynk IoT

## Features
- Multi-zone detection using single sensor
- Real-time alerts (LED + buzzer)
- Mobile notifications via Blynk
- Servo-based scanning

## Working
The ultrasonic sensor scans different angles using a servo motor.
If an object is detected within 5–15 cm, the system:
- Identifies the zone
- Activates LED and buzzer
- Sends notification via Blynk

## Hardware Used
- ESP32
- HC-SR04
- Servo Motor
- PIR Sensor
- LEDs
- Buzzer

## Author
Nandini Rana
