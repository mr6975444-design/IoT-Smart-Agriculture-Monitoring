
#define BLYNK_TEMPLATE_ID "TMPL3D2K102GS"
#define BLYNK_TEMPLATE_NAME "Smart Agriculture "
#define BLYNK_AUTH_TOKEN "d0q2yHO4Q_k0jwoPMJRbI307RaxssloE"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

// Sensor pins
#define DHTPIN 4
#define DHTTYPE DHT22
#define SOIL_PIN 34
#define LIGHT_PIN 35

// WiFi credentials
char ssid[] = "Wokwi-GUEST";
char pass[] = "";

// Soil moisture threshold
#define SOIL_THRESHOLD 1500

// Sensor object
DHT dht(DHTPIN, DHTTYPE);
BlynkTimer timer;

// Irrigation variables
int irrigationStatus = 0;
int manualIrrigation = 0;
int irrigationMode = 0;

// Receive manual irrigation control from V5
BLYNK_WRITE(V5) {
  manualIrrigation = param.asInt();

  Serial.print("Manual Irrigation: ");
  Serial.println(manualIrrigation);
}

// Receive irrigation mode from V6
BLYNK_WRITE(V6) {
  irrigationMode = param.asInt();

  Serial.print("Irrigation Mode: ");
  Serial.println(
    irrigationMode == 0 ? "AUTOMATIC" : "MANUAL"
  );
}

// Synchronize values when Blynk connects
BLYNK_CONNECTED() {
  Blynk.syncVirtual(V5, V6);
}

// Send sensor data and calculate irrigation request
void sendSensorData() {

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  int soilMoisture = analogRead(SOIL_PIN);
  int lightIntensity = analogRead(LIGHT_PIN);

  Serial.println();
  Serial.println("============================");
  Serial.println("SMART AGRICULTURE MONITORING");
  Serial.println("============================");

  // Temperature
  if (!isnan(temperature)) {
    Blynk.virtualWrite(V0, temperature);

    Serial.print("Temperature: ");
    Serial.print(temperature);
    Serial.println(" °C");
  } else {
    Serial.println("Temperature reading error");
  }

  // Humidity
  if (!isnan(humidity)) {
    Blynk.virtualWrite(V1, humidity);

    Serial.print("Humidity: ");
    Serial.print(humidity);
    Serial.println(" %");
  } else {
    Serial.println("Humidity reading error");
  }

  // Soil moisture
  Blynk.virtualWrite(V2, soilMoisture);

  Serial.print("Soil Moisture: ");
  Serial.println(soilMoisture);

  // Light intensity
  Blynk.virtualWrite(V3, lightIntensity);

  Serial.print("Light Intensity: ");
  Serial.println(lightIntensity);

  // Automatic irrigation decision
  int automaticRequest =
    (soilMoisture < SOIL_THRESHOLD) ? 1 : 0;

  // Select irrigation mode
  if (irrigationMode == 0) {

    // Automatic mode
    irrigationStatus = automaticRequest;

    Serial.println("Mode: AUTOMATIC");

  } else {

    // Manual mode
    irrigationStatus = manualIrrigation;

    Serial.println("Mode: MANUAL");
  }

  // Display irrigation decision
  Serial.print("Automatic Request: ");
  Serial.println(automaticRequest);

  Serial.print("Manual Control: ");
  Serial.println(manualIrrigation);

  Serial.print("Final Irrigation Status: ");
  Serial.println(irrigationStatus);

  // Send final irrigation status to Blynk V4
  Blynk.virtualWrite(V4, irrigationStatus);

  Serial.println("Sensor data sent to Blynk");
  Serial.println("============================");
}

void setup() {

  Serial.begin(115200);

  dht.begin();

  Serial.println();
  Serial.println("Smart Agriculture System Starting...");

  Serial.println("Connecting to Blynk...");

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("Blynk connected successfully!");

  // Read sensors every 2 seconds
  timer.setInterval(2000L, sendSensorData);
}

void loop() {

  Blynk.run();

  timer.run();
}

