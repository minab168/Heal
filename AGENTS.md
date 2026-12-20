# AGENT Instructions

Fault-tolerant LoRa telemetry firmware (weather-balloon-style) on ESP32-S3 + SX1278 + DHT11.
Foundation: **Sure** — header-only C++ framework (`Contribs/Sure`, namespace `sure`), platform/chip-level infra only; project logic never lives there.
Stack: ESP-IDF v6.0.2 (FreeRTOS SMP), CMake components, Linux.
Repo: `github.com/minab168/Heal`.

## Values
- **Reliability over features.** Fault tolerance is the point.
- **Zero-cost abstractions.** Every capability is opt-in, never opt-out.
- **No heap, no exceptions, no RTTI, no hidden allocation.** All FreeRTOS objects (tasks, queues, ...) created statically.
- **No runtime polymorphism by default.** Avoid `virtual`; use it only when genuinely the better choice — and say why.
- **Compile-time over runtime.** Prefer `static_assert`, `sizeof`-derived sizes, and type-level enforcement. Longer compile is acceptable.
- **Don't build it until needed** — but leave the seam open for the axes of change (new task, message, channel, task inputs, supervision params), not for guessed features.
- **Single source of truth.** Derive sizes and counts from one definition.
- **Transparency.** Explain mechanisms, not recipes.
- **Walking skeleton first.** Build the full pipeline with fakes, fill hardware layers later. Hollow shells return explicit "not implemented" errors — never silently succeed.

## Hard rules
- No `new`/`delete`/`malloc`, no dynamic FreeRTOS creation, no std containers, no exceptions, no RTTI.
- No blocking forever: every wait has a timeout.
- ISRs only signal a task (`...FromISR`); no work in ISR beyond that.
- Tasks never feed the hardware watchdog and never decide system-level recovery policy.
- No ad-hoc atomics. Shared-status access goes through the health-reporting layer only.
- Policy vs mechanism: supervisors detect and execute; policy lives in Core or in data tables. Tasks report facts, never demands.
- Layering per component: hardware-independent → device driver → `Platform` (only place touching chip registers). Register knowledge lives in the driver, not `Platform`.

## Contribution rules
- Propose a short plan for non-trivial work before coding. Keep diffs small and scoped.
- Don't silently change architecture or rename things. Separate facts, decisions, suggestions, and assumptions.
- State plainly what you did not compile, run, or verify. Never invent APIs — check ESP-IDF v6.0.2 headers.
- Build must pass `idf.py build` with no new warnings; clang-tidy stays clean.
- Add compile-time checks for every size, count, or wiring invariant.

## Further reading
- `CONTRIBUTING.md` — C++ gotchas, FreeRTOS/ESP-IDF rules, CMake rules, naming, and definition of done. **Mandatory, not advisory.**
- `docs/architecture.md` — task model, layering, protocol layers, supervision, channels, and open design questions. Read before touching any component.