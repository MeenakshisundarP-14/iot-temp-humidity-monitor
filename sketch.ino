#include <WiFi.h>
#include <DHT.h>
#include <ThingSpeak.h>

#define DHTPIN 15        // GPIO15 connected to DHT22 SDA
#define DHTTYPE DHT22

// Wokwi virtual Wi-Fi (no password needed)
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Paste your real Write API Key ONLY while testing.
// Reset channelID to 0 and apiKey to the placeholder before
// saving a public link or uploading to GitHub!
unsigned long channelID = 3624957;
const char* apiKey = "";

WiFiClient client;
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  ThingSpeak.begin(client);

  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi connected!");
}

void loop() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Sensor read failed! Retrying...");
    delay(2000);
    return;
  }

  Serial.printf("Temp: %.1f C | Humidity: %.1f %%\n", t, h);

  ThingSpeak.setField(1, t);
  ThingSpeak.setField(2, h);

  int code = ThingSpeak.writeFields(channelID, apiKey);
  if (code == 200) {
    Serial.println("ThingSpeak update OK");
  } else {
    Serial.println("ThingSpeak send failed, HTTP code: " + String(code));
  }

  delay(15000); // Free ThingSpeak tier allows 1 update per 15 seconds
}