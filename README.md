# ESP32-2432S028R CYD Display Demo

A PlatformIO project demonstrating display functionality on the ESP32-2432S028R (CYD - Cheap Yellow Display) board with ST7789 driver.

## Hardware Requirements

- ESP32-2432S028R (CYD - Cheap Yellow Display) board
- 2.8" ST7789 TFT display (240x320)
- Built-in backlight control (pin 21)

## Features

- Full screen usage in portrait mode (240x320)
- Support for landscape mode via rotation settings
- Colorful animation demo
- Display orientation test pattern
- Automatic dimension adjustment based on orientation

## Display Configuration

This project is configured for the ST7789 display driver found on many ESP32-2432S028R boards. Key configuration:

- Resolution: 240x320 pixels
- Driver: ST7789
- Current orientation: Portrait (Rotation 2)
- SPI Pins:
  - MISO: 12
  - MOSI: 13
  - SCLK: 14
  - CS: 15
  - DC: 2
  - RST: Not used (-1)
  - Backlight: 21

## Changing Orientation

To change display orientation, modify the `tft.setRotation()` value in the setup() function:

- 0: Portrait (240x320), USB port at top
- 1: Landscape (320x240), USB port at left
- 2: Portrait flipped (240x320), USB port at bottom (current setting)
- 3: Landscape flipped (320x240), USB port at right

## Dependencies

- TFT_eSPI 2.5.43+ (automatically managed by PlatformIO)

## Building and Uploading

```bash
# Build the project
pio run

# Upload to the ESP32
pio run --target upload

# Monitor serial output
pio device monitor
```

## Display Output

The example displays:

- Board identification text
- Current display dimensions
- Current rotation and orientation mode
- Color rectangles animation
- Orientation test pattern with corner markers
