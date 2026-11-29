// Test Code for the GPIOViewer development
// Adjust Last tested on in the example.
//
#include "src/gpio_viewer.h"
#include <WiFi.h>
#include <SimpleRotary.h>
#include "secrets.h"

GPIOViewer gpio_viewer;

struct PWM_PINS
{
  int pin;
  uint32_t level;
};

#define TEST_ESP32_S3
// #define TEST_NO_EXTENDED_SOC // example Xiao ESP32-C3
// #define TEST_ESP32
// #define DEBUG_TEST

#ifdef DEBUG_TEST
#define POT_PIN 11 // GPIO11 (ADC2_CH0)

#endif
#ifdef TEST_ESP32
#define ROTARY_PIN_A 23
#define ROTARY_PIN_B 22
#define ROTARY_PUSH_BUTTON 22 // Not used
#define SLOW_PWM_PIN 27

SimpleRotary rotary(ROTARY_PIN_A, ROTARY_PIN_B, ROTARY_PUSH_BUTTON);

int test_digital_pins[] = {33, 25, 26};
const int testDigitalPinsCount = sizeof(test_digital_pins) / sizeof(test_digital_pins[0]);
int currentLed = 0; // Start with the first LED

const int analogPinsCount = 3;
int test_analog_pins[analogPinsCount] = {32, 19, 18};
byte analogValue = 0;

const int freq = 200;
const int resolution = 16;

PWM_PINS test_pwm_pins[] = {{15, 0}, {2, 0}, {0, 0}, {4, 0}};
const int testPWMPinsCount = sizeof(test_pwm_pins) / sizeof(test_pwm_pins[0]);
#endif

#ifdef TEST_ESP32_S3
// Test ESP32-S3
#define INPUT_PIN 1
#define ROTARY_PIN_A 41
#define ROTARY_PIN_B 42
#define ROTARY_PUSH_BUTTON 42 // Not used

#define SLOW_PWM_PIN 20

SimpleRotary rotary(ROTARY_PIN_A, ROTARY_PIN_B, ROTARY_PUSH_BUTTON);

int test_digital_pins[] = {15, 4, 2};
const int testDigitalPinsCount = sizeof(test_digital_pins) / sizeof(test_digital_pins[0]);
int currentLed = 0; // Start with the first LED

const int analogPinsCount = 1;
int test_analog_pins[analogPinsCount] = {7};
int analogValue = 0;

const int freq = 1000;
const int resolution = 10;

PWM_PINS test_pwm_pins[] = {{17, 0}, {18, 0}, {8, 0}, {3, 0}};
const int testPWMPinsCount = sizeof(test_pwm_pins) / sizeof(test_pwm_pins[0]);
#endif

#ifdef TEST_NO_EXTENDED_SOC
#define INPUT_PIN 2

#define SLOW_PWM_PIN 20

int test_digital_pins[] = {3, 4, 6};
const int testDigitalPinsCount = sizeof(test_digital_pins) / sizeof(test_digital_pins[0]);
int currentLed = 0; // Start with the first LED

const int analogPinsCount = 1;
int test_analog_pins[analogPinsCount] = {7};
int analogValue = 0;

const int freq = 1000;
const int resolution = 10;

PWM_PINS test_pwm_pins[] = {{10, 0}, {9, 0}, {8, 0}, {20, 0}};
const int testPWMPinsCount = sizeof(test_pwm_pins) / sizeof(test_pwm_pins[0]);
#endif

void setup()
{
  Serial.begin(115200);

  gpio_viewer.connectToWifi(ssid, password);

#if defined(TEST_ESP32) || defined(TEST_ESP32_S3)
  test1_setup();
#endif

#ifdef DEBUG_TEST
  analogReadResolution(12);                   // 0–4095
  analogSetPinAttenuation(POT_PIN, ADC_11db); // full 0–3.3 V span
#endif

#ifdef TEST_ESP32_S3
  if (psramFound())
  {
    uint8_t *largeMemoryBlock = (uint8_t *)malloc(4 * 1024 * 1024); // 4MB

    if (largeMemoryBlock == nullptr)
    {
      Serial.println("Memory allocation failed!");
    }
    else
    {
      Serial.println("Memory allocation successful.");
    }
  }
#endif

  gpio_viewer.setSamplingInterval(75);
  gpio_viewer.begin();
}

void loop()
{
#ifdef DEBUG_TEST
  test_loop_debug();
#endif
#if defined(TEST_ESP32) || defined(TEST_ESP32_S3)
  test1_loop();
#endif
}

