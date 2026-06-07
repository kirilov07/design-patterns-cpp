<div align="center">

# Design Patterns in C++

### Classic patterns applied to embedded systems and hardware control

![C++](https://img.shields.io/badge/c++-%2300599C.svg?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Arduino](https://img.shields.io/badge/-Arduino-00979D?style=for-the-badge&logo=Arduino&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-blue?style=flat-square)

</div>

Each pattern is a single-header implementation with a real embedded use case. Drop any header into an Arduino sketch or C++ project and use it immediately.

---

## Patterns

| # | Pattern | File | Use Case |
|---|---------|------|----------|
| 01 | **State Machine** | [`01-state-machine/state_machine.h`](./01-state-machine/state_machine.h) | Device modes, protocol parser, vending machine |
| 02 | **Observer** | [`02-observer/observer.h`](./02-observer/observer.h) | Sensor readings → logger + display + alarm |
| 03 | **Command** | [`03-command/command.h`](./03-command/command.h) | Serial command dispatcher (`LED:1`, `SERVO:90`) |
| 04 | **Factory** | [`04-factory/sensor_factory.h`](./04-factory/sensor_factory.h) | Create sensor objects by type string at runtime |
| 05 | **Singleton** | [`05-singleton/hardware_manager.h`](./05-singleton/hardware_manager.h) | Single-owner SPI/I2C bus access |

---

## Quick examples

### State Machine — device modes
```cpp
#include "01-state-machine/state_machine.h"

enum class State { IDLE, RUNNING, ERROR };
enum class Event { START, STOP, FAULT, RESET };

StateMachine<State, Event> sm(State::IDLE);
sm.add(State::IDLE,    Event::START, State::RUNNING, []{ Serial.println("Started"); });
sm.add(State::RUNNING, Event::STOP,  State::IDLE,    []{ Serial.println("Stopped"); });
sm.add(State::RUNNING, Event::FAULT, State::ERROR,   []{ digitalWrite(LED, HIGH); });
sm.add(State::ERROR,   Event::RESET, State::IDLE,    []{ digitalWrite(LED, LOW); });

sm.trigger(Event::START);   // IDLE -> RUNNING
sm.trigger(Event::FAULT);   // RUNNING -> ERROR
```

### Observer — sensor event bus
```cpp
#include "02-observer/observer.h"

struct Reading { float value; unsigned long ts; };
EventBus<Reading> bus;

bus.subscribe([](const Reading& r){ lcd.print(r.value); });          // display
bus.subscribe([](const Reading& r){ if(r.value > 80) alarm(); });    // alarm
bus.subscribe([](const Reading& r){ logToSD(r.ts, r.value); });      // logger

bus.publish({sensor.read(), millis()});  // fires all three
```

### Command — serial dispatcher
```cpp
#include "03-command/command.h"

CommandDispatcher cmd(':');
cmd.on("LED",   [](const std::string& a){ digitalWrite(LED, a == "1"); });
cmd.on("SERVO", [](const std::string& a){ servo.write(std::stoi(a)); });

// In loop():
if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    cmd.dispatch(line.c_str());  // "SERVO:90" -> servo.write(90)
}
```

---

## Why these patterns matter in embedded

| Pattern | Problem it solves |
|---------|------------------|
| State Machine | Replaces nested `if/else` mode logic with a clean, extensible transition table |
| Observer | Decouples sensor reading from all consumers — add a logger without touching sensor code |
| Command | Turns serial input into a structured API — no more hand-rolled `if (input == "LED")` chains |
| Factory | Swap sensor hardware at runtime or via config without changing application code |
| Singleton | Prevents two parts of code from both accessing SPI simultaneously |

---

## License

MIT — see [LICENSE](LICENSE)

---

<div align="center">

Built by [Kiril Kirilov Kirilov](https://github.com/kirilov07) — Embedded Systems & AI Engineer

</div>
