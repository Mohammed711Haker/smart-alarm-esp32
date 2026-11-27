# Smart Alarm (ESP32 + DHT22)

A small IoT project: an ESP32 reads temperature and humidity from a DHT22 sensor and sounds a buzzer with a beeping tone when either value passes a threshold. Readings are printed to the serial monitor.

> **Status:** simple, working-logic prototype written for an IoT course. It has not been extended with networking, a display or data logging.

## How it works

1. Every sampling period the sensor is read (`DHTesp`).
2. If the read fails, an error is printed and the loop retries.
3. If **temperature > 32 °C** or **humidity > 70 %**, the buzzer plays a 1000 Hz tone for 0.5 s, then pauses for 0.5 s, so the alarm beeps.
4. Otherwise the buzzer stays off.

The thresholds are two constants at the top of `src/main.cpp` (`tempThreshold`, `humThreshold`).

## Hardware

| Part | Connection |
|---|---|
| ESP32 DevKit V1 (`esp32doit-devkit-v1`) | USB to the computer |
| DHT22 data pin | GPIO 4 |
| Buzzer (+) | GPIO 15 |
| DHT22 VCC / GND, buzzer GND | 3.3 V / GND |

Check your DHT22 module: bare sensors need a 10 kΩ pull-up between VCC and the data pin, while most breakout boards already include it.

## Build and upload

Requires [PlatformIO](https://platformio.org) (VS Code extension or CLI).

```bash
pio run              # build
pio run -t upload    # flash the board
pio device monitor -b 115200
```

The only library dependency, `beegee-tokyo/DHT sensor library for ESPx`, is declared in `platformio.ini` and is installed automatically.

## Example serial output

```
Humidity: 55.20% | Temp: 28.40°C
ALARM! High Temp/Humidity!
```

## Ideas for next steps

- Send readings to a dashboard over Wi-Fi (MQTT or HTTP)
- Add an LED or OLED display
- Make thresholds configurable without reflashing
