#include <Arduino.h>
#include <ESP32Servo.h>

constexpr uint8_t kServoPin = 18;            // Change to your actual servo signal pin
constexpr uint16_t kMinPulseWidthUs = 500;   // Adjust if your servo needs different min
constexpr uint16_t kMaxPulseWidthUs = 2500;  // Adjust if your servo needs different max
constexpr uint16_t kServoRangeDegrees = 270; // DS3225 supports 270 deg
constexpr uint32_t kMoveDurationMs = 10000;  // 10s for each direction
constexpr uint32_t kUpdateIntervalMs = 20;   // 20ms update interval

Servo servo;

void setup() {
	ESP32PWM::allocateTimer(0);
	ESP32PWM::allocateTimer(1);
	ESP32PWM::allocateTimer(2);
	ESP32PWM::allocateTimer(3);
	servo.setPeriodHertz(50); // Standard 50Hz for servos
	servo.attach(kServoPin, kMinPulseWidthUs, kMaxPulseWidthUs);
}

void loop() {
	// Sweep from 0 to 270 degrees in 10s
	for (uint32_t t = 0; t <= kMoveDurationMs; t += kUpdateIntervalMs) {
		float progress = (float)t / kMoveDurationMs;
		uint16_t angle = (uint16_t)(progress * kServoRangeDegrees);
		servo.write(angle);
		delay(kUpdateIntervalMs);
	}
	// Sweep back from 270 to 0 degrees in 10s
	for (uint32_t t = 0; t <= kMoveDurationMs; t += kUpdateIntervalMs) {
		float progress = (float)t / kMoveDurationMs;
		uint16_t angle = (uint16_t)((1.0f - progress) * kServoRangeDegrees);
		servo.write(angle);
		delay(kUpdateIntervalMs);
	}
}
