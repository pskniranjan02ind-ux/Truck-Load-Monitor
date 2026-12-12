#include "HX711.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define DOUT 3
#define CLK  2
HX711 scale;

// Motor pins
#define ENA 5
#define IN1 6
#define IN2 7

// Button pins
#define BTN_FWD 8
#define BTN_BACK 9

float calibration_factor = -23500;
float truck_drum_weight = 5000;
float motor_max_torque = 20000; // max torque g.cm

void setup() {
Serial.begin(9600);
scale.begin(DOUT, CLK);
scale.set_scale();
scale.tare();
scale.set_scale(calibration_factor);

pinMode(ENA, OUTPUT);
pinMode(IN1, OUTPUT);
pinMode(IN2, OUTPUT);

pinMode(BTN_FWD, INPUT_PULLUP);
pinMode(BTN_BACK, INPUT_PULLUP);

if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
Serial.println(F("SSD1306 allocation failed"));
for(;;);
}
display.clearDisplay();
}

void loop() {

long rawValue = scale.read();
float total_weight = scale.get_units(10);

// Dead-zone fix
if(total_weight > -3 && total_weight < 3) total_weight = 0;

float load_weight = total_weight - truck_drum_weight;
if(load_weight < 0) load_weight = 0; // remove negative load

float required_torque = load_weight * 2;
float applied_torque = 0;
bool motor_can_lift = required_torque <= motor_max_torque;

bool forward = !digitalRead(BTN_FWD);
bool backward = !digitalRead(BTN_BACK);

String motor_state = "STOPPED";

// Motor logic with buttons
if(forward && motor_can_lift) {
digitalWrite(IN1, HIGH);
digitalWrite(IN2, LOW);
analogWrite(ENA, 200);
applied_torque = (200.0 / 255.0) * motor_max_torque;
motor_state = "FORWARD";
}
else if(backward) {
digitalWrite(IN1, LOW);
digitalWrite(IN2, HIGH);
analogWrite(ENA, 200);
applied_torque = (200.0 / 255.0) * motor_max_torque;
motor_state = "BACKWARD";
}
else {
analogWrite(ENA, 0);
digitalWrite(IN1, LOW);
digitalWrite(IN2, LOW);
applied_torque = 0;
motor_state = "STOPPED";
}

// OLED display
display.clearDisplay();
display.setTextSize(1);
display.setTextColor(SSD1306_WHITE);
display.setCursor(0,0);
display.print("Weight: "); display.print(total_weight,1); display.println("g");
display.print("Load: "); display.print(load_weight,1); display.println("g");
display.print("Req Torque: "); display.print(required_torque,0); display.println(" g.cm");
display.print("Motor Torque: "); display.print(applied_torque,0); display.println(" g.cm");
display.print("Can Lift: "); display.println(motor_can_lift ? "YES" : "NO");
display.print("Motor: "); display.println(motor_state);
display.display();

delay(200);
}
As per this code why after giving weight reqtorque and motor torque is zero why

