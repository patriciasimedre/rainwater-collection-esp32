#include <Arduino.h>
#include "DHT.h"
#include <OneWire.h>
#include <DallasTemperature.h>

// ===== PINI =====
#define DHTPIN 32
#define DHTTYPE DHT22
#define DS18B20_PIN 4
#define TRIG1 27
#define ECHO1 26
#define TRIG2 25
#define ECHO2 33
#define PIN_TURBIDITATE 34
#define PIN_TDS 35
#define RELEU_POMPA 5
#define RELEU_VALVA1 18
#define RELEU_VALVA2 19

// ===== NIVEL TINTA =====
#define NIVEL_TINTA 10.0  // cm de apa in galeata 1
#define INALTIME_GALEATA 32.5

// ===== SENZORI =====
DHT dht(DHTPIN, DHTTYPE);
OneWire oneWire(DS18B20_PIN);
DallasTemperature sensors(&oneWire);

// ===== STARI SISTEM =====
enum Stare { COLECTARE, FILTRARE, ANALIZA, STOCARE, EVACUARE };
Stare stare_curenta = COLECTARE;

// ===== FUNCTII MASURARE =====
float masoara_distanta(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  long durata = pulseIn(echo, HIGH);
  return durata / 58.0;
}

float nivel_apa(float distanta) {
  return INALTIME_GALEATA - distanta;
}

void setup() {
  Serial.begin(115200);

  // Senzori
  dht.begin();
  sensors.begin();

  // Pini ultrasonici
  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);
  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);

  // Relee - oprite initial
  pinMode(RELEU_POMPA, OUTPUT);
  pinMode(RELEU_VALVA1, OUTPUT);
  pinMode(RELEU_VALVA2, OUTPUT);
  digitalWrite(RELEU_POMPA, HIGH);
  digitalWrite(RELEU_VALVA1, HIGH);
  digitalWrite(RELEU_VALVA2, HIGH);

  Serial.println("=== SISTEM COLECTARE APA DE PLOAIE ===");
  Serial.println("Pornit!");
}

void loop() {
  // ===== CITIRE SENZORI =====
  // Temperatura si umiditate aer
  float temp_aer = dht.readTemperature();
  float umiditate = dht.readHumidity();

  // Temperatura apa
  sensors.requestTemperatures();
  float temp_apa = sensors.getTempCByIndex(0);

  // Nivel apa galeata 1
  float dist1 = masoara_distanta(TRIG1, ECHO1);
  float nivel1 = nivel_apa(dist1);

  // Nivel apa galeata 2
  float dist2 = masoara_distanta(TRIG2, ECHO2);
  float nivel2 = nivel_apa(dist2);

  // Calitate apa
  int raw_turbiditate = analogRead(PIN_TURBIDITATE);
  int raw_tds = analogRead(PIN_TDS);
  float ntu = map(raw_turbiditate, 0, 4095, 3000, 0);
  float ppm = map(raw_tds, 0, 4095, 0, 1000);

  // ===== AFISARE DATE =====
  Serial.println("-------------------");
  Serial.print("Stare: ");
  switch(stare_curenta) {
    case COLECTARE: Serial.println("COLECTARE"); break;
    case FILTRARE:  Serial.println("FILTRARE"); break;
    case ANALIZA:   Serial.println("ANALIZA"); break;
    case STOCARE:   Serial.println("STOCARE"); break;
    case EVACUARE:  Serial.println("EVACUARE"); break;
  }
  Serial.print("Temp aer: "); Serial.print(temp_aer); Serial.println(" C");
  Serial.print("Umiditate: "); Serial.print(umiditate); Serial.println(" %");
  Serial.print("Temp apa: "); Serial.print(temp_apa); Serial.println(" C");
  Serial.print("Nivel galeata 1: "); Serial.print(nivel1); Serial.println(" cm");
  Serial.print("Nivel galeata 2: "); Serial.print(nivel2); Serial.println(" cm");
  Serial.print("Turbiditate: "); Serial.print(ntu); Serial.println(" NTU");
  Serial.print("TDS: "); Serial.print(ppm); Serial.println(" ppm");

  // ===== LOGICA SISTEM =====
  switch(stare_curenta) {

    case COLECTARE:
      digitalWrite(RELEU_VALVA1, LOW);  // valva intrare deschisa
      digitalWrite(RELEU_POMPA, HIGH);  // pompa oprita
      digitalWrite(RELEU_VALVA2, HIGH); // valva evacuare inchisa
      if (nivel1 >= NIVEL_TINTA) {
        Serial.println(">> Nivel atins! Trecem la FILTRARE.");
        digitalWrite(RELEU_VALVA1, HIGH); // inchidem intrarea
        stare_curenta = FILTRARE;
      }
      break;

    case FILTRARE:
      digitalWrite(RELEU_POMPA, LOW);   // pompa pornita
      digitalWrite(RELEU_VALVA1, HIGH); // intrare inchisa
      digitalWrite(RELEU_VALVA2, HIGH); // evacuare inchisa
      if (nivel1 <= 1.0) {
        Serial.println(">> Galeata 1 goala! Trecem la ANALIZA.");
        digitalWrite(RELEU_POMPA, HIGH); // oprim pompa
        stare_curenta = ANALIZA;
      }
      break;

    case ANALIZA:
      digitalWrite(RELEU_POMPA, HIGH);
      digitalWrite(RELEU_VALVA1, HIGH);
      digitalWrite(RELEU_VALVA2, HIGH);
      Serial.println(">> Analizez calitatea apei...");
      if (ntu < 10 && ppm < 500 && temp_apa > 2 && temp_apa < 35) {
        Serial.println(">> Apa BUNA! Trecem la STOCARE.");
        stare_curenta = STOCARE;
      } else {
        Serial.println(">> Apa PROASTA! Trecem la EVACUARE.");
        stare_curenta = EVACUARE;
      }
      break;

    case STOCARE:
      digitalWrite(RELEU_VALVA2, HIGH); // evacuare inchisa
      Serial.println(">> Apa stocata. Asteptam ploaie noua.");
      delay(5000);
      stare_curenta = COLECTARE;
      break;

    case EVACUARE:
      digitalWrite(RELEU_VALVA2, LOW);  // evacuare deschisa
      Serial.println(">> Evacuare in curs...");
      if (nivel2 <= 1.0) {
        Serial.println(">> Evacuare completa! Reluam COLECTAREA.");
        digitalWrite(RELEU_VALVA2, HIGH);
        stare_curenta = COLECTARE;
      }
      break;
  }

  delay(2000);
}
