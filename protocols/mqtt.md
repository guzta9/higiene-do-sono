# 🌐 Comunicação MQTT

O sistema utiliza o protocolo **MQTT (Message Queuing Telemetry Transport)** para troca de mensagens entre o ESP32 e o broker na nuvem.

Durante os testes e simulação no **Wokwi**, foi utilizado o broker público **HiveMQ**, enquanto o broker **mqtt-dashboard.com** (porta 8884) foi usado para testes de conexão real com o ESP32 físico.

---

## ⚙️ Configuração na simulação Wokwi

- **Wi-Fi:** Wokwi-GUEST  
- **Broker:** broker.hivemq.com  
- **Porta:** 1883  
- **Client ID:** ESP32_HigieneSono  
- **Tópico de publicação:** sleep_monitor/sensors  
- **Tópico de comando:** sleep_monitor/commands  

---

## ⚙️ Configuração em ambiente real (opcional)

- **Broker:** mqtt-dashboard.com  
- **Porta:** 8884 (TLS)  
- **Client ID:** clientId-lfmFkCUwUl  
- **Tópico de publicação:** sleep_monitor/sensors  
- **Tópico de comando:** sleep_monitor/commands  

---

## 🧠 Funcionamento

1. O ESP32 conecta-se ao Wi-Fi.  
2. Conecta-se ao broker MQTT.  
3. Publica leituras dos sensores em `sleep_monitor/sensors`.  
4. Recebe comandos em `sleep_monitor/commands`.  
5. Liga/desliga LED e buzzer conforme os comandos.

---

## 📤 Exemplo de publicação
```json
{"luz": 1950, "som": 1800}
