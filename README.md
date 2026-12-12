# Smart Truck Load Monitoring and Motorized Lift Control System

# Project Overview

The Smart Truck Load Monitoring and Motorized Lift Control System is an Arduino Nano-based project designed to measure truck load weight, display load information, and control a motorized lifting mechanism using push buttons.

The system uses a load cell and HX711 amplifier to measure weight. An OLED display shows the measured weight, estimated load, required torque, motor torque, lifting capability, and motor status.

The motor is controlled using an L298N motor driver, with separate buttons for forward and backward movement.

# Features

- Real-time weight measurement using a load cell and HX711 module.
- OLED display for monitoring load information.
- Calculation of estimated load weight.
- Basic motor torque requirement estimation.
- Lifting-capacity check based on the configured motor limit.
- Push-button-controlled forward and backward motor movement.
- Motor stops when neither button is pressed.

# Components Used

| Component | Purpose |
|-----------|---------|
| Arduino Nano CH340 | Main controller |
| 10 kg Load Cell | Weight measurement |
| HX711 24-bit Module | Load cell signal amplifier |
| 0.96-inch OLED Display | Displaying system information |
| L298N Motor Driver | Controlling motor direction and speed |
| 12V 10 RPM Gear Motor | Motorized lifting mechanism |
| 12V 1.3Ah Battery | Power supply |
| LM2596 Buck Converter | Voltage regulation |
| Push Button Switches | Forward and backward control |
| Connecting Wires | Circuit connections |
| Breadboard | Prototype circuit assembly |

# Pin Connections

### HX711 Load Cell Module

- DOUT → Arduino D3
- CLK → Arduino D2

### L298N Motor Driver

- ENA → Arduino D5
- IN1 → Arduino D6
- IN2 → Arduino D7

### Push Buttons

- Forward Button → Arduino D8
- Backward Button → Arduino D9

### OLED Display

- SDA → Arduino A4
- SCL → Arduino A5
- VCC → Suitable supply voltage for the display module
- GND → GND

# Working Principle

1. The load cell senses the weight placed on the truck platform.
2. The HX711 module converts the load-cell signal into readings that the Arduino can process.
3. The Arduino calculates the total weight and estimated load weight.
4. The required motor torque is estimated using a simple calculation.
5. The OLED displays the weight, load, torque values, lifting capability, and motor status.
6. When the forward button is pressed, the motor moves forward if the calculated load is within the configured limit.
7. When the backward button is pressed, the motor moves backward.
8. When no button is pressed, the motor stops.


# Code Configuration

The Arduino sketch uses these initial values:

- Calibration Factor: "-23500"
- Truck Drum Weight: "5000 g"
- Maximum Motor Torque Setting: "20000 g.cm"
- OLED I2C Address: "0x3C"

These are configured example values and should be calibrated and validated for the actual hardware.

# Project Code

The main Arduino program is available in:

"code.ino"

The program uses HX711 for weight measurement, Adafruit SSD1306 for OLED output, and Arduino digital/PWM pins for motor and button control.

# Important Notes

- The torque calculation in this prototype is an approximation, not a measured motor torque.
- The calibration factor and empty-drum weight must be adjusted for the actual setup.
- The current sketch does not implement the ACS712, HC-SR04, MPU6050, or limit switch shown in the component list and project diagrams.
- The backward motor movement is not protected by the overload check in the current sketch.
- This is an educational prototype, not a certified truck lifting safety system. Do not use it to lift real heavy loads without appropriate mechanical protection, limit switches, overload protection, and safety testing.

# Future Enhancements

- Integrate ultrasonic distance measurement.
- Add current monitoring using ACS712.
- Add MPU6050-based motion monitoring.
- Implement limit-switch-based stopping.
- Improve overload protection and motor control.
- Add data logging and monitoring features.

# Project Status

Arduino-based hardware prototype with weight measurement, OLED monitoring, and push-button motor control.

## Prototype
![Prototype](prototype.jpeg)

## Certificate
![Certificate](certificate.jpeg)
