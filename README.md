# SmartCityAwareness

## Outline
1. [Introduction](#introduction)
   - Summary on the purpose of the project and what it proposes. 
2. [Architectures](#architectures)
   - Contains the design decisions for the implementation.
3. [Results](#results)
   - Contains the results of the CLAP model.
4. [Future Work](#future-work)
   - Enhancement that will push this project further ahead. 
5. [Setup](#setup)
   - Contains the Hardware, Software, Packages, and the tests to run and reproduce this project. 
6. [File Structure](#file-structure)
   - Describes what each directory holds and its benefit to the project.
7. [TLDR](#tldr)
   - A shorter summary combining the Introduction, Setup, and the results to quickly run a reproduce the project

# Introduction
The main idea behind this project is to establish an IoT solution that will be able to perform sound awareness of an environment and alert on emergency situations in real time.

The solution starts by collecting the sound through a Microphone `ICS-43434` wired to an ESP32 `ESP32 WROOM / ESP32_DevKitc_v4` that uses **Inter-Integrated Circuit Sound (I²S)** interface to save the audio into a double buffer on the Esp32. Afterwards, it connects to a python server `Websocket`. 

The python server has two main functionalities, sound processing and connection initialization. The server is a web socket that is always alive waiting for a client `(IoT node)` to connect and in the meanwhile is loading a the `CLAP` model. 

The model once loaded performs a **zero shot inference** toward sounds of emergency classes `[Sirens, Screams,Ambient sounds]`and prints out there probability in that environment. Moreover, it also performs captioning describing the event occurring in the environment.

After loading up the model and the python server is up an running, if an IoT node is connected the audio stream processor at the server receives the audio chunks of `3 seconds windows` into a queue that passes them to the model. Once the model processes the sound, it prints out the events occurring in that environment following that period of time, while highlighting the dangerous ones.

The logical and high level architecture of the IoT solution is attached below as [Figure 1: Logical Architecture](Documentation/Images/Logical_Archi.png)

![Figure 1:Logical Architecture](Documentation/Images/Logical_Archi.png)

# Architectures
- The design paradigm for the sound being collected from the Microphone passing through the ESP32 to the far edge server.

![Figure A: Microphone ESP sound processing mechanism](Documentation/Images/MictoESPArchitecturalDesign.png)

- The design paradigm for handling the network connection initialization and transmission from local ESP to an edge server.

![Figure B: IoT Node Connection Management Flow](Documentation/Images/IoTNodeConnectionManagementFlow.png)

- The design paradigm for handling per connection to the far edge server, and model response to the sounds collected.

![Figure C: Far Edge Server Threads](Documentation/Images/Far-EdgeServerNodeThreads.png) 

# Results
1. **ESP32 and Server Configuration**

To quantify the success of the project we need to ensure that first the `ESP32` is configured accordingly and is able to connect to any server. For this project it's a python server deployed on a ubuntu machine, and the [Figure 2: Server First Client Connection](Documentation/Images/Esp_2_Server.png) confirms the established connection from the `ESP32` to the sever. 

![Figure 2](Documentation/Images/Esp_2_Server.png)

While [Figure 3: Esp Connecting to the Server](Documentation/Images/Server_2_Esp.png) confirms the successful `ESP32` configuration being able to connect to the internet as well as pinging the server.

![Figure 3](Documentation/Images/Server_2_Esp.png)

2. **Sound Collection Between IoT Node and the Server**

The second criteria to the success of the project is the ability to maintain an open connection between the IoT node and the server. In this connection, the server should be able to receive and review the audio collected. The [Figure 4: Server CLI and IoT Node Connected](Documentation/Images/Sound_Esp_2_Server.png) displays the result of a successful connection between the the node and the server.

![Figure 4](Documentation/Images/Sound_Esp_2_Server.png)

On the other aspect, the IoT node should be able to stream the audio and keep that connection open. The [Figure 5: ESP32 CLI](Documentation/Images/Sound_Server_from_Esp.png) is a proof that the ESP32 is able to stream the environmental audio to the server. 

![Figure 5](Documentation/Images/Sound_Server_from_Esp.png)

Finally, to be able to determine if the sound is appropriately received and no losses occurred, a physical inspection can be done through the stored audio files located in the server. The [Audio 1: Sound Collected from the ESP32](Documentation/Audio/Unit_Test_Audio/Esp_Audio_Test_collect.wav)

<audio controls>
  <source src="Documentation/Audio/Unit_Test_Audio/Esp_Audio_Test_collect.mp3" type="audio/mpeg">
  <source src="Documentation/Audio/Unit_Test_Audio/Esp_Audio_Test_collect.wav" type="audio/wav">
  <source src="Documentation/Audio/Unit_Test_Audio/Esp_Audio_Test_collect.ogg" type="audio/ogg">
  Your browser does not support the audio element.
</audio>

3. **Real Time Sound Classification Results**

The first step is to ensure that the model `CLAP` can run smoothly in the background of the server, while also being able to classify test sounds. The [Figure 7: Server Loading CLAP](Documentation/Images/Server_Model_Loading.png) demonstrates successfully that the sever can handle the `CLAP` model and it's rendered perfectly.

![Figure 7](Documentation/Images/Server_Model_Loading.png)

The next step is to run the `ESP32` configuration and simultaneously run the server, and see if the server is capable of both accepting the `IoT` node connection and describing the sounds collected.

The [Figure 8: IoT Node Status](Documentation/Images/ESP_2_Server_Clap.png) displays perfectly the node connected to the local network, connected to the serve, and that the sounds are being streamed.

![Figure 8](Documentation/Images/ESP_2_Server_Clap.png)

The final run is to examine the connections to the server and see if the node is connected, the `CLAP` model is initialized, and that the sounds are being transcribed. The [Figure 9: Clap Model and IoT Client Logs at the Server](Documentation/Images/Server_Esp_Clap_Init.png)

![Figure 9](Documentation/Images/Server_Esp_Clap_Init.png)

As for testing the sounds of a certain environment, I used multiple audios in quite room background that contains different emotions to test that the server is capable of tracing them. The sound used for this are police sirens, neutral room environment, and a person screaming for help.

The [Audio 2: Police Sirens](Documentation/Audio/CLAP_ESP_Server_Audio_Collected/stream_20260119_000431.mp3) tested on the server provides these results  [Figure 10: Transcribing The Siren Sounds](Documentation/Images/Police_Sirens_Results.png) that proves that the model is working correctly and able to determine the danger by describing and categorizing the sounds in that environment through `Zero Shot Inference`. 


<audio controls>
  <source src="Documentation/Audio/CLAP_ESP_Server_Audio_Collected/stream_20260119_000431.mp3" type="audio/mpeg">
  <source src="Documentation/Audio/CLAP_ESP_Server_Audio_Collected/stream_20260119_000431.wav" type="audio/wav">
  <source src="Documentation/Audio/CLAP_ESP_Server_Audio_Collected/stream_20260119_000431.ogg" type="audio/ogg">
</audio>

![Figure 10](Documentation/Images/Police_Sirens_Results.png)

The same results can be noted for the [Audio 3: Person Screams](Documentation/Audio/CLAP_ESP_Server_Audio_Collected/stream_20260119_000511.mp3) and [Audio 4: Quiet Room](Documentation/Audio/CLAP_ESP_Server_Audio_Collected/stream_20260119_000451.wav") which their results can be noted in the [Figure 11: Transcribing The Person Screams](Documentation/Images/Screams_Results.png) and [Figure 12: Transcribing the Quiet Room with Background Noise](Documentation/Images/Background_Noise_Results.png). 

<audio controls>
  <source src="Documentation/Audio/CLAP_ESP_Server_Audio_Collected/stream_20260119_000511.mp3" type="audio/mpeg">
  <source src="Documentation/Audio/CLAP_ESP_Server_Audio_Collected/stream_20260119_000511.wav" type="audio/wav">
  <source src="Documentation/Audio/CLAP_ESP_Server_Audio_Collected/stream_20260119_000511.ogg" type="audio/ogg">
  Your browser does not support the audio element.
</audio>

![Figure 11](Documentation/Images/Screams_Results.png)



<audio controls>
  <source src="Documentation/Audio/CLAP_ESP_Server_Audio_Collected/stream_20260119_000451.mp3" type="audio/mpeg">
  <source src="Documentation/Audio/CLAP_ESP_Server_Audio_Collected/stream_20260119_000451.wav" type="audio/wav">
  <source src="Documentation/Audio/CLAP_ESP_Server_Audio_Collected/stream_20260119_000451.ogg" type="audio/ogg">
  Your browser does not support the audio element.
</audio>

![Figure 12](Documentation/Images/Background_Noise_Results.png)




# Future Work
- **Software**

To further enhance the project compatibility with different development environment there will be a need of a `DevOps Pipeline` that will automatically setup the environment for future developers.

The other aspect is for enhancing multi node connection which will need a kind of `ID` for each client to identify sessions. Moreover, by adding an `ID` and a `DevOps Pipeline` through tools such `Ansible` we can push periodic updates and deactivate nodes in case of malfunctioning.

The final upgrade will be to add a `single pane of glass` that will serve as God dashboard for the tracing of all the nodes and the servers deployed as well as the resources consumed. 

- **Hardware**

At the `ESP32` and `MIC` level the upgrade will be to stabilize them and include filters to remove the static noise of the signals.

As for the `Server` implementation it can go as far as being deployed in a `Public Cloud Provider` which will help with the `CRNN` model `CLAP` in terms of efficiency and resources consumed. Or increasing the available resources on the physical `Raspberry Pi`


- **Model**

The `CLAP` can be further enhanced and tunned to specific case scenarios specially for the `Zero shot Inference` by providing detailed classes of the targeted sounds and emotions to be retrieved.

- **Security Consideration**

The first part that can be enhanced in terms of security is the data at rest. Since we are dealing with `IoT` devices and to reduce the overhead, the collected sounds are not encrypted at the level of the devices but later on when sent to the server. To improve, the best approach would be to implement a mechanism that would erase the data once compromised, or install a `TPM` that would encrypt the data and not increase the overhead processing.


- **Next Steps**

What would rend this project innovative are two implementations: `Sound Localization` and `Camera Redirection`.

By sound localization you would be able to trace accurately the direction of the incoming noise specially in the case of an emergency. Moreover, By having the exacts coordinate of the sound you would be able to redirect the camera to direction of the sound.

This innovative approach would allow you to override the weaknesses of audio and visual detection, by having an implementation that validates both the sounds in the environment and the actions occurring `Cross Validation and Referral System`.


# Setup
This step includes the instructions to replicate this project, which are:
- [ ] Hardware Requirement.
- [ ] Software Requirement.
- [ ] Unit - Tests.
- [ ] Project Clowned.
- [ ] Development Environment.
- [ ] Default Global Variables.
- [ ] Run the Commands.

- **Hardware Requirement + Software Requirement + Unit - Tests**
  
The first three steps can be found at [File 1: Hardware & Software & Unit-Test Requirement](/Documentation/Setup/Setup.md) for full detailed step by step instruction to replicate the project Hardware, software, as well as validating the implementation through unit tests.

- **Project Clowned +  Development Environment + Default Global Variables**

Once the project is clowned, and your preferred `IDE` is chosen for compiling the `ESP32` code change the current default global variable for the `ESP32`  configuration files.

In the [File 2: ESP Main Configuration File](Source-Code/Sound-Classification/Esp32/Mic_esp_config.ino) change the `WIFI_SSID` and `WIFI_PASSWORD` to your current network configuration details. Then change the `WS_SERVER_HOST` and `WS_SERVER_PORT` to your current sever coordinates.

**`Notice!:`** this configuration is only used in a development phase and should be never used in production or pre-production phase.
``` c++
// ================= NETWORK CONFIGURATION =================
const char* WIFI_SSID = "XXXXXX";           // Your WiFi SSID
const char* WIFI_PASSWORD = "XXXXXX";       // Your WiFi Password

// Server Address (Raspberry Pi/Ubuntu Machine)
const char* WS_SERVER_HOST = "X.X.X.X"; 
const uint16_t WS_SERVER_PORT = XXXX;
```

- **Run the Commands**

Now using your terminal access the directory where the `Python Server` file configuration is located in your machine:[File 3: Python Server Main Configuration File](Source-Code/Sound-Classification/Server/ClapServer.py), and run the command bellow to host your server in your current machine.

```bash
python ClapServer.py
```

Next access your IDE, and create a new project that has the files in this folder; [Folder 1: All the ESP32 Configuration Files](Source-Code/Sound-Classification/Esp32), and then compile this file; [File 4: The Main ESP32 Configuration File ](Source-Code/Sound-Classification/Esp32/Mic_esp_config.ino) so that it will be uploaded to your `ESP32` hardware. The [Figure 13: ESP32 IDE Project]() displays how your IDE should look like after creating the new project folder with all the required configuration files and highlights the `upload` button to compile and upload it to the `ESP32` . 

![Figure 13: ESP32 IDE Project](Documentation/Images/Arduino_IDE.png)

Now you should be able to see your `Server` hosted and the `Iot` client connected. 

![Figure 8](Documentation/Images/ESP_2_Server_Clap.png)
![Figure 9](Documentation/Images/Server_Esp_Clap_Init.png)



# File Structure

```
📦SmartCityAwareness                     // The Main directory.
 ┣ 📂Documentation   
 ┃ ┣ 📂Audio                  
 ┃ ┃ ┣ 📂CLAP_ESP_Server_Audio_Collected // Audio collected by the ESP32 and the MIC. 
 ┃ ┃ ┃ ┣ 📜stream_20260118_234518.wav
 ┃ ┃ ┃ ┣ 📜stream_20260119_000410.wav
 ┃ ┃ ┃ ┣ 📜stream_20260119_000431.wav
 ┃ ┃ ┃ ┣ 📜stream_20260119_000451.wav
 ┃ ┃ ┃ ┣ 📜stream_20260119_000511.wav
 ┃ ┃ ┃ ┗ 📜stream_20260119_000532.wav
 ┃ ┃ ┗ 📂Unit_Test_Audio                // Audio used to Test the Model.
 ┃ ┃ ┃ ┗ 📜Esp_Audio_Test_collect.wav
 ┃ ┣ 📂Images                           // Images that are part of the `md` Files.
 ┃ ┃ ┣ 📜Arduino_IDE.png
 ┃ ┃ ┣ 📜Background_Noise_Results.png
 ┃ ┃ ┣ 📜ESP_2_Server_Clap.png
 ┃ ┃ ┣ 📜Esp_2_Server.png
 ┃ ┃ ┣ 📜Esp_Mic_Wiring.png
 ┃ ┃ ┣ 📜Full_Wiring_Config.png
 ┃ ┃ ┣ 📜Logical_Archi.png
 ┃ ┃ ┣ 📜Police_Sirens_Results.png
 ┃ ┃ ┣ 📜Screams_Results.png
 ┃ ┃ ┣ 📜Server_2_Esp.png
 ┃ ┃ ┣ 📜Server_Esp_Clap_Init.png
 ┃ ┃ ┣ 📜Server_Model_Loading.png
 ┃ ┃ ┣ 📜Sound_Esp_2_Server.png
 ┃ ┃ ┗ 📜Sound_Server_from_Esp.png
 ┃ ┣ 📂Setup
 ┃ ┃ ┣ 📂Esp32                         // Pre configuration of the ESP.
 ┃ ┃ ┃ ┗ 📜Esp_Setup.md
 ┃ ┃ ┣ 📂Server                        // Pre configuration of the Server.
 ┃ ┃ ┃ ┣ 📜Requirement.txt
 ┃ ┃ ┃ ┗ 📜Server_Setup.md
 ┃ ┃ ┗ 📜Setup.md                      // Main configuration for both ESP and the Server.
 ┣ 📂Source-Code
 ┃ ┣ 📂Integration-Tests               // Folder of all the test for the Server and ESP.
 ┃ ┃ ┣ 📂Esp-Unit
 ┃ ┃ ┃ ┣ 📜EspOn.ino
 ┃ ┃ ┃ ┗ 📜WiFi.ino
 ┃ ┃ ┣ 📂Server-Unit
 ┃ ┃ ┃ ┣ 📜ClapModel.py
 ┃ ┃ ┃ ┗ 📜TestServer.py
 ┃ ┃ ┗ 📜Esp2Server.ino             // Integration test for both ESP and Sever at one time.
 ┃ ┣ 📂Sound-Classification         // Code to collect sound and classify it.
 ┃ ┃ ┣ 📂Esp32                      // ESP code Configuration to be compiled.
 ┃ ┃ ┃ ┣ 📜I2SSampler.cpp
 ┃ ┃ ┃ ┣ 📜I2SSampler.h
 ┃ ┃ ┃ ┗ 📜Mic_esp_config.ino
 ┃ ┃ ┗ 📂Server                     // Server main code.
 ┃ ┃ ┃ ┗ 📜ClapServer.py
 ┃ ┗ 📂Sound-Collection             // Code to collect sound from ESP to the Server.
 ┃ ┃ ┣ 📂Esp32
 ┃ ┃ ┃ ┣ 📜I2SSampler.cpp
 ┃ ┃ ┃ ┣ 📜I2SSampler.h
 ┃ ┃ ┃ ┗ 📜Mic_esp_config.ino
 ┃ ┃ ┗ 📂Server
 ┃ ┃ ┃ ┗ 📜SoundServer.py
 ┗ 📜README.md                      // You are here.
```


# Tl;DR
- **Main Idea**

This is an `IoT` solution that collects the sounds of an environment and tries to identify the type of events occurring in that environment, mainly dangerous events to achieve environment awareness. 

To implement this project the main hardware utilized are `ICS-43434` Mic wired to an ESP32 `ESP32 WROOM / ESP32_DevKitc_v4` connecting to a `websocket server` running `CLAP` a `CRNN` model.

- **SetUp**

To replicate this project follow these steps :
- [ ] Apply the [File 5: Hardware & Software & Unit-Test Requirement]().
  - Installs the required software, hardware, and creates the development environment.  
- [ ] Run the Python server at the [File 6: Python Server Main Configuration File](Source-Code/Sound-Classification/Server/ClapServer.py).

    ``` Bash
    python ClapServer.py
    ```
- [ ] Modify the `global network variables` at [File 7: ESP Main Configuration File](Source-Code/Sound-Classification/Esp32/Mic_esp_config.ino).

    ``` c++
    // ================= NETWORK CONFIGURATION =================
    const char* WIFI_SSID = "XXXXXX";           // Your WiFi SSID
    const char* WIFI_PASSWORD = "XXXXXX";       // Your WiFi Password

    // Server Address (Raspberry Pi/Ubuntu Machine)
    const char* WS_SERVER_HOST = "X.X.X.X"; 
    const uint16_t WS_SERVER_PORT = XXXX;
    ```

- [ ] Compile the code of [Folder 2: All the ESP32 Configuration Files](Source-Code/Sound-Classification/Esp32) in your IDE.