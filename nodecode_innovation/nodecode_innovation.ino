#include <WiFiS3.h>
#include <ArduinoHttpClient.h>
#include <DHT.h>

#define SOIL_PIN A0
#define GAS_PIN A1
#define DHT11_PIN 2
#define DHTTYPE DHT11

DHT dht(DHT11_PIN, DHTTYPE);

// -------- WiFi Settings --------
char ssid[] = "rajveer";     // Replace with your WiFi name
char pass[] = "rajveer."; // Replace with your WiFi password

WiFiClient wifi;
HttpClient client = HttpClient(wifi, "192.168.151.86", 5000); // Replace IP

const String deviceID = "A";  // Use “B” for the other Arduino

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(SOIL_PIN, INPUT);
  pinMode(GAS_PIN, INPUT);

  // Connect to WiFi
  Serial.print("Connecting to WiFi...");
  while (WiFi.begin(ssid, pass) != WL_CONNECTED) {
    Serial.print(".");
    delay(1000);
  }
  Serial.println("Connected!");
}

void loop() {
  int soilRaw = analogRead(SOIL_PIN);
  int soilPercent = map(soilRaw, 800, 300, 0, 100);
  soilPercent = constrain(soilPercent, 0, 100);

  int gasValue = analogRead(GAS_PIN);
  float humidity = dht.readHumidity();
  float tempC = dht.readTemperature();

  if (isnan(humidity) || isnan(tempC)) {
    Serial.println("DHT11 read failed.");
    delay(3000);
    return;
  }

  // Debug print
  Serial.print("Sending: ");
  Serial.print("Moisture: "); Serial.print(soilPercent);
  Serial.print(" | Gas: "); Serial.print(gasValue);
  Serial.print(" | Humidity: "); Serial.print(humidity);
  Serial.print(" | Temp(C): "); Serial.println(tempC);

  // Prepare payload
  String postData = "device=" + deviceID +
                    "&moisture=" + soilPercent +
                    "&gas=" + gasValue +
                    "&humidity=" + String(humidity, 1) +
                    "&temp=" + String(tempC, 1);

  // Send POST
  client.beginRequest();
  client.post("/update");
  client.sendHeader("Content-Type", "application/x-www-form-urlencoded");
  client.sendHeader("Content-Length", postData.length());
  client.beginBody();
  client.print(postData);
  client.endRequest();

  int statusCode = client.responseStatusCode();
  String response = client.responseBody();
  Serial.print("Status: "); Serial.println(statusCode);
  Serial.print("Response: "); Serial.println(response);

  delay(3000);
}