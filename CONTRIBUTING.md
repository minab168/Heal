
# Contributing to HEAL

HEAL is a fault-tolerant LoRa telemetry firmware. Reliability and fault tolerance matter
more than features — read `AGENTS.md` first for the project's values and hard rules.

## Before you start
- Open an issue or discussion before any non-trivial change. Small fixes can go straight to a PR.
- Propose a short plan before coding. Keep diffs small and scoped.
- Don't silently change architecture or rename things. Separate facts, decisions, suggestions,
  and assumptions in your PR description.

## Environment
- ESP-IDF v6.0.2 (FreeRTOS SMP build), CMake components, Linux.
- Foundation library **Sure** is a git submodule: `git submodule update --init --recursive`.
- Sure is header-only (`.hpp` + `.inl`, namespace `sure`). Only platform/chip-level infra
  belongs there; project logic never does.

## Build & verify
- `idf.py build` must pass with no new warnings.
- clang-tidy must stay clean.
- After editing CMake files, reload/reconfigure the project.
- Host/gtest is not set up yet. Verification is by build, warnings, and on-target behaviour.
- State plainly in your PR what you did **not** compile, run, or verify. Never invent APIs —
  check ESP-IDF v6.0.2 headers before relying on them.

## Code style
- Follow the surrounding file.
- Code and identifiers are English. Comments may be Persian.
- Sure-style: `let`/`mut`, `Void`, `Size`, `U8`, `U32`, `noexcept`. Private members appear
  as both `_name` and `m_name` — match the file you are editing.
- Prefer Sure types (`Option`, `Result`, `Array`, `BitField`, `MMIO`) over std equivalents.
- Names are semantic and role-based (`Port`, `Endpoint`, `Reporter`, `Monitor`, `Channel`),
  not generic (`Manager`, `Helper`). Never name a class `...Interface`.
- Public headers stay free of FreeRTOS includes where a port or channel type can hide them.

## C++ rules and known gotchas
- `static_assert` on a derived class's requirements goes inside a member function body
  (e.g. `run()`) or after the derived class is complete — never in the CRTP base's class
  body (the derived type is incomplete there). Concept checks run from outside the class,
  so required members must be public.
- Initialize arrays of handles/pointers with `{}` explicitly; don't rely on default initializers.
- `!x == y` parses as `(!x) == y`; write `x != y`.
- Bitfields: no non-const references; neighbouring bitfields share a byte, so writes are
  read-modify-write.
- `constexpr` data is not guaranteed to land in `.rodata`; check the map file when it matters.
  A namespace-scope `const` has internal linkage unless declared `extern`.
- `continue`/`break` inside a `do { } while (0)` macro bind to the fake loop
  (clang-tidy `bugprone-terminating-continue`). Use the `if (cond) {} else continue` form,
  or a function plus `return`.
- A virtual destructor drags in `operator delete`, which breaks the no-heap link trick.
  Use a protected non-virtual destructor.
- Do not rely on a task handle being the TCB address; keep the handle explicitly.
- Template member definitions must be visible where the template is instantiated (header
  or `.inl`) or explicitly instantiated. Odd link errors: check `nm -C`, then try
  `idf.py fullclean`.

## FreeRTOS / ESP-IDF
- Every task blocks regularly; a busy loop above idle priority trips the IDF task watchdog
  (TWDT), which is separate from HEAL's Supervisor-fed watchdog.
- Task entry functions never return (or call `vTaskDelete(NULL)` explicitly).
- Static stack/TCB/queue storage must outlive the task, never move, and never be copied.
- A task argument and everything it points to must outlive the task.
- Queues copy items; send plain copyable data, never raw pointers to another task's stack.
- One typed channel per purpose; avoid a giant message union. Semantics: **event** (every
  message matters), **state** (latest value only), **signal** (no data) — pick the mechanism
  from the meaning.
- Create queues/channels before creating the tasks that use them; check handles in debug.
- ISR pattern: the ISR only notifies the driver's own task (radio task, never Core); real
  work (SPI, clearing chip flags, delivering a packet) runs in that task. Enable the
  interrupt as the very last startup step.
- Shared status memory: one writer per field. Until the atomics design exists, route all
  access through `HealthReporter`/`HealthMonitor` and mark places with `// TODO(atomics)`.

## CMake / build system
- One ESP-IDF component per folder with its own `CMakeLists.txt` calling `idf_component_register`.
- Source files are `.cpp`; `SRC_DIRS` does not pick up `.cc` and is not recursive. Prefer
  explicit `SRCS`.
- Public-header dependencies go in `REQUIRES`; private ones in `PRIV_REQUIRES`. A header-only
  component needs all its dependencies in `REQUIRES`.
- If a directory in `EXTRA_COMPONENT_DIRS` itself has a `CMakeLists.txt`, it is treated as
  one component and its subfolders are not scanned. List each component directory explicitly.
- CLion shows headers of source-less components as "no context"; a tiny `.cpp` that includes
  the header fixes that.

## Definition of done
- `idf.py build` passes with no new warnings; clang-tidy stays clean.
- Compile-time checks added for every size, count, or wiring invariant.
- Hollow/fake layers return explicit errors, never pretend to work.
- Any assumption that could not be verified (hardware, timing, IDF behaviour) is listed in
  the PR description.