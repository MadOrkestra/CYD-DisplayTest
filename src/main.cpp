#include <TFT_eSPI.h>

// Create TFT display object
TFT_eSPI tft = TFT_eSPI();

// Backlight pin for ESP32-2432S028R
#define TFT_BL 21

/*
 * DISPLAY ORIENTATION SETTINGS
 * 
 * Current setting: Portrait mode (240x320)
 * 
 * To change to landscape mode:
 * 1. Change tft.setRotation() in setup() from 2 to 1 (landscape) or 3 (landscape flipped)
 * 2. Rotation values:
 *    - 0: Portrait (240x320), USB port at top
 *    - 1: Landscape (320x240), USB port at left
 *    - 2: Portrait flipped (240x320), USB port at bottom (current setting)
 *    - 3: Landscape flipped (320x240), USB port at right
 */

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  Serial.println("ESP32-2432S028R Display Test");

  // Initialize backlight pin
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH); // Turn on backlight

  // Initialize display
  tft.init();
  
  // Set to rotation 2 for portrait mode (USB port at bottom)
  // Change to 1 for landscape or 3 for landscape flipped
  tft.setRotation(2);
  
  // Print display dimensions
  Serial.print("Display dimensions: ");
  Serial.print(tft.width());
  Serial.print("x");
  Serial.println(tft.height());
  
  // Clear display
  tft.fillScreen(TFT_BLACK);
  
  // Show startup message
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(1);
  tft.setCursor(20, 30);
  tft.println("ESP32-2432S028R (CYD)");
  tft.setCursor(20, 60);
  tft.println("Display Test");
  tft.setTextSize(1);
  tft.setCursor(20, 100);
  tft.println("Resolution: 240x320");
  tft.setCursor(20, 120);
  tft.println("Driver: ST7789");
  
  delay(5000);
}

void loop() {
  // Get current display dimensions - will automatically adjust based on rotation
  int w = tft.width();
  int h = tft.height();
  
  // Simple animation demo
  // Show nested rectangles in different colors
  tft.fillScreen(TFT_BLACK);
  int colors[] = {TFT_RED, TFT_GREEN, TFT_BLUE, TFT_YELLOW, TFT_CYAN, TFT_MAGENTA};
  int numColors = sizeof(colors) / sizeof(colors[0]);
  
  for(int i = 0; i < w/2; i += 20) {
    int colorIndex = (i / 20) % numColors;
    tft.fillRect(i, i, w-(i*2), h-(i*2), colors[colorIndex]);
    delay(200);
  }
  delay(1000);
  
  // Display information screen
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(2);
  tft.setCursor(10, 30);
  tft.println("Display Working!");
  
  // Show current orientation information
  int rotation = tft.getRotation();
  tft.setCursor(10, 60);
  tft.print("Rotation: ");
  tft.println(rotation);
  
  String orientationText;
  switch(rotation) {
    case 0: orientationText = "Portrait"; break;
    case 1: orientationText = "Landscape"; break;
    case 2: orientationText = "Portrait Flip"; break;
    case 3: orientationText = "Landscape Flip"; break;
    default: orientationText = "Unknown"; break;
  }
  
  // Center the orientation text
  int textWidth = orientationText.length() * 12; // Approximate width for size 2 font
  tft.setCursor(10, 90);
  tft.println(orientationText);
  
  // Show display info
  tft.setTextSize(1);
  tft.setCursor(10, 130);
  tft.printf("Width: %d", w);
  tft.setCursor(10, 150);
  tft.printf("Height: %d", h);
  tft.setCursor(10, 170);
  tft.println("Driver: ST7789");
  
  delay(3000);
  
  // Draw orientation test pattern
  tft.fillScreen(TFT_NAVY);
  
  // Draw corner indicators
  tft.fillRect(0, 0, 40, 40, TFT_GREEN);        // Top-left
  tft.fillRect(w-40, 0, 40, 40, TFT_RED);       // Top-right  
  tft.fillRect(0, h-40, 40, 40, TFT_YELLOW);    // Bottom-left
  tft.fillRect(w-40, h-40, 40, 40, TFT_CYAN);   // Bottom-right
  
  // Draw center cross
  tft.fillRect(w/2-5, 0, 10, h, TFT_WHITE);
  tft.fillRect(0, h/2-5, w, 10, TFT_WHITE);
  
  // Add text labels to corners
  tft.setTextColor(TFT_BLACK);
  tft.setTextSize(1);
  tft.setCursor(5, 15);
  tft.print("TL");
  tft.setCursor(w-25, 15);
  tft.print("TR");
  tft.setCursor(5, h-25);
  tft.print("BL");
  tft.setCursor(w-25, h-25);
  tft.print("BR");
  
  // Add center label with current orientation
  tft.setTextColor(TFT_BLACK, TFT_WHITE);
  tft.setTextSize(2);
  // Center the text based on its length
  textWidth = orientationText.length() * 12; // Reuse the textWidth variable from earlier
  tft.setCursor((w - textWidth) / 2, h/2-20);
  tft.println(orientationText);
  tft.setCursor(w/2-30, h/2+5);
  tft.print("MODE");
  
  delay(3000);
}
