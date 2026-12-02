
#include <Arduino.h>
#include <Wire.h>  // I2C Library
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Encoder.h>
#include <avr/wdt.h>

#define SCREEN_WIDTH 128  // OLED display width, in pixels
#define SCREEN_HEIGHT 64  // OLED display height, in pixels

// Rotery Encoder Pins
#define ENCODER_USE_INTERRUPTS
Encoder myEnc(2, 3);  // Always double check interupt pins.
// If enecoder becomes problematic it's because the library reverts to polling instead of interupts if the pins don't have the interupt function.
#define clickSelect 4  // Encoder Click 1
#define backSelect 6  // Back button when in menu's

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
#define OLED_RESET     4  // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// note to self, update the splashscreen and make a logo for CompressorOS.
// maybe do somethine inspired by valves logo or the machine from the "don't starve" game.
// ya know, something old timey and jank but fun and "functional".

long oldPos = -999;
int xShift = 0;
int yShift = 0;
long newPos = 1;
int pos = 0;

// Encoder timing
const unsigned long FAST_THRESHOLD = 325; // milliseconds
unsigned long lastEncoderMove = 0;
long oldRawPos = 0;

void setup() {
  Serial.begin(9600);
  pinMode(6, INPUT_PULLUP);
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

  myEnc.write(0);
  oldRawPos = 0;

  drawbox(0, 0);  // why is this here? This might not be needed if by default "case 0:" already set's drawbox on the first position.
  // Note to self if time permits, refactor setup to fix edgecase visual aritfacts from bootup sequence.

  wdt_enable(WDTO_2S); // Reset if not fed within 2 seconds
}

void loop() {
  newPos = myEnc.read();
  if (newPos != oldRawPos) {  // updated based on new position
    long movement = (newPos - oldRawPos) / 4;  // Set's the encoder movment to be single moves instead of 4x moves
    if (movement != 0) {
      unsigned long currentTime = millis();
      bool fastSpin = (currentTime - lastEncoderMove) < FAST_THRESHOLD;  // Determine whether encoder is spinning quickly
      int direction = (movement > 0) ? 1 : -1; // Process each detent
      for (int i = 0; i < abs(movement); i++) {
        if (fastSpin) {  // Fast spin: stop at boundaries
          pos = constrain(pos + direction, 0, 7);
        }
        else {  // Slow spin: wrap around
          pos = (pos + direction + 8) % 8;
        }
      }

      oldRawPos = newPos;
      lastEncoderMove = currentTime;

      // Change in encoder value
      if (pos != oldPos) {
        oldPos = pos;

        Serial.print("new Pos:");
        Serial.println(pos);
        Serial.println();

        switch (pos) {
          case 0:
            drawbox(0, 0);
            break;
          case 1:
            drawbox(32, 0);
            break;
          case 2:
            drawbox(64, 0);
            break;
          case 3:
            drawbox(96, 0);
            break;
          case 4:
            drawbox(0, 32);
            break;
          case 5:
            drawbox(32, 32);
            break;
          case 6:
            drawbox(64, 32);
            break;
          case 7:
            drawbox(96, 32);
            break;
        }
      }
    }
  }


  display.display(); // upate the display
  wdt_reset(); // Tell watchdog the program is still running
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
  delay(2000);
}
