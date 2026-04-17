#include <DHT.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

#define DHTPIN 13
#define DHTTYPE DHT11
#define LED_PIN 2

DHT dht(DHTPIN, DHTTYPE);

// WiFi
// const char* ssid = "Airtel_RamPonna";
// const char* pass = "rphs2345";

const char *ssid = "Galaxy M53";
const char *pass = "mzen8015";

// MQTT
const char *mqtt_server = "a1ukxye2b9nsqv-ats.iot.ap-south-1.amazonaws.com";
const int mqtt_port = 8883;

WiFiClientSecure espClient1;
PubSubClient client1(espClient1);

const char *thingName = "dht";

float targetTempGlobal = 40;

const char *root_ca = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDQTCCAimgAwIBAgITBmyfz5m/jAo54vB4ikPmljZbyjANBgkqhkiG9w0BAQsF
ADA5MQswCQYDVQQGEwJVUzEPMA0GA1UEChMGQW1hem9uMRkwFwYDVQQDExBBbWF6
b24gUm9vdCBDQSAxMB4XDTE1MDUyNjAwMDAwMFoXDTM4MDExNzAwMDAwMFowOTEL
MAkGA1UEBhMCVVMxDzANBgNVBAoTBkFtYXpvbjEZMBcGA1UEAxMQQW1hem9uIFJv
b3QgQ0EgMTCCASIwDQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBALJ4gHHKeNXj
ca9HgFB0fW7Y14h29Jlo91ghYPl0hAEvrAIthtOgQ3pOsqTQNroBvo3bSMgHFzZM
9O6II8c+6zf1tRn4SWiw3te5djgdYZ6k/oI2peVKVuRF4fn9tBb6dNqcmzU5L/qw
IFAGbHrQgLKm+a/sRxmPUDgH3KKHOVj4utWp+UhnMJbulHheb4mjUcAwhmahRWa6
VOujw5H5SNz/0egwLX0tdHA114gk957EWW67c4cX8jJGKLhD+rcdqsq08p8kDi1L
93FcXmn/6pUCyziKrlA4b9v7LWIbxcceVOF34GfID5yHI9Y/QCB/IIDEgEw+OyQm
jgSubJrIqg0CAwEAAaNCMEAwDwYDVR0TAQH/BAUwAwEB/zAOBgNVHQ8BAf8EBAMC
AYYwHQYDVR0OBBYEFIQYzIU07LwMlJQuCFmcx7IQTgoIMA0GCSqGSIb3DQEBCwUA
A4IBAQCY8jdaQZChGsV2USggNiMOruYou6r4lK5IpDB/G/wkjUu0yKGX9rbxenDI
U5PMCCjjmCXPI6T53iHTfIUJrU6adTrCC2qJeHZERxhlbI1Bjjt/msv0tadQ1wUs
N+gDS63pYaACbvXy8MWy7Vu33PqUXHeeE6V/Uq2V8viTO96LXFvKWlJbYK8U90vv
o/ufQJVtMVT8QtPHRh8jrdkPSHCa2XV4cdFyQzR1bldZwgJcJmApzyMZFo6IQ6XU
5MsI+yMRQ+hDKXJioaldXgjUkK642M4UwtBV8ob2xJNDd2ZhwLnoQdeXeGADbkpy
rqXRfboQnoZsG4q5WTP468SQvvG5
-----END CERTIFICATE-----
)EOF";

