# Practica 3

### *Practica A: Generación de una pagina web*

> ```cpp
> #include <Arduino.h>
> #include <WiFi.h>
> #include <WebServer.h>
> 
> // SSID & Password
> const char* ssid = "Nautilus"; // Enter your SSID here
> const char* password = "20000Leguas"; //Enter your Password here
> WebServer server(80);
> 
> // Capçalera handle root
> void handle_root ();
> 
> // Object of WebServer(HTTP port, 80 is defult)
> void setup() {
> Serial.begin(115200);
> Serial.println("Try Connecting to ");
> Serial.println(ssid);
> 
> // Connect to your wi-fi modem
> WiFi.begin(ssid, password);
> 
> // Check wi-fi is connected to wi-fi network
> while (WiFi.status() != WL_CONNECTED) {
> delay(1000);
> Serial.print(".");
> }
> Serial.println("");
> Serial.println("WiFi connected successfully");
> Serial.print("Got IP: ");
> Serial.println(WiFi.localIP()); //Show ESP32 IP on serial
> server.on("/", handle_root);
> server.begin();
> Serial.println("HTTP server started");
> delay(100);
> }
>
> void loop() {
> server.handleClient();
> }
>
> // HTML & CSS contents which display on web server
> String HTML = "<!DOCTYPE html>\
> <html>\
> <head>\
> <meta http-equiv='refresh' content='2'>\
> <title>Temperatura ESP32</title>\
> </head>\
> <body>\
> <h1>Temperatura ESP32</h1>\
> <h2>%TEMP%</h2>\
> </body>\
> </html>";
> 
> // Handle root url (/)
> void handle_root() {
>   float tempC = temperatureRead();           // ºC
>   String page = HTML;
>   page.replace("%TEMP%", String(tempC,1) + " C"); // 1 decimal
>   server.send(200, "text/html", page);
> }
> ```

### **Sortida pel terminal**

<img width="1600" height="900" alt="P3A" src="https://github.com/user-attachments/assets/11bd51b4-f162-4f6f-8d45-e87917024b2c" />

### **Visualización de la conexión a la pagina web con un navegador**

<img width="1680" height="1050" alt="Captura de pantalla 2026-03-24 a las 17 36 32" src="https://github.com/user-attachments/assets/b1c88242-e208-4f36-a810-036ff5aa0ce4" />

## Programa integrat al codi de HTML

> ```html
> String HTML = 
> "<!DOCTYPE html>\
> <html>\
> <head>\
> <meta http-equiv='refresh' content='2'>\
> <title>Temperatura ESP32</title>\
> </head>\
> <body>\
> <h1>Temperatura ESP32</h1>\
> <h2>%TEMP%</h2>\
> </body>\
> </html>";
> ```
