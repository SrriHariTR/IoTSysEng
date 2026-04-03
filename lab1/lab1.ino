#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Galaxy M53";
const char* password = "mzen8015";
const char* mqtt_server = "broker.hivemq.com";

WiFiClient espClient;
PubSubClient client(espClient);

#define TRIG_PIN 5
#define ECHO_PIN 18

typedef struct {
  unsigned long timestamp;
  float distance;
  bool occupied;
} OccupancyEvent;

QueueHandle_t eventQueue;

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.println("Connecting WiFi...");
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");
  Serial.println(WiFi.localIP());
}

void connectMQTT() {
  while (!client.connected()) {
    String clientId = "ESP32_" + String(random(10000));

    Serial.print("Connecting MQTT...");
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
    } else {
      Serial.print("failed: ");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  float distance = duration * 0.034 / 2;

  return distance;
}

void SensorTask(void *pvParameters) {

  bool motionActive = false;
  unsigned long motionStartTime = 0;
  unsigned long lastLogTime = 0;

  OccupancyEvent event;

  while (1) {

    float distance = readDistance();
    bool occupancyDetected = false;

    if (distance > 0 && distance < 50) {
      if (!motionActive) {
        motionActive = true;
        motionStartTime = millis();
      }

      if (millis() - motionStartTime >= 3000) {
        occupancyDetected = true;
      }
    } else {
      motionActive = false;
    }

    if (millis() - lastLogTime >= 1500) {

      event.timestamp = millis();
      event.distance = distance;
      event.occupied = occupancyDetected;

      xQueueSend(eventQueue, &event, portMAX_DELAY);

      Serial.print("Logged | Time: ");
      Serial.print(event.timestamp);
      Serial.print(" | Dist: ");
      Serial.print(event.distance);
      Serial.print(" cm | ");
      Serial.println(event.occupied ? "YES" : "NO");

      lastLogTime = millis();
    }

    vTaskDelay(pdMS_TO_TICKS(200));
  }
}

void CommunicationTask(void *pvParameters) {

  OccupancyEvent event;

  while (1) {

    if (WiFi.status() != WL_CONNECTED) {
      connectWiFi();
    }

    if (!client.connected()) {
      connectMQTT();
    }

    client.loop();

    if (xQueuePeek(eventQueue, &event, 0)) {

      if (WiFi.status() == WL_CONNECTED && client.connected()) {

        String payload = "{";
        payload += "\"time\":";
        payload += event.timestamp;
        payload += ",\"distance\":";
        payload += event.distance;
        payload += ",\"occupied\":";
        payload += (event.occupied ? "true" : "false");
        payload += "}";

        if (client.publish("esp32/occupancy", payload.c_str())) {

          Serial.print("Sent | ");
          Serial.println(payload);

          xQueueReceive(eventQueue, &event, 0);
        }
      }
    }

    Serial.print("Queue size: ");
    Serial.println(uxQueueMessagesWaiting(eventQueue));

    vTaskDelay(pdMS_TO_TICKS(200));
  }
}

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  eventQueue = xQueueCreate(50, sizeof(OccupancyEvent));

  client.setServer(mqtt_server, 1883);

  xTaskCreate(SensorTask, "Sensor Task", 2048, NULL, 1, NULL);
  xTaskCreate(CommunicationTask, "Comm Task", 4096, NULL, 1, NULL);
}

void loop() {}