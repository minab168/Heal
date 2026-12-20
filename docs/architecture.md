
# HEAL Architecture

HEAL is a fault-tolerant LoRa telemetry firmware for weather-balloon-style use, running on
ESP32-S3 with an SX1278 radio and a DHT11 sensor. This document describes the system's
structure, the reasoning behind it, and the invariants that hold across components.

Read `AGENTS.md` for project values and hard rules, and `CONTRIBUTING.md` for code style,
C++ gotchas, and build rules.

## System at a glance

- **Platform**: ESP32-S3, SX1278 LoRa radio, DHT11 sensor.
- **Runtime**: ESP-IDF v6.0.2 (FreeRTOS SMP), CMake components.
- **Foundation library**: Sure (header-only, `Contribs/Sure`, namespace `sure`).
- **Repo**: `github.com/minab168/Heal`.

## Task model

Four FreeRTOS tasks, each with a single clear responsibility:

| Task | Responsibility |
|------|----------------|
| **Supervisor** | Liveness detection, recovery policy lookup and execution, watchdog feeding. |
| **Core** | Application logic, fine-grained policy, state machine. The "brain". |
| **Communication** | The radio. Moves bytes, manages the link. No application logic. |
| **Sensors** | Acquires sensor data. No policy. |

Communication and Sensors talk **only to Core**, never to each other. Core is the hub.

Startup brings up Supervisor only. Supervisor then creates the other tasks. Currently
Supervisor runs in the IDF `main` task; this may change.

## Layering inside a component

Every component is structured in three layers, from outside in:

1. **Public / hardware-independent layer** — what the rest of the system sees.
2. **Device driver layer** — protocol logic for the peripheral, register-agnostic.
3. **`Platform`** — the only place that touches chip registers.

Register knowledge lives in the driver, not in `Platform`. `Platform` knows *how* to read
and write a register; the driver knows *which* register and *why*.

## Protocol layers

Two distinct layers, never mixed:

- **Link layer** (inside Communication): sequence numbers, ACK, retry, addressing, CRC.
  Treats the payload as opaque bytes.
- **Application layer** (inside Core only): command, data, config. Communication never
  parses this.

A link-layer ACK and an application-layer response are different things. The radio does
not wait for the application to respond before ACKing the link.

## Policy vs mechanism

- **Supervisor owns mechanism**: detect a fault, count it, look up an action in a constant
  table, execute the action. It stays dumb and small.
- **Fine-grained policy** lives in Core or in data tables.
- Tasks report **facts** ("SPI timed out"), never **demands** ("reset me").

This split keeps Supervisor auditable and Core testable.

## Repo layout

ESP-IDF components, one per folder, each with its own `CMakeLists.txt`:

```terminaloutput
App/
Communication/ # radio task + link layer
Source/
Interface/ # public headers
Core/ # brain: app logic, state machine
Source/
Interface/
Sensors/ # sensor acquisition task
Source/
Interface/
Supervisor/ # liveness + recovery + watchdog
Source/
Interface/
Contribs/
Sure/ # header-only foundation library (git submodule)
Drivers/ # device drivers (SX1278, DHT11, ...)
Platform/ # chip-register access, the only layer touching hardware
main/ # composition root
```

The folder name `Interface` means "public headers of the component". Never name a class
`...Interface`. Core-facing classes are `...Port`; task-side classes are `...Endpoint`.

## Composition root (`main`)

`main` is the composition root. It:

- fills the `constexpr` task table (priority, supervision parameters, context pointers),
- wires channels and contexts,
- reads each task's stack size only through that component's API/constants.

Tasks do not register themselves and cannot modify the task table.

## Task design

Task logic is an ordinary class with a `.cpp`, not a template. Stack and TCB are static,
defined inside the task's own component; their size lives only there.

`SupervisedTask` is a CRTP base (no virtual) that provides the shared loop:

```
init() then repeat { step(); heartbeat(); }
```


`static_assert` (inside a member function body, not the base class body) enforces that the
derived class provides `init` and `step`. A task's delay or blocking stays inside its own
`step()`; the base has no wait API. `step()` must return in bounded time, and per-cycle
state lives in members.

## Task context

`TaskInfo` carries an opaque `void* ctx`. Supervisor owns a `TaskRuntime`/`TaskCtx` per
task (status + the opaque data pointer) and passes `&m_runtime[i].ctx` as the FreeRTOS
task argument. Each task entry recovers its own typed context from `data`.

Channels are given from outside; each task builds its own port objects inside itself.

## Supervision model

- **Liveness** is a per-task heartbeat counter. Written only by that task, read only by
  Supervisor. Supervisor keeps its previous-value and miss counters in its own private
  `TaskRuntime`.
- Supervisor tolerates several missed periods before declaring failure.
- Supervisor creates all tasks and is the **only** component that will feed the watchdog
  (only when every task is healthy). Currently no watchdog is fed.
- Names: `HealthReporter` (task side), `HealthMonitor` (Supervisor side). Never name
  anything `kick` — that word is reserved for watchdog feeding.

## Channels

`CommChannel` owns a static queue and hands out lightweight `CommChannelSender` /
`CommChannelReceiver` views. Channels exist before any task that uses them is created.

Queues copy items. Send plain copyable data, never raw pointers to another task's stack.
Prefer one typed channel per purpose; avoid a giant message union. Semantics:

- **event** — every message matters,
- **state** — latest value only,
- **signal** — no data.

Pick the mechanism from the meaning.

## Error handling

- `Result<T, E>` for ports and `init()`.
- `ABORT` / `CHECK_ABORT` for invariants.
- `log_err_` for logging.
- Port methods are non-blocking (`try_send`, `try_receive`).
- Hollow/fake layers return explicit "not implemented" errors — never silently succeed.

## FreeRTOS invariants

- Every task blocks regularly. A busy loop above idle priority trips the IDF task watchdog
  (TWDT), which is separate from HEAL's Supervisor-fed watchdog.
- Task entry functions never return (or call `vTaskDelete(NULL)` explicitly).
- Static stack/TCB/queue storage must outlive the task, never move, and never be copied.
- A task argument and everything it points to must outlive the task.
- Create queues/channels before creating the tasks that use them.
- ISR pattern: the ISR only notifies the driver's own task (the radio task, never Core).
  Real work runs in that task. Enable the interrupt as the very last startup step.
- Shared status memory: one writer per field. Until the atomics design exists, route all
  access through `HealthReporter` / `HealthMonitor` and mark places with `// TODO(atomics)`.

## Open design questions

These are **not decided**. Do not assume an answer; raise them explicitly.

- Port style between Core and Communication: direct concrete class (current) vs
  concept/template.
- Channel wiring: current globals vs a static wiring table in `main`.
- `RadioFrame` fields and size (payload max is 255 bytes on SX127x; rssi/snr?);
  delivery-result events per message; message ids.
- Error encoding (last error vs cumulative counter); tolerance semantics (consecutive vs
  cumulative); policy for a task whose `init` fails.
- Where stack sizes come from (constants vs Kconfig vs a small `TaskStorage<N>` template);
  whether Supervisor stays a template.
- Watchdog implementation (IDF TWDT behind a `Watchdog` interface first; RTC WDT; external
  WDT).
- GPIO/interrupt path (IDF driver vs the user's own `MMIO`/`BitField`); task priorities
  relative to IDF system tasks; sensor-manager design.
- Atomics and memory-ordering design (deferred on purpose).
- Where the protocol codec lives (a separate pure component is the leading idea).
- gtest / host tests (skipped for now; verification is by build, warnings, and on-target
  behaviour).
- The set of tasks is fixed at runtime.
