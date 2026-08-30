#include <SPI.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include "Vector.hpp"
#include <vector>
using namespace std;

#define WIDTH 128
#define HEIGHT 64
#define SCREEN_ADDR 0x3C
#define RESET_PIN -1

Adafruit_SSD1306 display(WIDTH, HEIGHT, &Wire, RESET_PIN);

#define BUZZER_PIN 23

#define BUZZER_DURATION 100

#define JOY_X_PIN 15
#define JOY_Y_PIN 4
#define JOY_SW_PIN 16

#define BUTTON_A_PIN 17
#define BUTTON_B_PIN 5
#define BUTTON_START_PIN 18
#define BUTTON_MENU_PIN 19

class Vertex {
public:
  Vector<float, 3> pos;
  Vector<float, 2> uv;
  Vector<float, 3> norm;
};

vector<Vertex> vertices{};

void setup() {
  Serial.begin(115200);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDR)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);  // Don't proceed, loop forever
  }

  int i = 0;
  for (float z = -1.0f; z <= 1.0f; z += 2.0f) {
    for (float y = -1.0f; y <= 1.0f; y += 2.0f) {
      for (float x = -1.0f; x <= 1.0f; x += 2.0f) {
        vertices[i].pos = Vector<float, 3>{ x, y, z };
      }
    }
  }
  display.display();
}

Vector<float, 2> projectPoint(Vector<float, 3> pos) {
  return Vector<float, 2>{ (float)WIDTH / 2 - pos.x / pos.z, (float)HEIGHT / 2 - pos.y / pos.z };
}

void loop() {
  display.clearDisplay();
  display.fillCircle(64, 32, 10, WHITE);
  // for (Vertex vertex : vertices) {
  //   Vector<float, 2> projectedPoint = projectPoint(vertex.pos);
  //   display.drawLine((int16_t)projectedPoint.x, (int16_t)projectedPoint.y, (int16_t)projectedPoint.x, (int16_t)projectedPoint.y, WHITE);
  //   vertex.pos = vertex.pos.rotatedXYZ(Vector<float, 3>{ 0.1f, 0.1f, 0.1f });
  // }
  display.display();
}
