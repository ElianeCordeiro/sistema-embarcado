#include "DHT.h"

#define PINO_DHT 4
#define TIPO_DHT DHT22
#define PINO_RELE 14       
#define PINO_SENSOR_HALL 19 

const float TEMP_MAXIMA = 26.0;

unsigned long tempoUltimaLeituraDHT = 0;
const unsigned long INTERVALO_LEITURA_DHT = 5000;

unsigned long tempoUltimaChecagemMotor = 0;
const unsigned long INTERVALO_CHECAGEM_MOTOR = 3000;

volatile int contadorPulsos = 0;

DHT dht(PINO_DHT, TIPO_DHT);

volatile unsigned long ultimoTempoPulso = 0; 

void IRAM_ATTR registrarPulso(){
  unsigned long tempoAtual = millis();
  
  if (tempoAtual - ultimoTempoPulso > 50) { 
    contadorPulsos++;
    ultimoTempoPulso = tempoAtual;
  }
}

void setup(){
  Serial.begin(115200);

  pinMode(PINO_RELE, OUTPUT);
  digitalWrite(PINO_RELE, HIGH); 

  pinMode(PINO_SENSOR_HALL, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PINO_SENSOR_HALL), registrarPulso, FALLING);

  dht.begin();
  Serial.println("Sistema de climatização Aviária Iniciado.");
}

void loop(){
  // --- BLOCO 1: LEITURA DE TEMPERATURA E CONTROLE DO RELÉ ---
  if (millis() - tempoUltimaLeituraDHT >= INTERVALO_LEITURA_DHT) {
    tempoUltimaLeituraDHT = millis();

    float temperatura = dht.readTemperature();

    if (isnan(temperatura)) {
      Serial.println("Erro: Falha de leitura do sensor DHT22!");
    } else {
      Serial.print("Temperatura: ");
      Serial.print(temperatura);
      Serial.println(" C");

      if (temperatura > TEMP_MAXIMA) {
        if (digitalRead(PINO_RELE) == HIGH) { 
          Serial.println("--> Temperatura acima de 28C. LIGANDO ATUADOR.");
          digitalWrite(PINO_RELE, LOW);
        }
      } else {
        if (digitalRead(PINO_RELE) == LOW) { 
          Serial.println("--> Temperatura dentro do limiar. DESLIGANDO ATUADOR.");
          digitalWrite(PINO_RELE, HIGH); 
        }
      }
    }
  }

  // --- BLOCO 2: CHECAGEM DE SEGURANÇA DO MOTOR ---
  if (millis() - tempoUltimaChecagemMotor >= INTERVALO_CHECAGEM_MOTOR){
    tempoUltimaChecagemMotor = millis();

    noInterrupts();
    int pulsosLidos = contadorPulsos;
    contadorPulsos = 0;
    interrupts();

    bool releEstaLigado = (digitalRead(PINO_RELE) == HIGH); 

    if(releEstaLigado){
      if(pulsosLidos > 3){
        Serial.print("[ OK ] Motor funcionando. Pulsos detectados: ");
        Serial.println(pulsosLidos);
      } else {
        Serial.println("[ ALERTA CRÍTICO ] Falha mecânica! Motor não está girando!");
      }
    }
  }
}