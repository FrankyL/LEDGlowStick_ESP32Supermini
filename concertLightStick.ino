#include <Adafruit_NeoPixel.h>
#include <esp_sleep.h>
#include "driver/rtc_io.h"

// ===== CONFIG =====
#define LED_PIN 3               // GPIO pin for WS2812B
#define NUM_LEDS 50             // Number of LEDs in the strip
#define BTN_COLOR 2             // Button for changing color
#define BTN_BRIGHT 4            // Button for changing brightness
#define DEBOUNCE_DELAY 400      // ms debounce

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// ===== State =====
uint8_t colorIndex = 0;
uint8_t brightnessLevel = 1; // 0-4 (5 levels)
const uint8_t maxBrightness = 255;

unsigned long lastPressColor = 0;
unsigned long lastPressBright = 0;

// Predefined colors
uint32_t colors[] = {
  strip.Color(255, 0, 0),    // Red
  strip.Color(255, 30, 30),    // Pink
  strip.Color(255, 50, 0),  // Orange
  strip.Color(255, 200, 0),  // Yellow
  strip.Color(100, 255, 0),    // Greenish Yellow
  strip.Color(0, 255, 0),    // Green
  strip.Color(0, 0, 255),    // Blue
  strip.Color(0, 255, 120),  // Turquiose
  strip.Color(0, 255, 255),  // Cyan
  strip.Color(80, 0, 255),  // Purple
  strip.Color(255, 0, 120),  // Violet
  strip.Color(255, 0, 255),  // Magenta
  
  strip.Color(255, 255, 255) // White
};
const uint8_t numColors = sizeof(colors) / sizeof(colors[0]);

void setup() {
  Serial.begin(115200);
  pinMode(BTN_COLOR, INPUT_PULLUP);
  pinMode(BTN_BRIGHT, INPUT_PULLUP);

  strip.begin();
  strip.show(); // Initialize LEDs to off
  applySettings();
}

void loop() {
  if (digitalRead(BTN_COLOR) == LOW && (millis() - lastPressColor > DEBOUNCE_DELAY)) {
    lastPressColor = millis();
    nextColor();
    Serial.println("colorPress");
  }

  if (digitalRead(BTN_BRIGHT) == LOW && (millis() - lastPressBright > DEBOUNCE_DELAY)) {
    lastPressBright = millis();
    nextBrightness();
    Serial.println("brightnessPress");
  }
}

// ===== FUNCTIONS =====

void nextColor() {
  colorIndex = (colorIndex + 1) % numColors;
  applySettings();
}

void nextBrightness() {
  brightnessLevel = (brightnessLevel + 1) % 5; // 0-4
  Serial.println(brightnessLevel);

  
  if (brightnessLevel == 0) {
    // Turn off LEDs before sleep
    strip.clear();
    strip.show();

    // Configure wake-up from BTN_BRIGHT (GPIO)
//    esp_sleep_enable_ext0_wakeup((gpio_num_t)BTN_BRIGHT, 0); // Wake on LOW
    esp_deep_sleep_enable_gpio_wakeup(1 << BTN_BRIGHT,ESP_GPIO_WAKEUP_GPIO_LOW);

    delay(500); // Prevent immediate wake
    esp_deep_sleep_start();
  } else {
    applySettings();
  }
}

void applySettings() {
  uint8_t brightness = (brightnessLevel * maxBrightness) / 4; // Map 0-4 → 0-255
  strip.setBrightness(brightness);
  for (int i = 0; i < NUM_LEDS; i++) {
    strip.setPixelColor(i, colors[colorIndex]);
  }
  strip.show();
}
