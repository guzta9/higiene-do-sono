#include <WiFi.h>
#include <PubSubClient.h>

const int PIN_LDR = 34;
const int PIN_MIC = 35;
const int PIN_LED = 26;
const int PIN_BUZZER = 27;

const int LDR_THRESHOLD = 2000;
const int MIC_THRESHOLD = 1800;

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* mqtt_client_id = "ESP32_HigieneSono";
const char* mqtt_topic_pub = "sleep_monitor/sensors";
const char* mqtt_topic_sub = "sleep_monitor/commands";

WiFiClient espClient;
PubSubClient client(espClient);

bool manualLed = false;
bool manualBuzzer = false;
bool ledManualState = false;
bool buzzerManualState = false;

void setup_wifi() {
    WiFi.begin(ssid, password);
    Serial.print("Conectando ao WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWiFi conectado!");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
}

void reconnect() {
    while (!client.connected()) {
        Serial.print("Conectando ao HiveMQ...");
        if (client.connect(mqtt_client_id)) {
            Serial.println("Conectado!");
            client.subscribe(mqtt_topic_sub);
        } else {
            Serial.printf("Falha (rc=%d), tentando em 5s...\n", client.state());
            delay(5000);
        }
    }
}

void callback(char* topic, byte* message, unsigned int length) {
    String msg;
    for (int i = 0; i < length; i++)
        msg += (char)message[i];

    Serial.printf("[%lu ms] Mensagem recebida -> Tópico: %s | Conteúdo: %s\n", millis(), topic, msg.c_str());

    if (msg == "led_on") {
        digitalWrite(PIN_LED, HIGH);
        manualLed = true;
        ledManualState = true;
    } else if (msg == "led_off") {
        digitalWrite(PIN_LED, LOW);
        manualLed = true;
        ledManualState = false;
    } else if (msg == "buzzer_on") {
        digitalWrite(PIN_BUZZER, HIGH);
        manualBuzzer = true;
        buzzerManualState = true;
    } else if (msg == "buzzer_off") {
        digitalWrite(PIN_BUZZER, LOW);
        manualBuzzer = true;
        buzzerManualState = false;
    }
}

void setup() {
    Serial.begin(115200);
    pinMode(PIN_LED, OUTPUT);
    pinMode(PIN_BUZZER, OUTPUT);
    analogReadResolution(12);

    setup_wifi();

    client.setServer(mqtt_server, mqtt_port);
    client.setCallback(callback);
}

void loop() {
    if (!client.connected()) reconnect();
    client.loop();

    int ldrValue = analogRead(PIN_LDR);
    int micValue = analogRead(PIN_MIC);

    bool luzAlta = ldrValue > LDR_THRESHOLD;
    bool somAlto = micValue > MIC_THRESHOLD;

    if (!manualLed)
        digitalWrite(PIN_LED, luzAlta ? HIGH : LOW);
    else
        digitalWrite(PIN_LED, ledManualState ? HIGH : LOW);

    if (!manualBuzzer)
        digitalWrite(PIN_BUZZER, somAlto ? HIGH : LOW);
    else
        digitalWrite(PIN_BUZZER, buzzerManualState ? HIGH : LOW);

    String payload = "{\"luz\":" + String(ldrValue) + ",\"som\":" + String(micValue) + "}";
    client.publish(mqtt_topic_pub, payload.c_str());

    Serial.printf("[%lu ms] Luz: %d [%s] | Som: %d [%s] | MQTT: %s\n",
                  millis(),
                  ldrValue,
                  digitalRead(PIN_LED) ? "LED ACESO" : "LED APAGADO",
                  micValue,
                  digitalRead(PIN_BUZZER) ? "BUZZER LIGADO" : "BUZZER DESLIGADO",
                  payload.c_str());

    delay(2000);
}
