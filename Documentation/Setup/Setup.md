
# Setup Guide
This file serves as the main prerequisites that need to be full filled before trying to run or replicate this project successfully.

The main Pillars:
- [ ] [Hardware-Physical Requirement](#hardware-physical-requirements).
- [ ] [Software Requirement](#software-requirement).


## Hardware-Physical Requirements

### ESP32 Microcontroller
- **Version**: `ESP32-wroom-32` || `ESP32_DevKitc_v4`
- **Official Documentation**: [ESP32 Documentation](https://documentation.espressif.com/esp32-wroom-32_datasheet_en.pdf)

### Microphone: MEMS Sensor
- **Version**: ` ICS-43434`
- **Official Documentation**: https://invensense.tdk.com/products/ics-43434/

### Wires Components
- **Breadboard**: 
  - `Any Type`
- **Jumper Wires**: 
  - 5 x `male-to-female` 
- **USB Cable**: 
  - `Micro-USB `


## Software Requirement
You are free to use any `IDE`, however if you are not fully familiar with embedded systems I would go with the below description [Arduino IDE](#arduino-ide-setup). 

For the `Python environment setup`, if your machine paths are correctly loaded with Python packages and there is no version confusion, you don't need to go through the [Server Setup](#python-server-setup). If not, follow the below description, as it does adds up you machine permanently. 

### Arduino IDE Setup
These steps were done in a `Linux` environment, so adapt these steps following your environment.  

1. Download from [Arduino Official Site](https://www.arduino.cc/en/software)
2. Install on your system (Windows/Mac/Linux)
3. install the `Libfuse` library:
    ``` shell 
    sudo apt-get install libfuse
    ```
4. Make the IDE executable:
    ``` shell
    chmod +x IDE-DOWNLOADED-FILE-NAME.AppImage 
    ```
5. Open the IDE:
   1. If it doesnt want to open , run this command
      ``` shell
      ./IDE-DOWNLOADED-FILE-NAME.AppImage --no-sandbox
      ```

### Python Environment Setup
After cloning the project change the directory to the [Server Config Directory](/Source-Code/Sound-Classification/Server).

1. Navigate to the server directory:
    ```bash
    cd Source-Code/Sound-Classification/Server
    ```

2. Create a virtual environment:
    ```bash
    python3 -m venv venv
    ```

3. Activate the virtual environment:
    - **Linux/Mac**: `source venv/bin/activate`
    - **Windows**: `venv\Scripts\activate`


## Next Steps

Once prerequisites are complete, proceed to:
- **[ESP Setup](/Documentation/Setup/Esp32/Esp_Setup.md)** - ESP32-specific setup and configuration.
- **[Server Setup](/Documentation/Setup/Server/Server_Setup.md)** - Server-specific requirements.
- **[Integration Test](/Source-Code/Intergration-Tests/Esp2Server.ino)** - Final check that both `Server` and `ESP` are well connected. 

### Integration-Test
This is a test that ensures that both the `ESP` and the `Server` can communicate.

1. Compile the [ESP Test Code](/Source-Code/Intergration-Tests/Esp2Server.ino).
2. Launch the [Server Code](/Source-Code/Intergration-Tests/Server-Unit/TestServer.py) 
3. Check the CLI for an active connection to the `IoT` Node.
