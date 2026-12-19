#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include "Vector.hpp"
#include <numbers>

#define WIDTH 128
#define HEIGHT 64
#define SCREEN_ADDR 0x3C
#define RESET_PIN -1

Adafruit_SSD1306 display(WIDTH, HEIGHT, &Wire, -1);

#define BUZZER_PIN 23

#define BUZZER_DURATION 100

#define JOY_X_PIN 15
#define JOY_Y_PIN 4
#define JOY_SW_PIN 16

#define BUTTON_A_PIN 17
#define BUTTON_B_PIN 5
#define BUTTON_START_PIN 18
#define BUTTON_MENU_PIN 19

Vector<float, 3> points[8];

Vector<float, 2> projectPoint(Vector<float, 3> point) {
  return Vector<float, 2>{
    ((float)WIDTH / 2.0f) + (10.0f * point.x / point.z), ((float)HEIGHT / 2.0f) - (10.0f * point.y / point.z)
  };
}

std::vector<Vector<float, 3>> vertices{};

void setup() {
  Serial.begin(115200);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {  // Address 0x3D for 128x64
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }

  display.display();
  display.clearDisplay();

  for (float z = -1.0f; z <= 1.0f; z += 2.0f) {
    for (float y = -1.0f; y <= 1.0f; y += 2.0f) {
      for (float x = -1.0f; x <= 1.0f; x += 2.0f) {
        vertices.emplace_back(Vector<float, 3>{ x, y, z + 2.0f });
      }
    }
  }
}



void loop() {
  display.clearDisplay();
  for (auto vertex : vertices) {
    Vector<float, 2> projectedPoint{ projectPoint(vertex) };
    display.drawCircle((int16_t)(projectedPoint.x), (int16_t)(projectedPoint.y), 1, WHITE);
    Serial.println((vertex - Vector<float, 3>{ 0.0f, 0.0f, -1.0f }).z);
    // Serial.println(vertex.z);
  }
  display.display();
  // tone(BUZZER_PIN, 10, 1000);
}
