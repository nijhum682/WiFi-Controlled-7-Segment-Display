# Wi-Fi Controlled 7-Segment Display

Control a single-digit seven-segment display from a phone or browser. A Blynk dashboard sends a digit to an ESP32 over Wi-Fi, and the ESP32 lights the matching segments. The project includes a Wokwi simulation and uses PlatformIO with the Arduino framework.

## Features

- Displays decimal digits **0–9** on a common-cathode seven-segment display.
- Receives updates from Blynk Cloud through virtual pin **V0**.
- Shows **0** at startup, then updates the display when a new digit arrives.
- Uses a lookup table in the firmware to convert each digit into seven GPIO output values.

The data path is **Blynk dashboard → Blynk Cloud → ESP32 → seven-segment display**.

## Wiring in Wokwi

| Display pin | ESP32 connection |
| --- | --- |
| A | GPIO 23 |
| B | GPIO 22 |
| C | GPIO 21 |
| D | GPIO 19 |
| E | GPIO 18 |
| F | GPIO 4 |
| G | GPIO 5 |
| COM | GND |

The display is common-cathode, so a GPIO output of **HIGH** turns its segment on. The wiring is defined in [diagram.json](diagram.json).

## Set up Blynk

1. In Blynk Console, create an ESP32 template and a device from that template.
2. Add a **Virtual Pin** datastream on **V0**. Set the type to **Integer**, the minimum to **0**, and the maximum to **9**.
3. Attach a slider or numeric input to **V0** on the mobile or web dashboard.
4. In your local copy of [src/main.cpp](src/main.cpp), set `BLYNK_TEMPLATE_ID`, `BLYNK_TEMPLATE_NAME`, and `BLYNK_AUTH_TOKEN` to your device configuration. Keep the auth token private. For Wokwi, use `Wokwi-GUEST` as the Wi-Fi network with an empty password.

Keep values within **0–9**. The firmware uses the received integer directly as an index into its digit table.

## Run the simulation

1. Install the **PlatformIO IDE** and **Wokwi Simulator** extensions in VS Code.
2. Clone the repository and open its root folder in VS Code.

   ```bash
   git clone https://github.com/nijhum682/WiFi-Controlled-7-Segment-Display.git
   cd WiFi-Controlled-7-Segment-Display
   ```

3. After configuring Blynk, use **PlatformIO: Build** or run `pio run` from the PlatformIO terminal.
4. Open the command palette and run **Wokwi: Start Simulator**. The simulator uses the compiled firmware paths in [wokwi.toml](wokwi.toml).
5. When the device is online in Blynk, send a value such as **5** through **V0**. The display should change to **5**.

## Project files

| File | Purpose |
| --- | --- |
| [src/main.cpp](src/main.cpp) | Wi-Fi and Blynk setup, the V0 handler, and GPIO segment control |
| [diagram.json](diagram.json) | ESP32 and seven-segment wiring for Wokwi |
| [platformio.ini](platformio.ini) | ESP32 build target, Arduino framework, and Blynk dependency |
| [wokwi.toml](wokwi.toml) | Firmware and ELF file paths for the simulator |

[Blynk virtual pin guide](https://docs.blynk.io/en/blynk.console/templates/datastreams/virtual-pin) · [Wokwi for VS Code](https://docs.wokwi.com/vscode/getting-started)
