/*
This code is a simple test to check if the ESP32 is connected properly to the machine.
It will print a message on the Serial Monitor and wait for user input.
If the user presses 'Y' or 'y', the ESP32 will continue running.
If the user presses 'N' or 'n', the ESP32 will enter deep sleep mode.
*/

void setup() {
  Serial.begin(115200);  // Start Serial communication
  Serial.println("You are connected to the ESP32");


}

void loop() {
  Serial.println("ESP32 is running...");
  Serial.println("Press 'Y' to continue or 'N' to stop (Deep Sleep).");
  while (!Serial.available()) {
    // Wait for user input
  }

  char userInput = Serial.read(); // Read user input

  if (userInput == 'N' || userInput == 'n') {
    Serial.println("ESP32 is going to sleep... Bye!");
    Serial.println("Please click the Reset button to start again!");
    delay(1000);  // Small delay to print message
    esp_deep_sleep_start();  // Enter deep sleep (stops execution)
  } else {
    Serial.println("ESP32 will continue running...");
  }
  delay(2000);  // Print every 2 seconds
}