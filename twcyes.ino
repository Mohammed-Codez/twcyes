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

#define BUZZER_PIN 23

#define BUZZER_DURATION 100

#define JOY_X_PIN 15
#define JOY_Y_PIN 4
#define JOY_SW_PIN 16

#define BUTTON_A_PIN 17
#define BUTTON_B_PIN 5
#define BUTTON_START_PIN 18
#define BUTTON_MENU_PIN 19

struct Position {
  float x = (WIDTH / 2);
  float y = (HEIGHT / 2);
};

Position dot{};

void setup() {
  Serial.begin(115200);
  pinMode(JOY_SW_PIN, INPUT_PULLUP);
  pinMode(BUTTON_A_PIN, INPUT_PULLUP);
  pinMode(BUTTON_START_PIN, INPUT_PULLUP);
  pinMode(BUTTON_MENU_PIN, INPUT_PULLUP);

  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDR)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;)
      ;  // Don't proceed, loop forever
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
}

void loop() {
  float joyX = (2.0f * (float)analogRead(JOY_X_PIN)) / 4095.0f - 1.0f;
  float joyY = (2.0f * (float)analogRead(JOY_Y_PIN)) / 4095.0f - 1.0f;
  int joySw = !digitalRead(JOY_SW_PIN);

  int buttonA = !digitalRead(BUTTON_A_PIN);
  int buttonB = !digitalRead(BUTTON_B_PIN);
  int buttonStart = !digitalRead(BUTTON_START_PIN);
  int buttonMenu = !digitalRead(BUTTON_MENU_PIN);

  display.clearDisplay();
  display.setCursor(0, 0);

  display.println(joyX);
  display.println(joyY);
  display.println(joySw);

  display.println(dot.x);
  display.println(dot.y);

  display.setCursor(64, 0);
  display.println(buttonA);
  display.setCursor(64, 8);
  display.println(buttonB);
  display.setCursor(64, 16);
  display.println(buttonStart);
  display.setCursor(64, 24);
  display.println(buttonMenu);

  display.fillCircle(dot.x, dot.y, 5, WHITE);

  display.display();

  if ((float)hypot(joyX, joyY) > 0.5) {
    dot.x += joyX * 2;
    dot.y += joyY * 2;
  }
}