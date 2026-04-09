# Sistem de Colectare a Apei de Ploaie - ESP32

Proiect de simulare în [Wokwi](https://wokwi.com) pentru un sistem automat de colectare, filtrare, analiză și stocare a apei de ploaie, controlat de un microcontroler ESP32.

## Descriere

Sistemul gestionează automat ciclul de viață al apei de ploaie colectate prin cinci stări:

1. **COLECTARE** – valva de intrare deschisă, apa se acumulează în găleata 1 până la nivelul țintă.
2. **FILTRARE** – pompa transferă apa din găleata 1 prin filtru spre găleata 2.
3. **ANALIZA** – senzorii verifică turbiditatea, TDS și temperatura apei.
4. **STOCARE** – dacă apa îndeplinește criteriile de calitate, este reținută.
5. **EVACUARE** – dacă apa nu trece testele, este evacuată.

## Hardware

- **Microcontroler**: ESP32 DevKit C v4
- **Senzori**:
  - DHT22 – temperatură și umiditate aer (pin 32)
  - DS18B20 – temperatură apă (pin 4)
  - 2× HC-SR04 – nivel apă în găleți (pini 27/26 și 25/33)
  - Potențiometru (simulează turbiditate) – pin 34
  - Potențiometru (simulează TDS) – pin 35
- **Actuatori**: 3 module releu pentru pompă (pin 5), valvă intrare (pin 18), valvă evacuare (pin 19)

## Praguri de calitate a apei

- Turbiditate < 10 NTU
- TDS < 500 ppm
- Temperatură apă între 2 °C și 35 °C

## Structura proiectului

```
.
├── src/main.cpp        # Codul principal Arduino/ESP32
├── diagram.json        # Schema circuitului Wokwi
├── platformio.ini      # Configurare PlatformIO
├── wokwi.toml          # Configurare simulator Wokwi
└── libraries.txt       # Librării utilizate
```

## Build & Run

### PlatformIO

```bash
pio run                 # compilează
pio run -t upload       # încarcă pe placă
pio device monitor      # monitor serial
```

### Wokwi

Deschide proiectul în [Wokwi](https://wokwi.com) sau folosește extensia Wokwi pentru VS Code pentru a rula simularea pe baza fișierelor `diagram.json` și `wokwi.toml`.

## Librării

- [DHT sensor library](https://github.com/adafruit/DHT-sensor-library) (Adafruit)
- [Adafruit Unified Sensor](https://github.com/adafruit/Adafruit_Sensor)
- [OneWire](https://github.com/PaulStoffregen/OneWire)
- [DallasTemperature](https://github.com/milesburton/Arduino-Temperature-Control-Library)

## Autor

Patricia Simedre
