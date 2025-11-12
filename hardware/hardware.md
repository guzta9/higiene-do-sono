# ⚙️ Documentação de Hardware

Este documento descreve os componentes, ligações e estrutura física utilizados no projeto **Higiene do Sono**.  
O objetivo é detalhar o hardware necessário para reproduzir o sistema em **simulação (Wokwi)** e também em **ambiente físico (ESP32 real)**.

---

## 🧩 Componentes Principais

| Componente | Função | Pino no ESP32 |
|-------------|--------|---------------|
| **LDR (Sensor de Luz)** | Mede a intensidade luminosa do ambiente | 34 |
| **Potenciômetro** *(substitui o sensor de som KY-038)* | Simula a medição do nível de ruído | 35 |
| **LED Vermelho** | Alerta visual quando o ambiente está claro ou barulhento | 26 |
| **Buzzer Piezoelétrico** | Alerta sonoro quando os níveis são altos | 27 |
| **Resistor 220 Ω** | Limita corrente do LED | Série com LED |
| **Protoboard** | Facilita conexões sem solda durante o protótipo | — |
| **ESP32 DevKit V1** | Microcontrolador responsável pela leitura e controle | — |

---

## 🧠 Observações sobre adaptações

Durante a simulação, foi necessário realizar pequenas adaptações em relação ao hardware real:

- 🔹 **Sensor de som (KY-038)**: não está disponível na biblioteca do Wokwi, por isso foi **substituído por um potenciômetro**, que permite simular variações de ruído ajustando manualmente o valor analógico lido pelo ESP32.

- 🔹 **Sensor de luz (LDR)**: o modelo disponível no Wokwi já **possui um resistor interno** no circuito.  
  Por isso, **não foi adicionado um resistor externo** como seria no circuito físico real.  
  Essa diferença não altera a lógica do código, apenas a leitura analógica simulada.

Essas modificações garantem que o comportamento da simulação seja **equivalente ao esperado em um protótipo físico**.

---

## 🔌 Ligações Elétricas

### 🔹 Sensor de Luz (LDR)
- **VCC** → 3.3 V  
- **GND** → GND  
- **A0** → GPIO 34  

### 🔹 Sensor de Som (Potenciômetro simulando KY-038)
- **VCC** → 3.3 V  
- **GND** → GND  
- **SIG** → GPIO 35  

### 🔹 LED Vermelho
- **Ânodo (+)** → GPIO 26  
- **Cátodo (–)** → **Resistor 220 Ω → GND**

### 🔹 Buzzer
- **Positivo (+)** → GPIO 27  
- **Negativo (–)** → GND  

---

## 🧠 Funcionamento Físico

O ESP32 realiza leituras periódicas dos sensores e compara com valores de referência definidos no código.  
Quando a **luminosidade** ou o **nível de ruído** ultrapassam o limite configurado:
- O **LED vermelho** é acionado (alerta visual);  
- O **buzzer** toca (alerta sonoro);  
- Os valores lidos são enviados via **MQTT** para o broker remoto.

---

## 🧰 Simulação e Protótipo

- A simulação foi criada no **Wokwi** e está disponível em [`/hardware/diagram.json`](diagram.json).  
- O diagrama elétrico foi montado no **Fritzing** e exportado como [`Diagrama_Fritzing.png`](../results/screenshots/Diagrama_Fritzing.png).  
- Caso o projeto seja reproduzido fisicamente, recomenda-se incluir resistores adequados para o LDR e o KY-038 real.

---

## 🖼️ Diagrama de Ligações

![Diagrama Fritzing](../results/screenshots/Diagrama_Fritzing.png)

---

## 🧩 Considerações Finais

O projeto pode ser reproduzido tanto virtualmente quanto fisicamente, usando os mesmos pinos e configurações.  
A estrutura é modular, permitindo substituir sensores por equivalentes (ex.: microfone analógico no lugar do potenciômetro).

---

📁 Arquivo relacionado: [`/protocols/mqtt.md`](../protocols/mqtt.md)