#ifdef DEBUG_TEST
void test_loop_debug() {
  int raw = analogRead(POT_PIN);
  float volts = raw * (3.3f / 4095.0f);

  Serial.printf("GPIO%d raw=%d  volts=%.3f\n", POT_PIN, raw, volts);

  delay(1000); // once per second
}
#endif

#if defined(TEST_ESP32) || defined(TEST_ESP32_S3)
uint32_t getMaxLedcDuty(int resolution)
{
#if ESP_ARDUINO_VERSION_MAJOR >= 4
  return 1UL << resolution;
#else
  return (1UL << resolution) - 1;
#endif
}

void slowPWMPin(void *pvParameters)
{
  const int slowResolution = 8;
  const uint32_t maxDuty = getMaxLedcDuty(slowResolution);
  uint32_t level = 0;
  ledcAttach(SLOW_PWM_PIN, 5000, slowResolution);

  for (;;)
  {
    ledcWrite(SLOW_PWM_PIN, level);
    delay(2000);
    level = level == maxDuty ? 0 : min(level + 20, maxDuty);
  }
}

void TestPWMPin(void *pvParameters)
{
  // Setup
  const uint32_t maxDuty = getMaxLedcDuty(resolution);
  const uint32_t dutyStep = maxDuty / testPWMPinsCount;
  for (int i = 0; i < testPWMPinsCount; i++)
  {
    ledcAttach(test_pwm_pins[i].pin, freq, resolution);
    test_pwm_pins[i].level = (i + 1) * dutyStep;
  }
  for (int i = 0; i < analogPinsCount; i++)
  {
    pinMode(test_analog_pins[i], OUTPUT);
  }

  // Loop
  for (;;)
  {
    for (int i = 0; i < testPWMPinsCount; i++)
    {
      auto &pwmPin = test_pwm_pins[i];
      ledcWrite(pwmPin.pin, pwmPin.level);
      delay(150);
      pwmPin.level = pwmPin.level == maxDuty ? 0 : min(pwmPin.level + dutyStep, maxDuty);
    }
  }
}

void TestDigitalPin(void *pvParameters)
{
  // Setup
  for (int i = 0; i < testDigitalPinsCount; i++)
  {
    pinMode(test_digital_pins[i], OUTPUT);
    digitalWrite(test_digital_pins[i], LOW);
  }

  // Loop
  while (true)
  {
    for (int i = 0; i < testDigitalPinsCount; i++)
    {
      if (digitalRead(test_digital_pins[i]) == LOW)
      {

        digitalWrite(test_digital_pins[i], HIGH);
      }
      else
      {
        digitalWrite(test_digital_pins[i], LOW);
      }
    }
    delay(300);
  }
}
void TestAnalogPin(void *pvParameters)
{
  // Setup

  // Loop
  while (true)
  {
    for (int i = 0; i < analogPinsCount; i++)
    {
      analogValue += (i * 3);
      if (analogValue > 255)
      {
        analogValue = 0;
      }
      analogWrite(test_analog_pins[i], analogValue++);
    }

    delay(300);
  }
}

void test1_setup()
{
  // pinMode(INPUT_PIN,INPUT_PULLUP);

  // xTaskCreate(readRotaryEncoderTask, "ReadRotaryEncoder", 2048, NULL, 1, NULL);
  xTaskCreate(slowPWMPin, "slowPWMPin", 2048, NULL, 1, NULL);
  xTaskCreate(TestPWMPin, "TestPWMPin", 2048, NULL, 1, NULL);
  xTaskCreate(TestDigitalPin, "TestDigitalPin", 2048, NULL, 1, NULL);
  xTaskCreate(TestAnalogPin, "TestAnalogPin", 2048, NULL, 1, NULL);
}
void test1_loop()
{
  delay(1);
}

void updateLeds()
{
  for (int i = 0; i < testDigitalPinsCount; i++)
  {
    digitalWrite(test_digital_pins[i], i == currentLed ? HIGH : LOW);
  }
}
#endif

// void readRotaryEncoderTask(void *pvParameters)
// {
//   for (;;)
//   { // Infinite loop
//     readRotaryEncoder();
//     vTaskDelay(pdMS_TO_TICKS(10)); // Delay for debouncing, adjust as needed
//   }
// }

// void readRotaryEncoder(void)
// {
//   byte i;
//   i = rotary.rotate();

//   if (i == 1)
//   {
//     currentLed = (currentLed - 1 + testDigitalPinsCount) % testDigitalPinsCount;
//     updateLeds();
//     Serial.println("CounterClockwise");
//   }

//   if (i == 2)
//   {
//     currentLed = (currentLed + 1) % testDigitalPinsCount;
//     updateLeds();
//     Serial.println("Clockwise");
//   }
// }
