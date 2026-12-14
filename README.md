# TROPICHILIBOT

A three-ESP32 agrobot and smart greenhouse system for monitoring soil moisture and air temperature in curly chili cultivation in a hot tropical region.

Developed by **Tim ROMAP (Robotic of MAN 4 Tasikmalaya)**, Eka Rahmawati and Dira Manik Waringin, 2025. Mentored and system-architected by **Kevin Alfiqih**.

Case study: Cikalong, Tasikmalaya, Indonesia, a lowland tropical area with an average temperature around 28 C, above the 24 to 27 C range where curly chili grows best.

![TROPICHILIBOT smart greenhouse prototype with the mecanum agrobot inside](docs/images/tropichilibot-greenhouse.jpg)

![Mecanum agrobot with collecting unit and LiPo battery](docs/images/tropichilibot-agrobot.jpg)

![Executor electronics with solar charge controller, relay module, and pump](docs/images/tropichilibot-executor.jpg)

## Problem

Curly chili is a staple ingredient in Indonesia, but hot lowland areas such as Cikalong are not ideal for growing it. Excess heat increases water evaporation and causes flowers and fruit to drop. Soil moisture below about 50 percent stresses the plant, while above about 80 percent the roots lose oxygen and become vulnerable to root rot. Manual checking is slow and gives no real-time picture, so irrigation and cooling decisions come late.

## System overview

TROPICHILIBOT splits sensing, mobility, and actuation across three ESP32 units instead of installing many fixed sensors.

| Unit | Role | Link |
| --- | --- | --- |
| ESP32-1, Controlling Unit | Drives the 4WD mecanum agrobot and the linear servo that lowers the soil probe | Bluetooth to Android app |
| ESP32-2, Collecting Unit | Reads DHT11 air temperature and humidity plus the soil moisture probe, publishes readings | MQTT to Adafruit IO dashboard |
| ESP32-3, Executor Unit | Switches the drip irrigation pump and ventilation blower through a relay module | MQTT feeds from Adafruit IO |

The operator watches live data on the dashboard and decides when to irrigate or cool. The executor does not automate that decision. This is a deliberate human-in-the-loop design: one mobile sensor set covers many sampling points, and a person stays responsible for watering and cooling actions.

## Agrobot

- 4 mecanum wheels, about 60 mm diameter, omnidirectional movement in the narrow greenhouse aisle
- 4 DC gear motors with an ESP32 motor shield, L293D class driver
- Aluminium chassis, footprint about 25 x 14 cm
- DHT11 for air temperature and relative humidity
- Soil moisture probe lowered and lifted by a linear servo, about 30 to 50 mm travel, so one probe samples multiple points instead of sitting buried at one spot
- LiPo 3S 11.1 V 2200 mAh main battery, separate smaller packs for servo and logic, buck converter for 5 V rails

## Smart greenhouse

- Miniature prototype, 58 x 55 x 48 cm, dome roof for rain runoff and air circulation
- Transparent UV plastic cover on a light frame
- One planting bed, 58 x 23 cm, beside a 31 cm agrobot lane
- Solar panel with charge controller and 12 V 7 Ah battery
- DC blower for cooling, mini DC pump for drip irrigation, 4-channel relay module
- ESP32 executor connected over WiFi

## Repository layout

```text
firmware/
  controlling-unit/   ESP32-1, mecanum drive and probe servo, Bluetooth control
  collecting-unit/    ESP32-2, DHT11 and soil moisture, MQTT publishing
  executor-unit/      ESP32-3, relay control for pump and blower, MQTT subscribing
docs/                 paper and diagrams
```

All three sketches are included. WiFi and Adafruit IO credentials are replaced by placeholders.

## Firmware details verified from source

Controlling unit, `firmware/controlling-unit/controlling-unit.ino`:

- Bluetooth Classic serial, device name `MECA`, single-byte commands from the Android controller
- Four mecanum motors, each one PWM pin at 12 kHz 8-bit plus one direction pin: M1 GPIO12/14, M2 GPIO13/15, M3 GPIO16/18, M4 GPIO17/19
- Movement commands cover forward, reverse, strafe left and right, rotate left and right, and four diagonals, plus stop
- Probe servo on GPIO4, smooth stepped motion between 90 degrees, probe down, and 115 degrees, probe up
- Motors always run at full PWM duty 255, there is no speed control or ramping yet
- No Bluetooth disconnect failsafe yet. If the link drops while moving, the last motor state continues until a stop command or power cut


Collecting unit, `firmware/collecting-unit/collecting-unit.ino`:

- DHT11 data on GPIO4, soil moisture analog input on GPIO32, ADC1 so it stays usable while WiFi is active
- Publishes every 30 seconds to Adafruit IO feeds `Temperature`, `Humidity`, `Soil Moisture`, and a combined text feed `Sensor` with an NTP timestamp in Western Indonesia Time
- Soil percentage is a direct `map()` of the full ADC range, 4095 dry to 0 wet. There is no per-soil calibration or clamping yet, so treat the percentage as relative until calibrated
- Uses plain MQTT on port 1883. If MQTT connection fails after retries, the sketch halts and needs a reset

Executor unit, `firmware/executor-unit/executor-unit.ino`:

- Subscribes to Adafruit IO feeds `DC Fan 1`, `DC Fan 2`, `DC Fan 3`, and `Water Pump`, switching on the exact string `ON`
- Active-low relay outputs: fan 1 GPIO26, fan 2 GPIO27, fan 3 GPIO25, pump GPIO33. All relays start off at boot
- No pump runtime limit or offline failsafe yet. If the dashboard or network drops while the pump is on, the pump stays on until a new command arrives

## Honest limitations

- Irrigation and cooling are operator-triggered, not closed-loop automatic control.
- DHT11 accuracy is limited, and soil moisture readings need per-soil calibration before the percentages mean much.
- Mecanum wheels are designed for flat floors. Loose or wet soil inside a real greenhouse is a traction risk that the miniature prototype does not fully prove.
- The business plan in the paper scales from this miniature to a 150 square meter greenhouse with about 500 plants. Yield and profit figures there are projections, not measured harvest data.
- Probe insertion force, sensor corrosion over time, and power budget under continuous solar operation still need long-duration testing.

## Roadmap

- Add photos and schematic diagrams from the paper
- Soil moisture calibration procedure with dry and wet reference points
- Optional closed-loop mode with safety limits on pump runtime
- Field trial at larger scale before any commercial claim

## Credits

Tim ROMAP, MAN 4 Tasikmalaya: Eka Rahmawati (team lead) and Dira Manik Waringin. Mentor and system architect: Kevin Alfiqih. Original paper: TROPICHILIBOT sebagai Sistem Manager Kendali Suhu dan Kelembaban Tanah pada Budidaya Cabai Keriting di Daerah Tropis, 2025.
