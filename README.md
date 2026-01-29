# SmartCityAwareness

## Outline
1. Introduction
   - Summary on the purpose of the project and what it proposes. 
2. Results
   - Contains the results of the CLAP model.
3. Future Work
   - Enhancement that will push this project further ahead. 
4. Setup
   - Contains the Hardware, Software, Packages, and the tests to run and reproduce this project. 
5. File Structure 
   - Describes what each directory holds and its benefit to the project.
6. TLDR
   - A shorter summary combining the Introduction, Setup, and the results to quickly run a reproduce the project

# Introduction
The main idea behind this project is to establish an IoT solution that will be able to perform sound awareness of an environment and alert on emergency situations in real time.

The solution starts by collecting the sound through a Microphone `ICS-43434` wired to an ESP32 `ESP32 WROOM / ESP32_DevKitc_v4` that uses **Inter-Integrated Circuit Sound (I²S)** interface to save the audio into a double buffer on the Esp32. Afterwards, it connects to a python server `Websocket`. 

The python server has two main functionalities, sound processing and connection initialization. The server is a web socket that is always alive waiting for a client `(IoT node)` to connect and in the meanwhile is loading a the `CLAP` model. 

The model once loaded performs a **zero shot inference** toward sounds of emergency classes `[Sirens, Screams,Ambient sounds]`and prints out there probability in that environment. Moreover, it also performs captioning describing the event occurring in the environment.

After loading up the model and the python server is up an running, if an IoT node is connected the audio stream processor at the server receives the audio chunks of `3 seconds windows` into a queue that passes them to the model. Once the model processes the sound, it prints out the events occurring in that environment following that period of time, while highlighting the dangerous ones.

The logical and high level architecture of the IoT solution is attached below as [Figure 1: Logical Architecture](Documentation/Images/Logical_Archi.png)

![Figure 1:Logical Architecture](Documentation/Images/Logical_Archi.png)

# Results
1. **ESP32 and Server Configuration**

To quantify the success of the project we need to ensure that first the `ESP32` is configured accordingly and is able to connect to any server. For this project it's a python server deployed on a ubuntu machine, and the [Figure 2](Documentation/Images/Esp_2_Server.png) confirms the established connection from the `ESP32` to the sever. 

![Figure 2](Documentation/Images/Esp_2_Server.png)

While [Figure 3](Documentation/Images/Server_2_Esp.png) confirms the successful `ESP32` configuration being able to connect to the internet as well as pinging the server.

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

The final run is to examine the connections to the server and see if the node is connected, the `CLAP` model is initialized, and that the sounds are being transcribed. The [Figure 9: (Clap Model and IoT Client Logs at the Server]()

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
  <source src="Documentation/Audio/CLAP_ESP_Server_Audio_Collected/stream_20260119_000511.mp3" type="audio/wav">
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
- software

DevOps for creating the envireemnt 

- Hardware

stable mic to esp connection to remove static noise
add filter for static noises

- Model

tunned to emergency specific sound, create negligible sound classes

- next steps

include sound  localization and camera direction 

# Setup

# File Structure

# Tl;DR
- **Main Idea**
- **SetUp**

