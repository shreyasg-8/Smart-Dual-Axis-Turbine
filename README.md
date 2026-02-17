# Smart Dual-Axis Wind Turbine Control 🌬️⚡

### A Hardware-in-the-Loop (HIL) Prototype for Aerodynamic Optimization

**Author:** [G Shreyas Kamath]  
**Department:** Department of Physics / Electronics  
**Project Status:** Component Validation Complete ✅ | System Integration In-Progress 🔄

---

## 📖 Project Overview
Standard wind turbines suffer from **Cosine Losses** (yaw misalignment) and **Aerodynamic Stall** (fixed blade angles). This project implements an active control system to automate two degrees of freedom.

To validate the control logic, the system was divided into two distinct **Hardware-in-the-Loop (HIL) Modules**:
1.  **Module A:** Active Yaw Control (Simulated via Light Tracking).
2.  **Module B:** Active Pitch Control (Simulated via Computer Vision).

---

## 🧩 Module 1: Active Yaw Control (Solar Tracker)
* **Objective:** Minimize Yaw Error ($\theta$) to maximize power capture ($P \propto \cos^3 \theta$).
* **Simulation:** Uses a Differential Light Sensing Array (LDRs) to model wind direction sensors.
* **Logic:** PID Loop drives the nacelle to equalize sensor intensity.

![Yaw Block Diagram](https://github.com/shreyasg-8/Smart-Dual-Axis-Turbine/blob/main/Diagrams/solar%20tracker%20diagram.jpeg)


📂 **[View Yaw Control Source Code](https://github.com/shreyasg-8/Smart-Dual-Axis-Turbine/blob/main/src/solartracker/solartracker.ino)**

---

## 🧩 Module 2: Active Pitch Control (Face Tracker)
* **Objective:** Optimize Aerodynamic Lift and provide Storm Protection.
* **Mechanism:** * **Python Script:** Runs on the PC. Uses OpenCV to detect face proximity (simulated wind speed) and sends integer values via Serial (USB).
    * **Arduino Sketch:** Runs on the Microcontroller. Reads the Serial data and maps it to the servo angle for blade feathering.

![Pitch Block Diagram](https://github.com/shreyasg-8/Smart-Dual-Axis-Turbine/blob/main/Diagrams/facetracker%20diagram.jpeg)

📂 **[View Python Logic (Computer Vision)](https://github.com/shreyasg-8/Smart-Dual-Axis-Turbine/blob/main/src/facetrackeropencv.py)**
📂 **[View Arduino Firmware (Servo Control)](https://github.com/shreyasg-8/Smart-Dual-Axis-Turbine/blob/main/src/facetracker/facetracker.ino)**
## 🏗️ System Architecture (Integration)
The final phase combines these modules into a single autonomous unit. The diagram below illustrates how the Arduino (Local Controller) and Python Script (Supervisory SCADA) communicate to manage both axes simultaneously.

![Main System Diagram](https://github.com/shreyasg-8/Smart-Dual-Axis-Turbine/blob/main/Diagrams/Block%20Diagram%20windmill.png)


### Hardware Stack
* **Microcontroller:** Arduino Uno
* **Actuators:** MG995 (Yaw) + 3x SG90 (Pitch)
* **Sensors:** LDR Array + Webcam

---

## 🚀 How to Run the Modules

**To Test Yaw (Solar Tracker):**
1. Connect 4x LDRs and MG995 Servo to Arduino.
2. Upload `src/solartracker.ino`.
3. Use a flashlight to guide the servo.

**To Test Pitch (Face Tracker):**
1. Connect Arduino via USB.
2. upload `src/facetracker.ino`
3. Run `python src/facetrackeropencv.py`.
4. Move your face closer to the camera to trigger the "Storm Protection" servo movement.

---

