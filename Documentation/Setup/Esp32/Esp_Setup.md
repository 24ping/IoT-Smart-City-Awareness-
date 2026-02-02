# ESP32 Setup Guide
This section explores the required packages and physical conditions to implement this solution. It can be summarized as: 
- [ ] Physical-Hardware Connections
  - Includes the wires, the pins configurations, and the cable type.
- [ ] Software Packages.
  - Includes the IDE packages and the permissions needed.

## Physical Hardware Requirements

### Wiring Steps
After obtaining the male-to-female wires below is the correct pin layout for the `ESP` and the `MIC`.

```
ICS-43434          ESP32 DevKitC 
─────────          ─────────────────
VDD        ───>    3.3V
GND        ───>    GND
SCK (CLK)  ───>    GPIO5  (BCK)
WS         ───>    GPIO19 (WS)
SD         ───>    GPIO18 (DATA_IN)

```
![Esp Wiring to Mic ](/Documentation/Images/Esp_Mic_Wiring.png)

### USB Connection
Connect a micro USB Type-C cable to:
- The ESP32 development board
- Your developer machine

The final product should like [Figure 2: Final Wiring Components](/Documentation/Images/Full_Wiring_Config.png) 

![Figure 2: Final Wiring Components](/Documentation/Images/Full_Wiring_Config.png) 
## Software Setup
This part includes the necessary packages that need to be included with your `IDE` version. 
### Arduino IDE Configuration

1. **Add ESP32 Board Package**
    - Open Arduino IDE settings.
    - `Open File → Preferences`.
    - Add the following URL to Additional Board Manager URLs:
      ```
      https://espressif.github.io/arduino-esp32/package_esp32_index.json
      ```

2. **Install ESP32 Board**
    - Open Board Manager in your IDE.
    - Search for and install "ESP32 Dev Module" by Espressif.
    - `Tools → Board → ESP32 Arduino → ESP32 Dev Module`.

3. **Install the Websocket Library**
   - Open Tools → Manage Libraries.
   - Install `WebSockets` by Markus Sattler.
4. **Grant USB Port Permissions**
    - Run the following command in your terminal for `Linux`:
      ```bash
      sudo usermod -a -G dialout $USER
      ```
    - Restart your machine.

5. **Select USB Port**
    - Once your machine restarts, select the correct COM port in Arduino IDE where the ESP32 is connected.
    - `Tools → Port → Select your ESP32's COM port`.

## Testing
After completing the [Hardware](#physical-hardware-requirements) and the [Software](#software-setup) requirements, run these tests to ensure the wiring and all the setup is correct.

- [ ] Compile the [File 1: Starting the ESP](/Source-Code/Intergration-Tests/Esp-Unit/EspOn.ino).
  -  This file will test if the ESP is connected to your machine and that you can use it.
- [ ] Compile the [File 2: ESP and the Network](/Source-Code/Intergration-Tests/Esp-Unit/WiFi.ino).
  - Tests that the ESP is able to connect to your Local Network.

## Important Notes

- After each code compilation to the ESP32, press the **RESET** button on the board to apply changes.
