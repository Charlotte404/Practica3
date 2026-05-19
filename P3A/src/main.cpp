#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>

// SSID & Password
const char* ssid = "Nautilus"; // Enter your SSID here
const char* password = "20000Leguas"; //Enter your Password here
WebServer server(80);

// Capçalera handle root
void handle_root ();

// Object of WebServer(HTTP port, 80 is defult)
void setup() {
Serial.begin(115200);
Serial.println("Try Connecting to ");
Serial.println(ssid);

// Connect to your wi-fi modem
WiFi.begin(ssid, password);

// Check wi-fi is connected to wi-fi network
while (WiFi.status() != WL_CONNECTED) {
delay(1000);
Serial.print(".");
}
Serial.println("");
Serial.println("WiFi connected successfully");
Serial.print("Got IP: ");
Serial.println(WiFi.localIP()); //Show ESP32 IP on serial
server.on("/", handle_root);
server.begin();
Serial.println("HTTP server started");
delay(100);
}
void loop() {
server.handleClient();
}
// HTML & CSS contents which display on web server
String HTML = "<!DOCTYPE html>\
<html>\
<head>\
<meta http-equiv='refresh' content='2'>\
<title>Temperatura ESP32</title>\
</head>\
<body>\
<h1>Temperatura ESP32</h1>\
<h2>%TEMP%</h2>\
</body>\
</html>";

// Handle root url (/)
void handle_root() {
  float tempC = temperatureRead();           // ºC
  String page = HTML;
  page.replace("%TEMP%", String(tempC,1) + " C"); // 1 decimal
  server.send(200, "text/html", page);
}