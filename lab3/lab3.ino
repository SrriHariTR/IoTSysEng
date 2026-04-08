#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>


// PZEM
// #include <PZEM004Tv30.h>

// WiFi
const char* ssid = "Airtel_RamPonna";
const char* pass = "rphs2345";

// const char* ssid = "srri";
// const char* pass = "das12345";

// MQTT
const char* mqtt_server = "a1ukxye2b9nsqv-ats.iot.ap-south-1.amazonaws.com";
const int mqtt_port = 8883;

WiFiClientSecure espClient1;
WiFiClientSecure espClient2;

PubSubClient client1(espClient1); // hello
PubSubClient client2(espClient2); // hi
String lastTopic = "";

const char* root_ca = R"EOF(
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

const char* device_cert = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDWTCCAkGgAwIBAgIUdwnVuTR703xvIX3x8MxskShxqLkwDQYJKoZIhvcNAQEL
BQAwTTFLMEkGA1UECwxCQW1hem9uIFdlYiBTZXJ2aWNlcyBPPUFtYXpvbi5jb20g
SW5jLiBMPVNlYXR0bGUgU1Q9V2FzaGluZ3RvbiBDPVVTMB4XDTI2MDMzMTE1MjIx
MVoXDTQ5MTIzMTIzNTk1OVowHjEcMBoGA1UEAwwTQVdTIElvVCBDZXJ0aWZpY2F0
ZTCCASIwDQYJKoZIhvcNAQEBBQADggEPADCCAQoCggEBAKfRgKc/wrpPHyW5s+cT
2oRExIiGQHdo3+i7u86NWcpvATP38jJf4BuK3YPHfWxbM+GSxZoSvHzSN8Y54406
4LPpdffyqdkisCpiUg/qWHvg6MSjfZVnO28dI2N3ybUfW2CnOFwXvSk98mQ1XZfp
1u27DFMMcZ+Z+YjqungAXWZP06TAGHJOSmr3+FUU7O3ORucb7DDD+Xy40RiupBG1
VyvNiQZWn/dX6w/nGmcN2ZG9IMWFe71z9ZbXWwjxYuX+HDqxNqF0aK+KfRSeIXdt
C+tuquhCGfcSSRtutYUhZPD0GpVKfy5/Thd8sw1u9Yg3Mg1xSOG5tiW3v0BbNGtC
8Q8CAwEAAaNgMF4wHwYDVR0jBBgwFoAUEG354tJYoRhJZq0953jFI+wCkYYwHQYD
VR0OBBYEFKs46/iVS5NCukZgAfgB8b5LHtkFMAwGA1UdEwEB/wQCMAAwDgYDVR0P
AQH/BAQDAgeAMA0GCSqGSIb3DQEBCwUAA4IBAQBbaIUWBYoh3PeO+ZaazAzbVfI3
nclBCqztE84INu4QGvCB6zleLoMSGTu27SbWG1Yx+ZGqQYS8yRnLRVSCdz5QH6s+
6H6/YWBAB+UxOKqIFMO6sN0gDq5g+5tdqUSvnJMvpsnRVdjVVe5vadiQ0ETT7XHk
22PS/dzrv/JL8nZtgBiEBU7nmhYZhDVK+kMNCgStdcYior32ruKjpM+TO2r79nFU
acs4E7ReHhhvQs4BZyafbkV+DGhIYnuEK181l13ipVhPI4bXjjPDM022Bn+QjnY0
Y+9lzz1umQ0yCFWWTE7Z7Hfs7MEWbvpfajcK6GmQaywlWiFmk5ygcACXaxjx
-----END CERTIFICATE-----

)EOF";

const char* private_key = R"EOF(
-----BEGIN RSA PRIVATE KEY-----
MIIEpAIBAAKCAQEAp9GApz/Cuk8fJbmz5xPahETEiIZAd2jf6Lu7zo1Zym8BM/fy
Ml/gG4rdg8d9bFsz4ZLFmhK8fNI3xjnjjTrgs+l19/Kp2SKwKmJSD+pYe+DoxKN9
lWc7bx0jY3fJtR9bYKc4XBe9KT3yZDVdl+nW7bsMUwxxn5n5iOq6eABdZk/TpMAY
ck5Kavf4VRTs7c5G5xvsMMP5fLjRGK6kEbVXK82JBlaf91frD+caZw3Zkb0gxYV7
vXP1ltdbCPFi5f4cOrE2oXRor4p9FJ4hd20L626q6EIZ9xJJG261hSFk8PQalUp/
Ln9OF3yzDW71iDcyDXFI4bm2Jbe/QFs0a0LxDwIDAQABAoIBAQCXx0JtgZxTtsW7
8AXGw80JfcymkY1yshZ4vnowaOVB0j2rS9/wMYhWQLTxv5YvTxlQNdej7rgsyFAL
Z0Xn8M1Typ2YQA/fw6DC5KPFozSd7Z94YUluu6wkZZ0hFDEJMDAL7ZFqsUmzKES2
3xEkGSj7YAXYgtOs/qySaYF2kRXoNmks4vUeAt/Qa2RPO5+HAkkKqh2m9U0ebMN2
vKKrasfRFp30n/9vOKk8U7E6Wk4VtsPJC+K8T9EGYBv8Iy07uWanGM4KKjV3udWv
305wx8U1jZrDf+CBSQusN5jDk0Iu7NEn1AXZIjnPVq50pzzdDgh0tlQN4vx0x28o
vPngnRphAoGBANjRXYgMAvr6c4PxTEZRtBpqM3IwobVt82pty51ASq9WD38hDfzW
7a8qz+S8s8QTNycy7ZGXBbOBgVptYOTrcAPRt/eNzBhzCQHPP3j4VLJjDpvenahf
BLmNzzgxVfCuoNLyZLnCSGy6ho/RezdSAhbYphMILe9gH7we8bFRUlpfAoGBAMYl
Rue5vdi57BX7f18UghJGsOguov9h6qlZx6jiR8Y8p0/YWB7db38xjfVF9o4ZDa4T
zU+15HnvkNNZCuHdWOWIz7FWBap0yQzELykq7gysu722/KaOoGTYh9JPv2wlr5+9
uNnF7aSv+Y4KpLhrMGV32xaHCSJHjHI7UAcBXEdRAoGBAJRJLKTdQjSQkeyNXVNC
keD2/VR9ujsxhacmjHlx/SJJw7N40e44uLpyl1ijTncthS0EAcLu/PE2A1frMred
5jBWgHGIwyt9kY1xRsHfZV3Trawg5sa+paaaPDz8UQCZDlj3ergpDgt+zoUSCild
pxwk9ABUOcZbgZjRuQ9CxQYVAoGAPTx8A1V2BKrA+bI2FQ5jfH54Yek32rFKMnha
qij0gaFxG84Cvdc1hBuugaTTo+q+PZRFGWNfbwfIvGiCYndj59w2Q9oP+jQJhnaD
FLf9xdEEXIdW4aqmi0QYBbk7sZKcCkQ6AqOW5BS2jV1gttX5qQI3pWiqO/vcvdjy
zJdxC2ECgYB306BmWmucsOQW/XtqksgM+b9pc0EItBlDbDEHbcZt0Fp+X/9mWHNG
QQqI2x6y8YZw7mj38P3LF9xpFFpwNPSWHjblqoRVv88YEuh02mQknxHBX1vxFnRW
dO6zv3/W7yRMsugwnbqqjQFgq9LtWHFZNvdWy01eyDc+ag+RqVqNaQ==
-----END RSA PRIVATE KEY-----


)EOF";

