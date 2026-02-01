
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

1. Download from [Arduino Official Site](https://www.arduino.cc/en/software)
2. Install on your system (Windows/Mac/Linux)
3. Add ESP32 board support via Board Manager
4. Grant necessary permissions for USB port access on your OS

### Python Server Setup

1. Navigate to the server directory:
    ```bash
    cd Server
    ```

2. Create a virtual environment:
    ```bash
    python3 -m venv venv
    ```

3. Activate the virtual environment:
    - **Linux/Mac**: `source venv/bin/activate`
    - **Windows**: `venv\Scripts\activate`

4. Install dependencies:
    ```bash
    pip install -r requirements.txt
    ```

## Next Steps

Once prerequisites are complete, proceed to:
- **[ESP Folder](../ESP/)** - ESP32-specific setup and configuration
- **[Server Folder](../Server/)** - Server-specific requirements
