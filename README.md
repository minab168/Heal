# HEAL

HEAL is fault-tolerant LoRa telemetry firmware for weather-balloon-style applications. The target hardware is an ESP32-S3, an SX1278 radio, and a DHT11 sensor. The project is under development and is currently a software skeleton; it is not ready for flight or operational use.

## Target architecture

The system is designed for ESP-IDF and FreeRTOS, with these main responsibilities:

- **Supervisor:** creates and monitors tasks and executes recovery mechanisms.
- **Core:** contains application logic and high-level decisions.
- **Communication:** moves data and manages the radio link layer.
- **Sensors:** acquires sensor data.

Tasks communicate through statically allocated, typed channels. Device drivers own device-protocol logic, while `Platform` is the only layer that accesses chip registers. See [`docs/architecture.md`](docs/architecture.md) for architecture details and open design questions.

## Current status

The current implementation does not yet fulfill the complete target architecture:

- The task table composed in `main` currently includes only `Core` and `Communication`; the sensor task is not active there yet.
- The current communication path passes a test frame through a channel; operational SX1278 and DHT11 drivers are not present in this repository.
- The Supervisor implementation is still developing and does not feed the hardware watchdog.
- A successful build alone does not demonstrate hardware functionality or flight readiness.

## Repository layout

- `App/` — application tasks, channels, and interfaces.
- `Common/` — shared types and components.
- `Contribs/Sure/` — the header-only foundation library, included as a Git submodule.
- `Drivers/` — device-driver components.
- `Platform/` — hardware-access layer.
- `main/` — application composition and startup.
- `docs/architecture.md` — architecture documentation.
- `CONTRIBUTING.md` — development and build rules.

## Requirements and build

The project is configured for Linux, ESP-IDF, and CMake. The documented target version is ESP-IDF v6.0.2. After installing ESP-IDF and activating its environment, run these commands from the repository root:

```sh
git submodule update --init --recursive
. "$IDF_PATH/export.sh"
idf.py build
```

> **Note:** The checked-in `sdkconfig` was generated with ESP-IDF v5.5.0, while the documented target is v6.0.2. Before relying on a build, check compatibility and whether the configuration needs to be regenerated for the installed version.

## Contributing

Before making non-trivial changes, read `AGENTS.md`, [`CONTRIBUTING.md`](CONTRIBUTING.md), and [`docs/architecture.md`](docs/architecture.md). The project's build criterion is `idf.py build` with no new warnings; clearly report any checks that were not run.