# IoT-Vehicle-Tracking-System
# 🚗 IoT-Based Vehicle Tracking and Theft Prevention System

An Internet of Things (IoT)-based vehicle tracking and theft prevention system using ESP32, simulated GPS, geofencing, MQTT communication, and a Node-RED dashboard.

The system monitors the simulated vehicle's location, calculates its distance from a predefined home location, and generates a theft alert when it moves beyond a 200-metre geofence boundary.

**Project developed and tested using Wokwi ESP32 Simulator.**

---

## 📌 Project Overview

Vehicle theft is a major concern. This project demonstrates an IoT-based approach to vehicle monitoring and theft alerts.

The ESP32 simulates GPS coordinates and continuously calculates the distance between the vehicle and its predefined home location.

If the vehicle moves beyond the configured 200-metre boundary, the system changes its security status to **THEFT ALERT** and activates a simulated LED and buzzer.

Vehicle information is transmitted using MQTT and displayed on a Node-RED dashboard.

---

## 🎯 Objectives

- Simulate real-time vehicle location tracking.
- Calculate distance using GPS coordinates.
- Implement a geofencing mechanism.
- Detect movement beyond a predefined boundary.
- Generate theft alerts using an LED and buzzer simulation.
- Transmit vehicle information using MQTT.
- Display vehicle information through a Node-RED dashboard.

---

## 🛠️ Technologies Used

| Component | Technology |
|---|---|
| Microcontroller | ESP32 |
| Simulation Platform | Wokwi |
| Programming Language | C++ |
| GPS | Simulated GPS coordinates |
| Communication Protocol | MQTT |
| MQTT Broker | HiveMQ Public Broker |
| Dashboard | Node-RED Dashboard 2 |
| Connectivity | Wi-Fi |

---

## ⚙️ System Architecture

```text
       Simulated GPS
             |
             v
          ESP32
             |
             v
     Distance Calculation
             |
             v
        Geofencing
       (200 metres)
             |
       +-----+------+
       |            |
       v            v
     SAFE       THEFT ALERT
       |            |
       v            v
   LED OFF       LED ON
   Buzzer OFF    Buzzer ON
       |            |
       +-----+------+
             |
             v
       MQTT Broker
             |
             v
         Node-RED
             |
             v
      Web Dashboard
```

---

## 🔍 Working Principle

1. The ESP32 connects to the Wi-Fi network.
2. The system connects to the MQTT broker.
3. Simulated GPS coordinates represent the vehicle's location.
4. The ESP32 calculates the distance from the predefined home location.
5. The calculated distance is compared with the 200-metre geofence boundary.
6. If the distance is below or equal to 200 metres, the status is `SAFE`.
7. If the distance exceeds 200 metres, the status changes to `THEFT ALERT`.
8. The simulated LED and buzzer activate during an alert.
9. Vehicle information is published to the MQTT broker.
10. Node-RED receives and displays the information on the dashboard.

---

## 🚨 Geofencing Logic

The project uses a geofence threshold of:

**200 metres**

| Distance | Security Status |
|---|---|
| 0 metres | SAFE |
| 78.75 metres | SAFE |
| 157.49 metres | SAFE |
| 236.24 metres | THEFT ALERT |
| 314.98 metres | THEFT ALERT |
| 393.73 metres | THEFT ALERT |

---

## 📡 MQTT Data Format

The ESP32 publishes vehicle information in JSON format.

Example:

```json
{
  "latitude": 12.973099,
  "longitude": 77.596107,
  "speed": 20.00,
  "distance": 236.24,
  "status": "THEFT ALERT"
}
```

**MQTT Topic:**

```text
vehicle/data
```

**Broker:**

```text
broker.hivemq.com
```

**Port:** `1883`

Note: The public MQTT broker is used for educational simulation only. Do not publish real vehicle locations or sensitive information to this public topic.

---

## 📊 Dashboard Features

The Node-RED dashboard displays:

- Vehicle latitude
- Vehicle longitude
- Vehicle speed
- Distance from home location
- Vehicle security status

The dashboard displays `SAFE` when the vehicle is within the geofence and `THEFT ALERT` when it crosses the boundary.

---

## 🧪 Simulation Results

The project was tested successfully using the Wokwi ESP32 simulator.

Test observations:

- Wi-Fi connected successfully.
- MQTT connected successfully.
- GPS coordinates changed during simulation.
- Distance calculation worked correctly.
- Geofence detection worked at the 200-metre threshold.
- MQTT messages were published successfully.
- Both SAFE and THEFT ALERT conditions were observed.

---

## 📁 Project Structure

```text
IoT-Vehicle-Tracking-System/
│
├── sketch.ino
├── diagram.json
├── flows.json
├── README.md
│
└── screenshots/
    ├── wokwi-simulation.png
    ├── safe-status.png
    └── theft-alert.png
```

---

## ▶️ How to Run the Project

### Step 1: Open Wokwi

Visit https://wokwi.com/projects/new/esp32

### Step 2: Upload the ESP32 Code

Copy the contents of `sketch.ino` into the Wokwi code editor.

### Step 3: Run the Simulation

Start the simulation and open the Serial Monitor.

### Step 4: Start Node-RED

Run Node-RED on your computer and import `flows.json`.

### Step 5: Open the Dashboard

Visit:

```text
http://localhost:1880/dashboard
```

### Step 6: Observe the Results

Monitor the simulated GPS information and security status on the dashboard.

---

## 🔮 Future Enhancements

- Integration with a physical GPS module.
- Integration with a real vehicle tracking device.
- Secure MQTT communication and authentication.
- Mobile application for vehicle monitoring.
- GPS map visualization.
- Notifications through email or mobile applications.
- Improved alert and monitoring features.

---

## ⚠️ Project Limitations

- GPS coordinates are simulated, not received from a physical GPS module.
- The vehicle movement is simulated.
- LED and buzzer alerts are simulated in Wokwi.
- The project has not been tested on a real vehicle.
- The public MQTT broker is intended for demonstration purposes.

This project is an educational prototype and does not provide actual vehicle immobilization or theft protection.

---

## 👨‍💻 Author

**GitHub:** [@mr6975444-design](https://github.com/mr6975444-design)

**Project Repository:** [IoT-Vehicle-Tracking-System](https://github.com/mr6975444-design/IoT-Vehicle-Tracking-System)

---

## 📜 License

This project is available for educational and learning purposes. You may add an MIT License if you want to permit reuse and modification under its terms.

---

⭐ If you find this project useful, consider giving the repository a star!


<img width="1440" height="894" alt="Screenshot 2026-12-17 at 8 04 17 PM" src="https://github.com/user-attachments/assets/18e7503d-eaaf-4e82-be8f-6fc192929fc2" />
<img width="1306" height="731" alt="Screenshot 2026-12-17 at 8 03 19 PM" src="https://github.com/user-attachments/assets/eaf82917-9106-4375-92e3-43838b2f059a" />
<img width="1440" height="894" alt="Screenshot 2026-12-17 at 8 02 41 PM" src="https://github.com/user-attachments/assets/fb2d2b3e-1656-4e96-83e9-9ae709bac6b8" />
<img width="1440" height="894" alt="Screenshot 2026-12-17 at 8 02 25 PM" src="https://github.com/user-attachments/assets/d2ec11c8-4c2e-45bf-a390-66443f3e7cfe" />

