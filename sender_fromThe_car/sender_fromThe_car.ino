#include <SPI.h>
#include <RF24.h>
#include <DHT.h>
#include <Wire.h>
#include <BH1750.h>

#define DHTPIN 2
#define DHTTYPE DHT11

// Relay for Pump
#define RELAY_PIN 6

DHT dht(DHTPIN, DHTTYPE);
BH1750 lightMeter;

RF24 radio(9, 10);

const byte address[6] = "NODE1";

struct __attribute__((packed)) SensorData {
  float temperature;
  float humidity;
  float soil;
  float light;
};

SensorData data;

void setup() {

  Serial.begin(9600);

  dht.begin();

  Wire.begin();

  if (lightMeter.begin()) {
    Serial.println("BH1750 OK");
  } else {
    Serial.println("BH1750 ERROR");
  }

  if (!radio.begin()) {
    Serial.println("NRF24 ERROR");
    while (1);
  }

  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_LOW);
  radio.stopListening();

  // Pump Relay Setup
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);   // Relay OFF (Active LOW relay)

  Serial.print("Struct Size = ");
  Serial.println(sizeof(SensorData));

  Serial.println("Sender Ready");
}

void loop() {

  // Read DHT11
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();

  if (isnan(temp)) temp = -1;
  if (isnan(hum)) hum = -1;

  // Read Soil Sensor
  int soilRaw = analogRead(A0);

  float soilPercent =
      map(soilRaw, 1023, 300, 0, 100);

  soilPercent =
      constrain(soilPercent, 0, 100);

  // ==========================
  // Pump Control
  // ==========================
  if (soilPercent < 10) {
    digitalWrite(RELAY_PIN, LOW);   // Pump ON
    Serial.println("PUMP ON");
  }
  else {
    digitalWrite(RELAY_PIN, HIGH);  // Pump OFF
    Serial.println("PUMP OFF");
  }

  // Read Light Sensor
  float lux = lightMeter.readLightLevel();

  // Store Data
  data.temperature = temp;
  data.humidity = hum;
  data.soil = soilPercent;
  data.light = lux;

  // Send Data
  bool ok = radio.write(&data, sizeof(data));

  // Serial Monitor Output
  Serial.println("---------------------");

  Serial.print("Temp: ");
  Serial.println(data.temperature);

  Serial.print("Humidity: ");
  Serial.println(data.humidity);

  Serial.print("Soil Raw: ");
  Serial.println(soilRaw);

  Serial.print("Soil %: ");
  Serial.println(data.soil);

  Serial.print("Light: ");
  Serial.println(data.light);

  if (ok)
    Serial.println("Data Sent");
  else
    Serial.println("Send Failed");

  delay(2000);
}