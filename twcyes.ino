#include <SPI.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include <cmath>
using namespace std;

#define WIDTH 128
#define HEIGHT 64
#define SCREEN_ADDR 0x3C
#define RESET_PIN -1

Adafruit_SSD1306 display(WIDTH, HEIGHT, &Wire, RESET_PIN);

#define BUZZER_PIN 18

#define BUZZER_DURATION 100

#define JOY_X_PIN 15
#define JOY_Y_PIN 4
#define JOY_SW_PIN 5

struct Position {
  float x = (WIDTH / 2);
  float y = (HEIGHT / 2);
};

Position dot{};

void setup() {
  Serial.begin(115200);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDR)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;)
      ;  // Don't proceed, loop forever
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);

  Serial.printf("%d", 4095.0f / 2048.0f);
}

void loop() {
  float joyX = (2.0f * (float)analogRead(JOY_X_PIN)) / 4095.0f - 1.0f;
  float joyY = (2.0f * (float)analogRead(JOY_Y_PIN)) / 4095.0f - 1.0f;
  int joySw = !digitalRead(JOY_SW_PIN);

  display.clearDisplay();
  display.setCursor(0, 0);

  display.println(joyX);
  display.println(joyY);
  display.println(joySw);

  display.println(dot.x);
  display.println(dot.y);

  display.fillCircle(dot.x, dot.y, 5, WHITE);

  display.display();

  if (joyX < -0.5f || 0.5f < joyX)
    dot.x += joyX * 2;
  if (joyY < -0.5f || 0.5f < joyY)
    dot.y += joyY * 2;
}