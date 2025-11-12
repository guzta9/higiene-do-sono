# 💤 Higiene do Sono
Sistema de Monitoramento Ambiental (simulação Wokwi)

---

## 🧾 Descrição do Projeto
**Higiene do Sono** é um protótipo de sistema de monitoramento ambiental desenvolvido para a disciplina *Objetos Inteligentes Conectados*.  
O projeto utiliza um **ESP32 DevKit V1** para medir **luminosidade (LDR)** e **nível de ruído (potenciômetro simulando KY-038)**, enviando dados via **protocolo MQTT** para análise em tempo real.  

O sistema visa promover melhores condições para o sono, emitindo **alertas visuais e sonoros** quando o ambiente está muito iluminado ou barulhento — alinhado ao **ODS 3 (Saúde e Bem-Estar)** da ONU.

---

## 🧩 Estrutura do Repositório
```
Higiene-do-Sono/
├── README.md
├── LICENSE
├── src/
│   ├── sketch.ino
│   └── libraries.txt
├── hardware/
│   ├── diagram.json
│   └── hardware.md
├── protocols/
│   └── mqtt.md
└── results/
    ├── screenshots/
    └── data/
```

---

## ⚙️ Pré-requisitos
- **Arduino IDE** (>= 1.8.13)
- **Bibliotecas:**
  - PubSubClient
- **Conexão com broker MQTT:** `broker.hivemq.com` (porta 1883)
- **Simulador:** [Wokwi](https://wokwi.com/)
- **Broker MQTT online:** [HiveMQ Web Client](https://www.hivemq.com/demos/websocket-client/)

---

## 🚀 Instalação e Uso

1. Clone este repositório:
   ```bash
   git clone https://github.com/guzta9/higiene-do-sono.git
   cd higiene-do-sono
   ```
2. Abra `src/sketch.ino` na **Arduino IDE**.  
3. Instale as bibliotecas listadas em `libraries.txt`.  
4. Certifique-se de que o Wi-Fi esteja configurado como:
   ```cpp
   const char* ssid = "Wokwi-GUEST";
   const char* password = "";
   ```
5. Configure o broker MQTT no código:
   ```cpp
   const char* mqtt_server = "broker.hivemq.com";
   const int mqtt_port = 1883;
   ```
6. Carregue o código na simulação do **Wokwi**.  
7. Abra o **HiveMQ Web Client** e verifique as mensagens no tópico:
   ```
   sleep_monitor/sensors
   ```
8. Observe os alertas no LED e buzzer conforme os valores de luz e som.

---

## 📊 Resultados
Durante a simulação no **Wokwi**, o sistema publicou leituras contínuas no broker **HiveMQ**, com formato de mensagem:
```json
{"luz": 2100, "som": 1850}
```

Foram validados:
- Envio e recebimento de dados MQTT;
- Funcionamento dos alertas visuais e sonoros;
- Comportamento coerente do circuito simulado com base nos limites definidos.

---

## 📘 Resultados e Evidências
As capturas de tela do console MQTT, bem como o diagrama do circuito e o comportamento do sistema em simulação, estão disponíveis na pasta:
[`/results/screenshots/`](results/screenshots/)

Esses arquivos demonstram o funcionamento do sistema, incluindo a comunicação via MQTT e as reações do LED e buzzer conforme os níveis de luz e som.

---

## 🔧 Hardware Utilizado
- ESP32 DevKit V1  
- LDR (sensor de luz com resistor interno no modelo Wokwi)  
- Potenciômetro *(substituindo o sensor KY-038)*  
- LED Vermelho  
- Buzzer Piezoelétrico  
- Resistor 220 Ω  
- Protoboard  

> 💡 O sensor de som **KY-038** foi substituído por um **potenciômetro**, e o **LDR** da simulação já possui **resistor interno**.  
> Essas adaptações não afetam o funcionamento lógico do sistema.

---

## 📜 Licença
Este projeto está licenciado sob a **MIT License**.  
Consulte o arquivo [`LICENSE`](LICENSE) para mais detalhes.
