# LPG Gas Leakage Detection and Control System

## Overview
    The LPG Gas Leakage Detection and Control System is an IoT-based safety solution designed to detect hazardous LPG gas leaks in real time. The system automatically alerts users through mobile notifications, activates local alarms, controls household electricity, and shuts off the gas supply to prevent accidents and improve safety. 

## Features
    Real-time LPG gas leakage detection using MQ2 gas sensor
    Mobile notifications and alerts through IoT connectivity
    Automatic electricity shutdown using relay module
    Automatic gas valve control using servo motor
    Audible and visual warning system using buzzer and LED
    Remote monitoring and control through mobile application

## Components Used
    ESP8266 NodeMCU
    MQ2 Gas Sensor
    Relay Module
    Servo Motor
    Buzzer
    LED
    Power Supply
    Blynk IoT Platform

## Working
- The MQ2 gas sensor continuously monitors the surrounding air for LPG concentration.
- Sensor data is processed by the ESP8266 microcontroller.
- When gas concentration exceeds a predefined threshold, the system triggers an alarm.
- A mobile notification is sent to the user through the Blynk IoT application.
- The relay module automatically disconnects household electrical appliances to eliminate ignition sources.
- The servo motor closes the gas valve to prevent further gas leakage.

## Results
    The system successfully detected LPG gas leaks and provided real-time alerts to users. Automatic electricity shutdown and gas valve control significantly reduced the risk of fire and explosion. The project demonstrated an effective, low-cost, and reliable solution for enhancing household safety through IoT-based monitoring and automation.

## Future Improvements
    Integration with cloud-based analytics for gas leakage prediction
    Addition of GSM module for SMS and phone call alerts
    Battery backup for uninterrupted operation during power failures
    Integration with smart home ecosystems such as Alexa and Google Home
    Development of a dedicated mobile application with advanced monitoring features

## Project Applications
    Residential Safety Systems
    Commercial Kitchens
    Industrial Gas Storage Areas
    Smart Home Automation
    Gas Distribution Monitoring

