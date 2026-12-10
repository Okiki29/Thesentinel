// This code is derived from the HelloServer Example 
// in the (ESP32) WebServer library .
//
// It hosts a webpage which has one temperature reading to display.
// The webpage is always the same apart from the reading which would change.
// The getTemp() function simulates getting a temperature reading.
// homePage.h contains 2 constant string literals which is the two parts of the
// webpage that never change.
// handleRoot() builds up the webpage by adding as a C++ String:
// homePagePart1 + getTemp() +homePagePart2 
// It then serves the webpage with the command:  
// server.send(200, "text/html", message);
// Note the text is served as html.
//
// Replace the code in the homepage.h file with your own website HTML code.
// 
// This example requires only an ESP32 and download cable. No other hardware is reuired.
// A wifi SSID and password is required.
// Written by: Natasha Rohan  12/3/23
//
#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include "Projectpage.h"
#include <DFRobot_DHT11.h>
DFRobot_DHT11 DHT;
#define DHT11_PIN 26

const char* ssid = "Okikioluwa";
const char* password = "bibleverse29";

WebServer server(80);

//pins
const int PIR = 27;
const int DOOR = 33;
const int VIBRATION = 34;
const int BUZZER = 25;
const int LED = 26;

// System variables
bool armed = false;
bool alarmActive = false;



void setup(void) {

  Serial.begin(115200);

  pinMode(PIR, INPUT);
  pinMode(DOOR, INPUT_PULLUP);
  pinMode(VIBRATION, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);

  digitalWrite(BUZZER, LOW);
  digitalWrite(LED, LOW);


  WiFi.mode(WIFI_STA);
   WiFi.begin(ssid, password);

  Serial.print("Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
}

 Serial.println();
  Serial.println(WiFi.localIP());

  // Main webpage
  server.on("/", []() {
    server.send(200, "text/html", homePagePart1);
  });

  // Arm system
  server.on("/arm", []() {
    armed = true;
    alarmActive = false;
    server.send(200, "text/plain", "System Armed");
  });

  // Disarm system
  server.on("/disarm", []() {
    armed = false;
    alarmActive = false;
    server.send(200, "text/plain", "System Disarmed");
  });

  // Sensor status
  server.on("/status", []() {
    bool doorOpen = digitalRead(DOOR) == HIGH;
    bool motion = digitalRead(PIR);
    bool vibration = digitalRead(VIBRATION);

    String json = "{";
    json += "\"armed\":" + String(armed ? "true" : "false") + ",";
    json += "\"door\":" + String(doorOpen ? "true" : "false") + ",";
    json += "\"motion\":" + String(motion ? "true" : "false") + ",";
    json += "\"vibration\":" + String(vibration ? "true" : "false") + ",";
    json += "\"alarm\":" + String(alarmActive ? "true" : "false");
    json += "}";

    server.send(200, "application/json", json);
  });

  server.begin();
}

void loop(void) {
  server.handleClient();
  bool doorOpen = digitalRead(DOOR) == HIGH;
  bool motion = digitalRead(PIR);
  bool vibration = digitalRead(VIBRATION);

  // Trigger alarm
  if (armed && (doorOpen || motion || vibration)) {
    alarmActive = true;
  }

  // Alarm outputs
  if (alarmActive) {
    digitalWrite(BUZZER, HIGH);
    digitalWrite(LED, HIGH);
  }
  else {
    digitalWrite(BUZZER, LOW);
    digitalWrite(LED, LOW);
  }
}
