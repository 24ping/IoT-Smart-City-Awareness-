# SmartCityAwareness

## Outline
1. Introduction
   - Summary on the purpose of the project and what it proposes. 
2. Results
   - Contains the results of the CLAP model.
3. Future Work
   - Enhancement that will push this project further ahead. 
4. File Structure 
   - Describes what each directory holds and its benefit to the project.
5. Setup
   - Contains the Hardware, Software, Packages, and the tests to run and reproduce this project. 
4. TLDR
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

Finally, to be able to determine if the sound is appropriately received and no losses occurred, a physical inspection can be done through the stored audio files located in the server. The [Figure 6: Audio Collected from the ESP32](Documentation/Audio/Unit_Test_Audio/Esp_Audio_Test_collect.wav)

<audio controls>
  <source src="Documentation/Audio/Unit_Test_Audio/Esp_Audio_Test_collect.wav" type="audio/wav">
  Your browser does not support the audio element.
</audio>

3. **Real Time Sound Classification Results**