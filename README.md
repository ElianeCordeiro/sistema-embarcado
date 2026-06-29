# 🐔 Automação de Climatização para Granja de Aves

Este projeto foi desenvolvido para a disciplina de Sistemas Embarcados e consiste em um protótipo inteligente para controle de ambiência em granjas. O sistema utiliza um ESP32 para monitorar a temperatura do local e acionar a ventilação automaticamente, além de contar com um sistema de supervisão em malha fechada para detectar falhas mecânicas no motor.

## ⚙️ Funcionalidades

* **Monitoramento Térmico:** Leitura contínua da temperatura ambiente.
* **Controle de Atuadores:** Acionamento automático de um exaustor/ventoinha (24V) quando a temperatura ultrapassa o limiar configurado (26°C).
* **Supervisão Mecânica (Feedback):** Monitoramento da rotação da ventoinha através de um Sensor Hall, emitindo alertas críticos caso o sistema mande o motor ligar, mas ele não gire (motor travado ou queimado).
* **Rotina Não-Bloqueante:** Uso de interrupções de hardware (`attachInterrupt`) e temporizadores (`millis()`) para garantir que o sistema não trave durante as execuções.
* **Filtro Anti-Ruído (Debounce):** Implementação via software para ignorar falsas leituras de interrupção magnética.

## 🛠️ Hardware Utilizado (Protótipo)

* Placa de Desenvolvimento **ESP32**
* Sensor de Temperatura e Umidade **DHT22**
* **Módulo Relé** de 1 canal (Lógica *Active-Low*)
* **Sensor Hall** Magnético (ex: A3144) com ímã de neodímio/geladeira para teste
* **Ventoinha 24V** com fonte de alimentação externa isolada

### Mapeamento de Pinos (ESP32)

| Componente | GPIO (Pino) | Observação |
| :--- | :--- | :--- |
| Sensor DHT22 | `4` | Alimentação em 3.3V |
| Módulo Relé | `14` | Configurado como Active-Low (`LOW` liga) |
| Sensor Hall | `19` | Usa interrupção e `INPUT_PULLUP` interno |

## 💻 Como Executar o Projeto

1. **Pré-requisitos:** * Tenha a [Arduino IDE](https://www.arduino.cc/en/software) instalada.
   * Adicione o pacote de placas do **ESP32** na IDE.
2. **Bibliotecas Necessárias:**
   * Vá em *Gerenciador de Bibliotecas* e instale a **DHT sensor library** (da Adafruit) e a dependência **Adafruit Unified Sensor**.
3. **Upload:**
   * Abra o arquivo principal do código (`.ino`).
   * Conecte o ESP32 via USB.
   * Selecione a placa correta e a porta COM.
   * Clique em **Carregar** (Upload).
4. **Testes:**
   * Abra o **Monitor Serial** configurado em `115200 baud`.
   * Acompanhe as leituras de temperatura e o status mecânico do motor.

## ⚠️ Notas de Engenharia
* **Cuidado com a Flash:** Evite usar pinos de *Strapping* (como o GPIO 12) para o relé, pois isso impede o upload do código.
* **Interferência (EMI):**  Para estabilidade, mantenha a fonte de 24V fisicamente distante dos jumpers de controle do ESP32.

---
*Desenvolvido como projeto acadêmico de Sistemas Embarcados.*