// PZEM
// #define RX_PIN 16
// #define TX_PIN 17

// HardwareSerial pzemSerial(2);
// PZEM004Tv30 pzem(pzemSerial, RX_PIN, TX_PIN);

// WiFi
void connectWiFi(){
    Serial.println("Connecting to "+String(ssid));
    WiFi.begin(ssid, pass);

    while(WiFi.status() != WL_CONNECTED){
        delay(500);
        Serial.print(".");
    }

    Serial.println("Connected Successfully!!!");
    Serial.println(WiFi.localIP());
}

// MQTT
// void connectMQTT(){
//     if(client.connected()) return;

//     Serial.print("Connecting to "+String(mqtt_server));

//     if(client.connect("IoTEsp")){
//         Serial.println("connected");

//         if(client.subscribe("esp32/awshi")){
//             Serial.println("Subscribed OK");
//         } else {
//             Serial.println("Subscribe failed");
//         }

//     } else {
//         Serial.print("failed, rc=");
//         Serial.println(client.state());
//     }
// }

const char *topic ="esp32/awshi";

void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message received on topic: ");
  Serial.println(topic);

  Serial.print("Message: ");
  for (int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();
}

void connectMQTT1(){
    if(client1.connected()) return;

    if(client1.connect("ESP_Hello")){
        Serial.println("Client1 connected");

        if(client1.subscribe("esp32/awshi")){
            Serial.println("Subscribed OK");
        } else {
            Serial.println("Subscribe failed");
        }
    }
}

void connectMQTT2(){
    if(client2.connected()) return;

    if(client2.connect("ESP_Hi")){
        Serial.println("Client2 connected");
    } else {
        Serial.println("Client2 failed");
    }
}
void setup(){
    Serial.begin(115200);
    delay(1000);

    connectWiFi();

    // NTP
    configTime(0, 0, "pool.ntp.org");

    time_t now = time(nullptr);
    while (now < 100000) {
        delay(500);
        Serial.print(".");
        now = time(nullptr);
    }

    Serial.println("\nTime synced!");

    // Certi
    espClient1.setCACert(root_ca);
    espClient1.setCertificate(device_cert);
    espClient1.setPrivateKey(private_key);

    espClient2.setCACert(root_ca);
    espClient2.setCertificate(device_cert);
    espClient2.setPrivateKey(private_key);

    // MQTT servers
    client1.setServer(mqtt_server, mqtt_port);
    client2.setServer(mqtt_server, mqtt_port);

    client1.setCallback(callback);
}

void loop(){

    if (WiFi.status() != WL_CONNECTED) {
        connectWiFi();
    }

    // Maintain both connections
    if (!client1.connected()) connectMQTT1();
    if (!client2.connected()) connectMQTT2();

    client1.loop();
    client2.loop();

    static unsigned long last = 0;
    static unsigned long lastHi = 0;
    static int poggy = 0;

    // HELLO every 3 sec (SAFE CLIENT)
    if (millis() - last > 3000) {
        last = millis();

        poggy++;
        char payload[100];
        sprintf(payload, "{\"message\":\"Hello %d\"}", poggy);

        client1.publish("esp32/hello", payload);
        Serial.print("\nMSG-1 SENT: ");
        Serial.print(payload);

        
        if(client2.publish("esp32/hi", "{\"message\":\"Hi\"}")){
            Serial.println("\nMSG-2 SENT: Hi");
        }
    }

    // HI every 5 sec (RISKY CLIENT)
    // if (millis() - lastHi > 5000) {
    //     lastHi = millis();

    //     if(client2.publish("esp32/hi", "{\"message\":\"Hi\"}")){
    //         Serial.println("\nMSG-2 SENT: Hi");
    //     }
    // }
}