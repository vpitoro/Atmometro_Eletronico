//////////////////////////////////////// CODIGO PARA ARDUINO
////////////////////////////////////////
#include <SoftwareSerial.h>  // Comunicação serial por software (permite
múltiplas portas seriais)
#include <OneWire.h>  // Comunicação 1-Wire, usada por sensores
DS18B20
#include <DallasTemperature.h>  // Biblioteca específica para sensores
DS18B20
#include <Wire.h>  // Comunicação I2C (não usada diretamente
aqui, mas pode estar prevista)
// Comunicação serial por software nos pinos 10 (RX) e 11 (TX)
SoftwareSerial loraSerial(10, 11); // Comunicação com o ESP32
#define ONE_WIRE_BUS 8             // Pino de dados dos sensores DS18B20
OneWire oneWire(ONE_WIRE_BUS);     // Cria objeto 1-Wire
DallasTemperature tempSensor(&oneWire);  // Inicializa sensor de temperatura com o
barramento 1 - Wire
// Pinos para sensores de umidade do solo (AMM1 e AMM2)
#define Sensor1a A1  // AMM1
#define Sensor1b A2  // AMM2
  // Variáveis para armazenar dados lidos dos sensores
  float ss1;
float ss2;
float tmp1;
float tmp2;
float tmp3;
float tmp4;
// Pinos dos sensores de solo
const int soilSensor1a = A1;
const int soilSensor1b = A2;
// Variáveis auxiliares para média das leituras
const int numReadings = 100;  // Número de leituras para média
int sensorValue1a = 0;
long totalSensorValue1a = 0;
int sensorValue1b = 0;
long totalSensorValue1b = 0;
// Valores de calibração do sensor de solo
const int atm1_empty = 496;  // Valor do sensor quando o solo está seco
const int atm1_full = 210;   // Valor do sensor quando o solo está úmido
// LEDs indicativos de nível de umidade
const int leds[] = { 2, 3, 4, 5, 6, 7 };  // Pinos conectados aos LEDs
const int numLeds = 6;                    // Número de LEDs
int atm1_percent = 0;                     // Porcentagem de umidade do solo (AMM1)
void setup() {
  analogReference(EXTERNAL);  // Usa referência de tensão externa para leituraanalógica (precisa de tensão em AREF)
  Serial.begin(9600);         // Inicia monitor serial
  loraSerial.begin(9600);     // Inicia comunicação com o ESP32 (LoRa ou outra
aplicação serial)
tempSensor.begin(); // Inicializa os sensores de temperatura DS18B20
// Define os pinos dos sensores como entrada
pinMode(soilSensor1a, INPUT);
pinMode(soilSensor1b, INPUT);
// Define os pinos dos LEDs como saída
for (int i = 0; i < numLeds; i++) {
  pinMode(leds[i], OUTPUT);
}
loraSerial.println();  // Envia uma quebra de linha ao iniciar (pode ser
para sincronização)
}
void loop() {
  Serial.println("LOOP");  // Indicação visual no monitor serial
  // Leitura do sensor AMM1 (sensor de umidade 1a)
  for (int i = 0; i < numReadings; i++) {
    sensorValue1a = analogRead(soilSensor1a);  // Leitura analógica
    totalSensorValue1a += sensorValue1a;       // Soma total para média
    delay(50);                                 // Pequeno atraso entre
    leituras
  }
  int ss1 = totalSensorValue1a / numReadings;  // Cálculo da média
  totalSensorValue1a = 0;                      // Zera soma acumulada
  delay(50);
  // Converte a leitura do sensor em porcentagem de umidade
  atm1_percent = constrain(map(ss1, atm1_empty, atm1_full, 0, 100), 0, 100);
  // Leitura do sensor AMM2 (sensor de umidade 1b)
  for (int i = 0; i < numReadings; i++) {
    sensorValue1b = analogRead(soilSensor1b);  // Leitura analógica
    totalSensorValue1b += sensorValue1b;       // Soma total para média
    delay(50);
  }
  int ss2 = totalSensorValue1b / numReadings;  // Cálculo da média
  totalSensorValue1b = 0;                      // Zera soma acumulada
  delay(50);
  // Solicita leitura das temperaturas dos sensores DS18B20
  tempSensor.requestTemperatures();
  float tmp1 = tempSensor.getTempCByIndex(0);  // Temperatura do sensor 1 (AMM1)
  float tmp2 = tempSensor.getTempCByIndex(1);  // Temperatura do sensor 2 (AMM2)
  float tmp3 = tempSensor.getTempCByIndex(2);  // Temperatura do sensor 3 (AMM3)
  float tmp4 = tempSensor.getTempCByIndex(3);  // Temperatura do sensor 4 (AMM4)delay(1000); // Aguarda estabilização
  // Monta e envia a string de dados para o ESP32
  // Formato esperado: "sen [senha] senf S1 [valor] S1F ... fim*"
  loraSerial.println(" sen 20242 senf S1 " + String(ss1) + " S1F S2 " + String(ss2) + " S2F T1 " + String(tmp1) + " T1F T2 " + String(tmp2) + " T2F T3 "
                     + String(tmp3) + " T3F T4 " + String(tmp4) + " T4F fim*");
  // Atualiza os LEDs com base na umidade do solo (AMM1)
  for (int i = 0; i < numLeds; i++) {
    int threshold = (i + 1) * (100 / numLeds);  // Calcula o limite para acender
    cada LED if (atm1_percent >= threshold) {
      digitalWrite(leds[i], HIGH);  // Acende o LED se a umidade for suficiente
    }
    else {
      digitalWrite(leds[i], LOW);  // Apaga o LED se estiver abaixo do limite
    }
  }
  // Exibe os dados no monitor serial para depuração
  Serial.print(ss1);
  Serial.print(", ");
  Serial.print(ss2);
  Serial.print(", ");
  Serial.print(tmp1);
  Serial.print(", ");
  Serial.print(tmp2);
  Serial.print(", ");
  Serial.print(tmp3);
  Serial.print(", ");
  Serial.println(tmp4);
  delay(100000);  // Aguarda ~100 segundos antes de nova leitura
}
