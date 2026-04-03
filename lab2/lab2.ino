#include <PZEM004Tv30.h>
#include <HardwareSerial.h>
#include <WiFi.h>
#include <PubSubClient.h>

#define RX_PIN 16
#define TX_PIN 17

HardwareSerial pzemSerial(2);
PZEM004Tv30 pzem(pzemSerial, RX_PIN, TX_PIN);

const char* ssid = "SNUC";
const char* password = "snu12345";

const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;

const char* topic_alert = "pzem/alert";

WiFiClient espClient;
PubSubClient client(espClient);

float CURRENT_THRESHOLD = 29.0;

void setup_wifi()
{
    Serial.println("Connecting to WiFi...");
    WiFi.begin(ssid, password);

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }

    Serial.println("\nWiFi connected");
}

void reconnect_mqtt()
{
    while (!client.connected())
    {
        Serial.print("Connecting to MQTT...");

        String clientId = "ESP32Client-" + String(random(1000, 9999));

        if (client.connect(clientId.c_str()))
        {
            Serial.println("connected");
        }
        else
        {
            Serial.print("failed, rc=");
            Serial.print(client.state());
            Serial.println(" retrying...");
            delay(2000);
        }
    }
}

void setup()
{
    Serial.begin(115200);

    pzemSerial.begin(9600, SERIAL_8N1, RX_PIN, TX_PIN);

    setup_wifi();

    client.setServer(mqtt_server, mqtt_port);
    client.setKeepAlive(60);

    Serial.println("PZEM-004T V3.0 Power Meter Reading");
    pinMode(12, OUTPUT);
}

void loop()
{
    if (!client.connected())
    {
        reconnect_mqtt();
    }
    client.loop();

    float voltage = pzem.voltage();
    float current = pzem.current();
    float power = pzem.power();
    float energy = pzem.energy();
    float frequency = pzem.frequency();
    float pf = pzem.pf();

    if (isnan(voltage) || isnan(current))
    {
        Serial.println("PZEM not responding!");
    }
    else
    {
        float current_mA = current * 1000;

        Serial.print("Voltage: ");
        Serial.print(voltage);
        Serial.println(" V");

        Serial.print("Current: ");
        Serial.print(current, 4);
        Serial.print(" A (");
        Serial.print(current_mA, 2);
        Serial.println(" mA)");

        Serial.print("Power: ");
        Serial.print(power);
        Serial.println(" W");

        Serial.print("Energy: ");
        Serial.print(energy, 3);
        Serial.println(" kWh");

        Serial.print("Frequency: ");
        Serial.print(frequency);
        Serial.println(" Hz");

        Serial.print("PF: ");
        Serial.println(pf);

        if (current_mA > CURRENT_THRESHOLD)
        {
            Serial.println("Current exceeded threshold!");
            digitalWrite(12, HIGH);
            String alertMsg = "High current detected: " + String(current_mA) + " mA\n" + "V:"+ String(voltage) + "v\n"+ "Power:"+ String(power) + "w\n" + "Ener:"+ String(energy) + "kWh\n" + "Freq:"+ String(frequency) + "hz";
            client.publish(topic_alert, alertMsg.c_str());
        }
        else{
            digitalWrite(12, LOW);
        }
    }

    Serial.println("----------------------");
    delay(2000);
}