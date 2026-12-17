
#include <WiFi.h>
#include <PubSubClient.h>
#include <math.h>

// WiFi settings
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT settings
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* mqtt_topic = "vehicle/data";

// ESP32 pins
#define LED_PIN 26
#define BUZZER_PIN 27

WiFiClient espClient;
PubSubClient client(espClient);

// Starting GPS position
double latitude = 12.971600;
double longitude = 77.594597;

// Reference position
double homeLat = 12.971600;
double homeLon = 77.594597;

// Geofence threshold
const double ALERT_DISTANCE = 200.0;

// Simulated movement
const double STEP = 0.0001;

unsigned long lastPublish = 0;

// Calculate distance between coordinates
double calculateDistance(double lat1, double lon1,
                         double lat2, double lon2) {

  const double R = 6371000.0;

  double dLat = radians(lat2 - lat1);
  double dLon = radians(lon2 - lon1);

  double a = sin(dLat / 2) * sin(dLat / 2) +
             cos(radians(lat1)) *
             cos(radians(lat2)) *
             sin(dLon / 2) * sin(dLon / 2);

  double c = 2 * atan2(sqrt(a), sqrt(1 - a));

  return R * c;
}

// Connect to WiFi
void connectWiFi() {
  Serial.print("Connecting to WiFi...");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
}

// Connect to MQTT
void reconnectMQTT() {
  while (!client.connected()) {
    Serial.println("Connecting to MQTT...");

    if (client.connect("ESP32VehicleTracker")) {
      Serial.println("MQTT Connected!");
    } else {
      Serial.print("MQTT failed, state: ");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  connectWiFi();

  client.setServer(mqtt_server, mqtt_port);

  reconnectMQTT();
}

void loop() {

  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  if (!client.connected()) {
    reconnectMQTT();
  }

  client.loop();

  if (millis() - lastPublish >= 3000) {

    lastPublish = millis();

    // Calculate distance from home
    double distance = calculateDistance(
      homeLat, homeLon,
      latitude, longitude
    );

    // Determine security status
    String status;

    if (distance > ALERT_DISTANCE) {
      status = "THEFT ALERT";

      digitalWrite(LED_PIN, HIGH);
      digitalWrite(BUZZER_PIN, HIGH);
    } else {
      status = "SAFE";

      digitalWrite(LED_PIN, LOW);
      digitalWrite(BUZZER_PIN, LOW);
    }

    // Simulated vehicle speed
    double speed = 20.0;

    // Create JSON message
    char payload[250];

    snprintf(payload, sizeof(payload),
      "{\"latitude\":%.6f,"
      "\"longitude\":%.6f,"
      "\"speed\":%.2f,"
      "\"distance\":%.2f,"
      "\"status\":\"%s\"}",
      latitude,
      longitude,
      speed,
      distance,
      status.c_str()
    );

    // Print information
    Serial.println("\nVehicle GPS Information:");
    Serial.println(payload);

    // Publish MQTT message
    if (client.publish(mqtt_topic, payload)) {
      Serial.println("MQTT: Data Published Successfully!");
    } else {
      Serial.println("MQTT Publish Failed!");
    }

    // Simulate vehicle movement
    if (distance < 150.00) {
      latitude += STEP;
      longitude += STEP;
}
  }
}

