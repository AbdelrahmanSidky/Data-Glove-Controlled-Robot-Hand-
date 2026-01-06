# Wireless Dataglove-Controlled Robotic Hand
**Florida Polytechnic University | Microprocessors (EEL 4742C)**

A teleoperated robotic system consisting of a sensor-integrated "Master" glove and a 3D-printed "Slave" robotic hand. The system utilizes **AVR C** and **Arduino** platforms to achieve real-time, wireless finger-tracking.

---

## Team Members
- **Abd El Rahman Sidky** – Lead Embedded Programmer, Assembly & Testing
- **Trevor Avila** – Hardware Design, Assembly & Testing
- **Andre Solowiey** – Assembly & Testing

---

## Project Goal
The objective was to design and implement a wireless control system that allows a robotic hand to emulate the individual finger movements of a human operator. This project integrates:
- **Analog Data Acquisition:** 10-bit ADC sampling of flex sensors.
- **Wireless Communication:** SPI-based NRF24L01+ data transmission.
- **Actuation:** Precise PWM generation using AVR Timer1 and interrupts to drive 5 high-torque servos.

---

## System Architecture

### 1. Master Unit (Control Glove)
The glove serves as the input device, capturing the degree of bend for each finger.
- **Sensors:** 5× Flex sensors configured in voltage divider circuits.
- **Processing:** Arduino (ATmega328P) samples analog voltages via the onboard ADC.
- **Transmission:** Data is packetized and sent wirelessly via an **NRF24L01+** module using the **SPI** protocol.

### 2. Slave Unit (Robotic Hand)
The robotic hand acts as the receiver and actuator.
- **Reception:** An NRF24L01+ module receives the sensor data packets.
- **Processing:** The microcontroller maps the 10-bit sensor values to specific servo pulse widths (600µs – 2400µs).
- **Actuation:** **AVR Timer1** is configured in CTC mode with interrupts to generate stable PWM signals for 5 servos simultaneously, ensuring smooth and responsive motion.

---

##  Hardware Specifications

| Component | Description |
| :--- | :--- |
| **Microcontrollers** | 2× Arduino Uno (ATmega328P) |
| **Wireless** | 2× NRF24L01+ Transceivers (2.4GHz) |
| **Sensors** | 5× Flex Sensors (2.2" or 4.5") |
| **Actuators** | 5× MG996R / SG90 Servos |
| **Power** | External 5V/2A DC Power Supply (for Servos) |
| **Frame** | 3D-Printed Robotic Hand Assembly |

---

## Software Implementation

### Key Technical Features
- **Custom PWM Generation:** Bypassed standard libraries to use **AVR Timer1** and **Interrupt Service Routines (ISRs)**. This allowed for centralized control of 5 servos with high precision and minimal jitter.
- **SPI Communication:** Implemented the Serial Peripheral Interface to interface with the NRF24L01+ modules, handling data packetization and transmission logic.
- **ADC Mapping:** Developed a calibration routine to map raw analog sensor data to the physical range of motion of the robotic fingers.
