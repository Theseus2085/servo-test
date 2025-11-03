#include <Arduino.h>

namespace {
constexpr uint8_t kServoPin = 18;            // Change to the GPIO you wired the servo signal to
constexpr uint8_t kLedcChannel = 0;           // One of the eight LEDC low-speed PWM channels
constexpr uint32_t kPwmFrequencyHz = 50;      // Standard servo PWM frequency (20 ms period)
constexpr uint8_t kPwmResolutionBits = 16;    // Gives fine-grained pulse width control

constexpr uint16_t kMinPulseWidthUs = 500;    // DS3225 spec: ~500 µs at one edge (fully CCW)
constexpr uint16_t kMaxPulseWidthUs = 2500;   // DS3225 spec: ~2500 µs at the other edge (fully CW)
constexpr uint16_t kServoRangeDegrees = 270;  // Mechanical travel for the DS3225

constexpr uint16_t kSweepDurationMs = 15000;  // 15 seconds end-to-end as requested
constexpr uint16_t kUpdateIntervalMs = 20;    // Refresh every 20 ms (~50 Hz)

constexpr uint32_t kCyclePeriodUs = 1000000UL / kPwmFrequencyHz;
constexpr uint32_t kMaxDuty = (1U << kPwmResolutionBits) - 1;

uint32_t startMillis = 0;
bool sweepFinished = false;

uint32_t pulseWidthForAngle(uint16_t angleDegrees) {
  angleDegrees = constrain(angleDegrees, static_cast<uint16_t>(0), kServoRangeDegrees);
  const uint32_t pulseSpan = kMaxPulseWidthUs - kMinPulseWidthUs;
  return kMinPulseWidthUs + (pulseSpan * angleDegrees) / kServoRangeDegrees;
}

void writeServoAngle(uint16_t angleDegrees) {
  const uint32_t pulseWidthUs = pulseWidthForAngle(angleDegrees);
  const uint32_t dutyValue = (pulseWidthUs * kMaxDuty) / kCyclePeriodUs;
  ledcWrite(kLedcChannel, dutyValue);
}
}

void setup() {
  ledcAttachPin(kServoPin, kLedcChannel);
  ledcSetup(kLedcChannel, kPwmFrequencyHz, kPwmResolutionBits);

  writeServoAngle(0);      // Initialise at one end stop
  startMillis = millis();
}

void loop() {
  if (sweepFinished) {
    writeServoAngle(kServoRangeDegrees);  // Hold the servo at the final position
    delay(kUpdateIntervalMs);
    return;
  }

  const uint32_t elapsed = millis() - startMillis;

  if (elapsed >= kSweepDurationMs) {
    sweepFinished = true;
    writeServoAngle(kServoRangeDegrees);
  } else {
    const float progress = static_cast<float>(elapsed) / static_cast<float>(kSweepDurationMs);
    const uint16_t targetAngle = static_cast<uint16_t>(progress * kServoRangeDegrees);
    writeServoAngle(targetAngle);
  }

  delay(kUpdateIntervalMs);
}