#include <Arduino.h>
#include <Wire.h>  // I2C Library
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <avr/wdt.h>

#define SCREEN_WIDTH 128  // OLED display width, in pixels
#define SCREEN_HEIGHT 64  // OLED display height, in pixels

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
#define OLED_RESET     4  // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define ICON_HEIGHT   16
#define ICON_WIDTH    16

// super cool site for making bitmap stuff https://www.blinknbuild.in/tools/oled-pixel-studio/
// OLED bitmap 16x16
// bitmap[32] was between uint8_t and PROGMEM, not sure why.
static const uint8_t PROGMEM upArrow[] = 
{
  0x01, 0x80,
  0x03, 0xC0,
  0x06, 0x60,
  0x0C, 0x30,
  0x18, 0x18,
  0x30, 0x1C,
  0x60, 0x06,
  0xC0, 0x03,
  0x00, 0x00,
  0x00, 0x00,
  0x00, 0x00,
  0x00, 0x00,
  0x00, 0x00,
  0x00, 0x00,
  0x00, 0x00,
  0x00, 0x00
};

// OLED bitmap 16x16
static const uint8_t PROGMEM downArrow[] = 
{
  0x00, 0x00,
  0x00, 0x00,
  0x00, 0x00,
  0x00, 0x00,
  0x00, 0x00,
  0x00, 0x00,
  0x00, 0x00,
  0x00, 0x00,
  0xC0, 0x03,
  0x60, 0x06,
  0x30, 0x1C,
  0x18, 0x18,
  0x0C, 0x30,
  0x06, 0x60,
  0x03, 0xC0,
  0x01, 0x80
};


void setup() {
  Serial.begin(9600);
  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }

  display.display();
  delay(500);

  display.clearDisplay();
  // display.drawPixel(10, 10, SSD1306_WHITE);
  // display.display();

  // wdt_enable(WDTO_2S); // Reset if not fed within 2 seconds
}

void loop() {
  drawbox(0, 0);
  display.display();
  delay(2000);
  display.drawBitmap(8, 3, upArrow, ICON_HEIGHT, ICON_WIDTH, SSD1306_WHITE);
  display.drawBitmap(8, 13, downArrow, ICON_HEIGHT, ICON_WIDTH, SSD1306_WHITE);
  display.display();
  delay(2000);
  drawtext(10);
  display.display();
  delay(2000);
  testdrawstyles();
  display.display();
  delay(1000);
  // display.display(); // upate the display
  // wdt_reset(); // Tell watchdog the program is still running
}

void drawbox(int x, int y) {  // at some point this code should get refactored in order to acomidate other screen types.
  display.clearDisplay();
  display.drawRect(x, y, 32, 32, SSD1306_WHITE);
}

void testdrawstyles(void) {  // using as an example function for drawing text.
  display.clearDisplay();

  display.setTextSize(1);             // Normal 1:1 pixel scale
  display.setTextColor(SSD1306_WHITE);        // Draw white text
  display.setCursor(0,0);             // Start at top-left corner
  display.println(F("Hello, world!"));

  display.setTextColor(SSD1306_BLACK, SSD1306_WHITE); // Draw 'inverse' text
  display.println(3.141592);

  display.setTextSize(2);             // Draw 2X-scale text
  display.setTextColor(SSD1306_WHITE);
  display.print(F("0x")); display.println(0xDEADBEEF, HEX);

  display.display();
}

void drawtext(int x) {
  display.setTextSize(1);             // Normal 1:1 pixel scale
  display.setTextColor(SSD1306_WHITE);        // Draw white text
  display.setCursor(10, 12);             // Start at top-left corner
  display.println(x);
}


