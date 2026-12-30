# RAILLOAD-IoT 🚂
### IoT-Based Railway Wagon Loading Monitoring and Overload Prevention System

**A smart railway freight monitoring concept combining embedded systems, sensor-based loading estimation, operator alerts, and digital monitoring.**

![Platform](https://img.shields.io/badge/Platform-ESP32-red?style=flat-square&logo=espressif)
![Simulation](https://img.shields.io/badge/Simulation-Wokwi-blue?style=flat-square)
![Language](https://img.shields.io/badge/Language-Embedded%20C%2FC%2B%2B-orange?style=flat-square)
![CAD](https://img.shields.io/badge/Design-3D%20CAD-green?style=flat-square)
![Project](https://img.shields.io/badge/Status-Prototype%20%7C%20Simulation-informational?style=flat-square)

---

## 1. Project Overview

RAILLOAD-IoT is an IoT-based railway wagon loading monitoring concept developed to explore how embedded sensing and digital monitoring can help reduce overloading and underloading during freight operations.

The proposed system combines wagon identification, loading estimation, surface-distance measurement, operator feedback, and digital monitoring into an integrated architecture.

The prototype uses an ESP32 development board and a Wokwi simulation to demonstrate loading-status classification and operator alerts. A 3D CAD model illustrates the proposed wagon, scanning gantry, and weighbridge arrangement.

The central objective is to move towards a more organised, sensor-assisted approach to railway freight loading.

## 2. Problem Statement

Incorrect loading of railway freight wagons can create operational inefficiencies and safety concerns.

Conventional loading workflows may involve separate measurement systems, manual observations, and disconnected records.

RAILLOAD-IoT explores an integrated approach that can support:

- Monitoring of estimated wagon loading.
- Identification of loading conditions.
- Detection and indication of potential overload.
- Estimation of material volume using surface measurements.
- Digital recording and monitoring of operational information.

## 3. Proposed System Architecture

The proposed architecture consists of the following functional stages:

1. **Wagon identification:** RFID-based identification of individual wagons.
2. **Surface measurement:** A LiDAR or Time-of-Flight sensor scans the material surface.
3. **Loading estimation:** Material volume and calibrated density are used to estimate the material mass.
4. **Weight verification:** A weighbridge arrangement provides an independent weight measurement.
5. **Embedded processing:** An ESP32-based controller processes sensor information and determines the loading condition.
6. **Operator feedback:** Visual indicators and an audible alarm communicate the loading status.
7. **Digital monitoring:** A monitoring interface is proposed for displaying operational information and maintaining records.

The current Wokwi implementation demonstrates a simplified subset of this architecture.

## 4. Prototype Implementation

The ESP32 simulation demonstrates three loading conditions using a potentiometer as a substitute for the proposed load-cell measurement input.

| Simulated condition | Weight range | Operator indication |
|---|---:|---|
| Underloading | Below 67 tonnes | Amber LED |
| Optimal loading | 67–73 tonnes | Green LED |
| Overloading | Above 73 tonnes | Red LED and buzzer |

The demonstration uses a configurable target carrying capacity of 70 tonnes and a tolerance of ±3 tonnes.

### Implemented simulation components

| Component | Function |
|---|---|
| ESP32 | Main embedded controller |
| Potentiometer | Simulated load-cell input |
| HC-SR04 ultrasonic sensor | Distance-measurement substitute for the proposed LiDAR/ToF sensor |
| SSD1306 OLED | Local status and measurement display |
| Red LED | Overload indication |
| Amber LED | Loading indication |
| Green LED | Optimal loading indication |
| Buzzer | Audible overload alert |
| RC522 RFID module | Included in the circuit design; RFID reading is not yet implemented in the submitted firmware |

**Important:** The potentiometer does not measure actual wagon weight. Its ADC reading is scaled to a demonstration range of 0–80 tonnes. Similarly, the HC-SR04 provides ultrasonic distance readings rather than LiDAR surface mapping.

## 5. Simulation Results

The Wokwi prototype was tested under different simulated loading conditions.

| Test | Expected behaviour | Observed result |
|---|---|---|
| Underloading | Amber LED and loading status | Demonstrated |
| Optimal loading | Green LED and optimal status | Demonstrated |
| Overloading | Red LED and buzzer | Confirmed |

The ESP32 also updates the OLED and sends measurement information to the Serial Monitor.

These results demonstrate the prototype's programmed classification and alert behaviour in simulation. They do not establish the accuracy of a real railway weighing system.

## 6. Project Visuals

### 3D CAD concept

![RAILLOAD-IoT 3D CAD model](assets/railway-3d-model.png)

The CAD concept illustrates a freight wagon, scanning gantry, and proposed loading measurement arrangement.

### Monitoring dashboard concept

![RAILLOAD-IoT monitoring dashboard](assets/scada-dashboard.png)

A visualisation concept for displaying wagon information, sensor status, estimated loading, and system events. This is a design illustration, not a verified live SCADA connection.

### Wokwi simulation results

**Underloading**

![Underloading simulation](assets/normal-loading.png)

**Optimal loading**

![Optimal loading simulation](assets/optimal-loading.png)

**Overloading**

![Overload simulation](assets/overload-warning.png)

## 7. Hardware and Software Technologies

### Hardware and embedded platform

- ESP32 development board
- SSD1306 OLED display
- HC-SR04 ultrasonic sensor
- Potentiometer for simulated load input
- RC522 RFID module in the circuit design
- Red, amber, and green LEDs
- Buzzer

### Proposed hardware for further development

- Load cells with HX711 signal-conditioning modules
- VL53L0X or another suitable LiDAR/ToF sensing arrangement
- Calibrated weighbridge system
- RFID-based wagon identification and data association

### Software and development tools

- Embedded C/C++
- Arduino framework
- Wokwi simulation platform
- Visual Studio Code
- OpenSCAD
- 3D STL model files

## 8. Repository Structure

```text
RAILLOAD-IoT/
│
├── assets/
│   ├── normal-loading.png
│   ├── optimal-loading.png
│   ├── overload-warning.png
│   ├── railway-3d-model.png
│   └── scada-dashboard.png
│
├── CAD/
│   ├── openscad/
│   │   └── main_animation.scad
│   └── stl/
│       ├── part_body.stl
│       ├── part_bogie_frame.stl
│       ├── part_gantry_beam.stl
│       ├── part_gantry_post.stl
│       ├── part_sleeper.stl
│       ├── part_tof_bracket.stl
│       ├── part_wb_base.stl
│       └── part_wb_deck.stl
│
├── documentation/
│   └── RAILLOAD-IoT.pptx
│
├── simulation/
│   └── wokwi/
│       ├── diagram.json
│       ├── libraries.txt
│       ├── sketch.ino
│       └── wokwi-project.txt
│
└── README.md
```

## 9. Running the Wokwi Simulation

1. Open the Wokwi ESP32 project.
2. Load the files from `simulation/wokwi/`.
3. Ensure the required Adafruit GFX and Adafruit SSD1306 libraries are available.
4. Start the simulation.
5. Adjust the potentiometer to simulate different loading values.
6. Observe the OLED, LEDs, buzzer, and Serial Monitor.

The ESP32 Serial Monitor is configured for **115200 baud**.

### Loading thresholds

```cpp
const float TARGET_CC = 70.0;
const float TOLERANCE = 3.0;
```

The demonstration classifies loading using the following logic:

```text
Weight < 67 tonnes
    → Underloading

67 tonnes ≤ Weight ≤ 73 tonnes
    → Optimal loading

Weight > 73 tonnes
    → Overload warning
```

## 10. Current Limitations

The current implementation is an educational prototype and simulation, not a complete railway deployment.

- The potentiometer substitutes for a load-cell measurement input.
- The HC-SR04 substitutes for the proposed LiDAR/ToF sensing stage.
- Actual material volume reconstruction and density-based mass estimation are not implemented in the ESP32 firmware.
- RFID hardware is present in the circuit design, but RFID reading and wagon identification are not implemented in the submitted firmware.
- The SCADA dashboard is a concept visualisation, not a live-connected monitoring application.
- Actual weighbridge integration, sensor calibration, and field testing remain future work.
- The simulated 70-tonne target and tolerance are demonstration parameters, not verified railway operating limits.

## 11. Future Development

Potential development directions include:

- Integration of actual load cells and HX711 modules.
- LiDAR/ToF-based material surface scanning.
- RFID-based wagon identification.
- Calibrated volume and mass estimation.
- Integration with an actual weighbridge measurement system.
- Wireless data transmission and centralised monitoring.
- Event logging and historical loading records.
- Field testing and calibration using suitable reference instruments.

## 12. Project Background

This concept was developed and presented as an engineering prototype during a hackathon project.

The work involved exploring an embedded monitoring approach, developing the Wokwi ESP32 simulation, and preparing a 3D CAD representation of the proposed railway loading arrangement.

The repository documents the available prototype files and the current development stage.

## 13. Contributors

**Project:** RAILLOAD-IoT

**Project contributor:** B. S. Ashvind

Additional team members and their contributions can be acknowledged here once their names and roles are confirmed.

---

**RAILLOAD-IoT — Exploring smarter, sensor-assisted railway freight loading through embedded systems and digital monitoring.**