const char *device_cert = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDWTCCAkGgAwIBAgIUWUzcjIBA+fxBjYf8qnkC3OsYhUUwDQYJKoZIhvcNAQEL
BQAwTTFLMEkGA1UECwxCQW1hem9uIFdlYiBTZXJ2aWNlcyBPPUFtYXpvbi5jb20g
SW5jLiBMPVNlYXR0bGUgU1Q9V2FzaGluZ3RvbiBDPVVTMB4XDTI2MDQwNzA4MjQx
NVoXDTQ5MTIzMTIzNTk1OVowHjEcMBoGA1UEAwwTQVdTIElvVCBDZXJ0aWZpY2F0
ZTCCASIwDQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBANvju4DtcJOOhKCq7GMP
7s8gSW/xaFyJLOi08RTNkP+bhMYRZgfWagYIX5kVe6j5U6oGjnoyX3BFVTkJ1mo+
GgDTZ1vxZcqkdvpVb7TQ5fNzdDA7562VrLevNWdmGFqSyxY3rhP5XrASamXskQwh
JAIQ/Ic7XpWZBMmbZTOIHCEymSMr99v2iM8mM43lCpO/JxqcqdXw1pkykfMBis1L
0KxWsSDyHFHwjcKw5u0NFpK/Ci8AsewCDiUa+YjCWefbYSJlwLxgLrfTDjqr3jM2
mqxuSkmBrfshZOQwojTIgAyVGC2YNG4U7FDCF8wsQGiDkCVXVpo4P5l3gffqj6o/
miMCAwEAAaNgMF4wHwYDVR0jBBgwFoAUQuODMI/W5uMyoFs2tqOFn2uCONEwHQYD
VR0OBBYEFBeUzsAp1q+zbGI990TvabrIzgk9MAwGA1UdEwEB/wQCMAAwDgYDVR0P
AQH/BAQDAgeAMA0GCSqGSIb3DQEBCwUAA4IBAQBQIdY4xvs8kvt9gGaXDgcXwJEN
1jlWgrBAPpEwTU53fkURC/SGqmZjl21c0rIO65boMVa0kfAs4ucA6/fkh1KSUKch
7zjo7Ldok3RKKMvgCEw+Y/sjBe86CodifvtpgN5M1Ybh7euq1E4QSiKgZxENjlc6
76K0LscGzJJj/nvao5QQfFoKn/T0zsEb06kRvB5ANTgQylIoaE9WBltXswvH1WRx
BmBOp9WmHcm7ijUjdqr9//rngEDtfBTenIYfcp+fUDZpp8mnFM6Wbeg1Vkf5ygx6
GZao3u1i5J0dWhtI2krZ0zLl7tmzt/cbdGcrYIr0cUECWvpIjdPvHA86Nqin
-----END CERTIFICATE-----

)EOF";

const char *private_key = R"EOF(
-----BEGIN RSA PRIVATE KEY-----
MIIEowIBAAKCAQEA2+O7gO1wk46EoKrsYw/uzyBJb/FoXIks6LTxFM2Q/5uExhFm
B9ZqBghfmRV7qPlTqgaOejJfcEVVOQnWaj4aANNnW/FlyqR2+lVvtNDl83N0MDvn
rZWst681Z2YYWpLLFjeuE/lesBJqZeyRDCEkAhD8hztelZkEyZtlM4gcITKZIyv3
2/aIzyYzjeUKk78nGpyp1fDWmTKR8wGKzUvQrFaxIPIcUfCNwrDm7Q0Wkr8KLwCx
7AIOJRr5iMJZ59thImXAvGAut9MOOqveMzaarG5KSYGt+yFk5DCiNMiADJUYLZg0
bhTsUMIXzCxAaIOQJVdWmjg/mXeB9+qPqj+aIwIDAQABAoIBAQC7wcEhXZ164X6u
EkS2caxggBk01NVf7mHCcn5IXR8qowjEd6a/mn39mLjIZmeo6Pxfeim+fbSwkQMs
KRJEtbJOcjUXdRCN79EIAFvZ8WXocvULGpvAxMUuMxVOrQaukBmJZxHlTFFl1tOz
JETWLpYojYiTkEY7RuWnoGDRl68tSAnqfSvLo+Ai7mttUh1uOj3n3E5Y5xkgI5Jj
y5czqp2l1LNRTX7EWLx60FAesQ9t+0ln6Q2GTTocshlCl5ZRW58YvCeYl+wzjwt1
EI6g+NS6SOms39K7xMTFjvsFLS1cuUIuJgKodOnVfr83bqCnYUllEcVzjuWXY5mL
SGdDnlUBAoGBAPGxD0I2HkD2jBPqA/njY3JNN/nNBsV5wJHbdunah/73uMbkDg+J
VNAiivMjzZ5aeKuhymRNDOOzPFKXFbQ/SJtaD82bdftPA9H3vlwvDRgX+kFrnSsr
QWJOH7qoiVTP/zYO9QH6ufBaEVodGoJom+oCcTet5AeHIfV//udT5w1TAoGBAOjo
QNbWjsaECBtXVArLjT2OzSUySADp4a9ANe2fpL3negtLapUQhl0su/PKaeUQvLEs
nrDzHpekpdyvNZdO08SODrq1wmW3E61m/p5fVEQ9b15eaps0xt13MnY5BeHQMJYS
mJSApGzRzCGHxfwdZMXDnvatlLLdQyLHnwK3AtXxAoGAFc9eiyELFd2pwlpJxZEJ
dlUVigtAYy2bfQ4K6wt3XkDIgdoukqRX7PhRBaPjeDi9zu8ormhtk1anSOStZriX
Or2j03AF84mr1JTArtzoF5aCVMj7Q9wBaHeYUWXIDsk+RIiQ/366rL/T9QfPTplW
CIXz5YxhmXROUjMcs49UuFUCgYA4ICfn3cKAQjb158B/7Xd22x/Ck/BYEARryAx2
297GSK7XY/AmRdorP+l3IVMNeVAPXhJLz/qSToINwUcn1D4iAp24Dq7u9gRO6B/5
qD1VSHy7AAOurTQzEFNfu/QX66SZtZeBSdLVymTnu6FRVQAAzFhVV5Ua2Ukha3t9
Gv8a8QKBgCW6p/mZeZ3sYgPNnzhDjkyag1YSGSPFPwuSPwAaBm1Z9BfmV/yfewA4
kFa6wDBOabqs6BJ8HZE/l5pZxnwpggiPSbOEJ9bMf21T4Ifs77M7BK0HAz/htt9I
8BtdW8X2iGWOZ9i+dkHnX64afoJ+xaFxbitKgNTSjr7fsfnyor6C
-----END RSA PRIVATE KEY-----
)EOF";

