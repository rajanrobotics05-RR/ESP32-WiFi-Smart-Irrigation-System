ESP32 Wi-Fi Smart Irrigation & Automatic Plant Watering System

Rajan Robotics | ESP32 Project 12

Overview

This project demonstrates an IoT-based smart irrigation system using an ESP32 DevKit V1, capacitive soil moisture sensor, relay module and DC water pump.

The soil moisture sensor continuously monitors the soil condition. When the soil becomes dry, ESP32 activates the water pump through a relay. The pump stops when the soil reaches the configured wet condition or when the safety runtime limit is reached.

A Wi-Fi web dashboard allows users to monitor soil moisture and control watering using a smartphone or computer.

The ESP32 operates as a Wi-Fi Access Point, so no external internet connection is required.

Features

- Capacitive soil moisture monitoring
- Automatic plant watering
- Relay-controlled DC water pump
- Dry / Moist / Wet soil classification
- Manual pump control through smartphone
- Automatic and Manual operating modes
- Wi-Fi web dashboard
- Maximum pump runtime protection
- No internet connection required

Components Required

Component| Quantity
ESP32 DevKit V1| 1
Capacitive soil moisture sensor| 1
5V relay module| 1
Low-voltage DC water pump| 1
External pump power supply| 1
Water tube| 1
Water container| 1
Jumper wires| As required

Circuit Connections

Soil Moisture Sensor

Sensor Pin| ESP32 Pin
VCC| 3.3V
GND| GND
AO / AOUT| GPIO 34

Relay Module

Relay Pin| ESP32 Connection
IN| GPIO 26
VCC| 5V / VIN, according to module specification
GND| GND

DC Water Pump

Use the relay's COM and NO contacts to switch the positive supply to the pump.

- External supply positive → Relay COM
- Relay NO → Pump positive
- Pump negative → External supply negative

Use a pump-rated power supply. Ensure the relay contacts are rated for the pump's voltage and startup current. Keep the pump and electrical connections protected from water.

The relay input must be compatible with ESP32 3.3V logic. Use an appropriate driver/interface if necessary.

Wi-Fi Configuration

Parameter| Value
SSID| Rajan_Robotics
Password| RR123456
ESP32 IP Address| 192.168.4.1
Dashboard URL| http://192.168.4.1

Operating Modes

Automatic Mode

1. ESP32 reads the soil moisture sensor.
2. If the soil is classified as DRY, the pump starts.
3. The pump stops when the soil is classified as WET.
4. A maximum pump runtime of 10 seconds protects against prolonged operation.

The sensor thresholds must be calibrated for the actual sensor and soil.

Manual Mode

1. Select MANUAL mode from the web dashboard.
2. Use the PUMP ON button to activate watering.
3. Use the PUMP OFF button to stop watering.
4. The 10-second maximum runtime limit remains active.

Changing between modes stops the pump.

Sensor Calibration

The default ADC thresholds are examples:

- DRY_THRESHOLD: 2800
- WET_THRESHOLD: 1800

Calibrate the sensor before operation:

1. Record the reading in dry soil.
2. Record the reading in moderately moist soil.
3. Record the reading in wet soil.
4. Update the thresholds in the Arduino sketch.
5. Verify the sensor reading direction.

The dashboard displays raw ADC readings, not a laboratory-calibrated soil moisture percentage.

Arduino IDE Setup

1. Install the ESP32 board package.
2. Select ESP32 Dev Module.
3. Connect the ESP32 to your computer.
4. Open "ESP32_Smart_Irrigation.ino".
5. Select the correct COM port.
6. Upload the program.
7. Open Serial Monitor at 115200 baud.

No additional Arduino libraries are required.

How to Use

1. Assemble the circuit.
2. Place the capacitive sensor in the plant soil.
3. Position the pump tube securely in the water container and plant pot.
4. Upload the Arduino sketch.
5. Connect your smartphone to "Rajan_Robotics".
6. Enter password "RR123456".
7. Open "http://192.168.4.1".
8. Select AUTO or MANUAL mode.
9. Monitor soil condition and pump status.

Applications

- Home gardening
- Indoor plant watering
- Small-scale smart irrigation demonstrations
- Greenhouse prototypes
- Smart agriculture education

Learning Outcomes

- Capacitive soil moisture sensor interfacing
- ESP32 ADC operation
- Relay interfacing
- DC pump control
- Automatic control logic
- Wi-Fi Access Point configuration
- Web server development
- IoT-based smart agriculture

Future Improvements

- OLED display
- Multiple plant monitoring
- Water tank level monitoring
- Daily watering history
- Scheduled irrigation
- Cloud-based monitoring
- Low-water-level alerts

Safety Precautions

- Use a low-voltage DC pump for this educational prototype.
- Do not connect the pump directly to an ESP32 GPIO.
- Use a properly rated external power supply.
- Keep water away from the ESP32, relay contacts and exposed electrical connections.
- Test the relay and pump before placing them near the plant.
- Never use exposed mains wiring in this student prototype.
- Do not leave the pump operating unattended.

Project Information

Project: ESP32 Project 12
Developed by: Rajan Robotics
Category: ESP32 | IoT | Smart Agriculture
Hardware: ESP32 DevKit V1


![ESP32 Smart Irrigation System](ESP32_Smart_Irrigation_System.png)


Vision to Reality – Rajan Robotics
