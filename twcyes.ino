#include <SPI.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <Adafruit_GFX.h>
#include <cstdlib>

#define WIDTH 128
#define HEIGHT 64
#define SCREEN_ADDR 0x3C
#define RESET_PIN -1

Adafruit_SSD1306 display(WIDTH, HEIGHT, &Wire, RESET_PIN);

#define BUZZER_PIN 18

#define BUZZER_DURATION 100

void setup() {
  Serial.begin(115200);

  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDR)) { 
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.setCursor(0,0);
}

void loop() {
  // put your main code here, to run repeatedly:
  unsigned int randomVal = random() % 256;

  display.clearDisplay();
  display.setCursor(0,0);
  display.printf("%dHz", randomVal);
  display.display();

  tone(BUZZER_PIN, randomVal, BUZZER_DURATION);
  delay(BUZZER_DURATION);
  noTone(BUZZER_DURATION);
}