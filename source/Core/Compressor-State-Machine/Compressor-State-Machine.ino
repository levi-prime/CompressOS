#include <Arduino.h>
#include <Wire.h> // I2C Library
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Encoder.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

// Rotery Encoder Pins
#define ENCODER_USE_INTERRUPTS
Encoder myEnc(2, 3); // Always double check interupt pins.
// If enecoder becomes problematic it's because the library reverts to polling instead of interupts if the pins don't have the interupt function.
// #define click 4 // Click, need to implement

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
#define OLED_RESET     4 // Reset pin # (or -1 if sharing Arduino reset pin)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

long oldPos  = -999;
int xShift = 0;
int yShift = 0;
long newPos = 1;
int pos = 0;

void setup() {
  Serial.begin(9600);
  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Address 0x3C for 128x32
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }

  // Show initial display buffer contents on the screen --
  // the library initializes this with an Adafruit splash screen.
  display.display();
  delay(500); // Pause for 2 seconds

  // Clear the buffer
  display.clearDisplay();

  // Draw a single pixel in white
  display.drawPixel(10, 10, SSD1306_WHITE);

  // Show the display buffer on the screen. You MUST call display() after
  // drawing commands to make them visible on screen!
  display.display();
  //myEnc.write(0);
  // testanimate(logo_bmp, LOGO_WIDTH, LOGO_HEIGHT); // Animate bitmaps
}

void loop() {
  newPos = (myEnc.read() / 4); // devide by 4 to fix 4x input jump

  //Change in encoder value
  if (newPos != oldPos) {
    oldPos = newPos;
    Serial.print("Pos:");
    Serial.println(pos);
    Serial.print("new Pos:");
    Serial.println(newPos);
    Serial.println();
  }

  //Boundary Checking
  if (pos < 0) {
    myEnc.write(0);
    pos = 1;
    oldPos = newPos = 0;
    // oldPos = 1;
  } else if (pos > 9) {
    myEnc.write(0);
    pos = 8;
    oldPos = newPos = 7;
    
    // oldPos = 8;
  }


  pos = newPos + 1;
  
  switch (newPos) {
    /*case 0:
      pos = 8;
      newPos = 7; 
      myEnc.write(0);
      break;*/
    case 1:
      drawbox(0, 0);
      break;
    case 2:
      drawbox(32, 0);
      break;
    case 3:
      drawbox(64, 0);
      break;
    case 4:
      drawbox(96, 0);
      break;
    case 5:
      drawbox(0, 32);
      break;
    case 6:
      drawbox(32, 32);
      break;
    case 7:
      drawbox(64, 32);
      break;
    case 8:
      drawbox(96, 32);
      break;
    case 9:
      pos = 1;
      newPos = 0;
      // oldPos = 1;
      myEnc.write(0);
      break;
  }
}

void testdrawrect(void) {
  display.clearDisplay();

  for(int16_t i=0; i<display.height()/2; i+=2) {
    display.drawRect(i, i, display.width()-2*i, display.height()-2*i, SSD1306_WHITE);
    display.display(); // Update screen with each newly-drawn rectangle
    delay(1);
  }

  delay(100);
}

void drawbox(int x, int y) {
  display.clearDisplay();
  display.drawRect(x, y, 32, 32, SSD1306_WHITE);
  display.display();
}