String updateTopic = "$aws/things/" + String(thingName) + "/shadow/update"; //publish
String deltaTopic = "$aws/things/" + String(thingName) + "/shadow/update/delta"; //subscribe

void connectWiFi()
{
  Serial.println("Connecting to " + String(ssid));
  WiFi.begin(ssid, pass);

  while (WiFi.status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("Connected Successfully!!!");
  Serial.println(WiFi.localIP());
}

void callback(char *topic, byte *payload, unsigned int length)
{

  Serial.println("\nDelta received!");

  StaticJsonDocument<256> doc;
  deserializeJson(doc, payload, length);

  float targetTemp = doc["state"]["targetTemp"];
  targetTempGlobal = targetTemp;

  Serial.print("Target Temp: ");
  Serial.println(targetTemp);

  float currentTemp = dht.readTemperature();

  if (currentTemp >= targetTemp)
  {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("Fan ON");
  }
  else
  {
    digitalWrite(LED_PIN, LOW);
    Serial.println("Fan OFF");
  }

  StaticJsonDocument<256> report;
  report["state"]["reported"]["targetTemp"] = targetTemp;

  char buffer[256];
  serializeJson(report, buffer);

  client1.publish(updateTopic.c_str(), buffer);

  Serial.println("Reported updated → Delta cleared");
}

void setup()
{
  pinMode(LED_PIN, OUTPUT);
  // digitalWrite(LED_PIN, LOW);
  dht.begin();
  Serial.println("DHT11 Sensor Started...");

  Serial.begin(115200);
  delay(1000);

  connectWiFi();

  // NTP
  configTime(0, 0, "pool.ntp.org");

  time_t now = time(nullptr);
  while (now < 100000)
  {
    delay(500);
    Serial.print(".");
    now = time(nullptr);
  }

  Serial.println("\nTime synced!");

  // Certi
  espClient1.setCACert(root_ca);
  espClient1.setCertificate(device_cert);
  espClient1.setPrivateKey(private_key);

  client1.setServer(mqtt_server, mqtt_port);
  client1.setCallback(callback);
}

StaticJsonDocument<256> doc;

void loop()
{

  if (WiFi.status() != WL_CONNECTED)
  {
    connectWiFi();
  }

  // MQTT reconnect
  if (!client1.connected())
  {
    Serial.print("Connecting AWS...");
    if (client1.connect("ESP32Client"))
    {
      Serial.println("Connected!");
      client1.subscribe(deltaTopic.c_str());
    }
    else
    {
      Serial.print("Failed, rc=");
      Serial.println(client1.state());
      delay(2000);
      return;
    }
  }

  client1.loop();
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  if (isnan(humidity) || isnan(temperature))
  {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  Serial.print("\nTarget: ");
  Serial.println(targetTempGlobal);

  if (temperature >= targetTempGlobal)
  {
    digitalWrite(LED_PIN, HIGH);
  }
  else
  {
    digitalWrite(LED_PIN, LOW);
  }
  doc.clear();
  doc["state"]["reported"]["temperature"] = temperature;
  doc["state"]["reported"]["humidity"] = humidity;

  char buffer[256];
  serializeJson(doc, buffer);

  client1.publish(updateTopic.c_str(), buffer);

  Serial.println("Sent reported:");
  Serial.println(buffer);

  delay(5000);
}