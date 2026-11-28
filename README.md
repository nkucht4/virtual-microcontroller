# virtual-microcontroller

A terminal-based simulator of simplified microcontroller with peripherals, very loosely inspired by some existing MCUs. It has no CPU core, only simulates peripherals (currently ony GPIO supported). You interact with the simulated MCU through a built-in command line. Each input line is parsed into a command, validated, and applied to the matching peripheral's registers.

## Features

- Simulated GPIOA with pins PA0–PA7 and MODER, IDR, and ODR registers.
- Configure pins as inputs or outputs; write output levels and read pin modes
  and levels.
- Multi-pin commands, register display, and GPIO write trace.
- UI shortcuts: `Ctrl+G` shows help, `Ctrl+L` clears the console, and `Ctrl+C`
  exits.

## Console commands

Commands are lowercase. Pin numbers must be from 0 to 7; commands that accept
pins support one or more space-separated pin numbers.

| Command | Description |
| --- | --- |
| `write gpio <pin> [<pin> ...] mode input` | Configure pins as inputs |
| `write gpio <pin> [<pin> ...] mode output` | Configure pins as outputs |
| `read gpio <pin> [<pin> ...] mode` | Read pin modes |
| `write gpio <pin> [<pin> ...] low` | Set output pins low |
| `write gpio <pin> [<pin> ...] high` | Set output pins high |
| `read gpio <pin> [<pin> ...]` | Read pin levels |
| `help` | Show available commands |

## How to run

Build
```
cmake -S . -B build
cmake --build build
```

Run
```
./build/vmcu
```

Run tests
```
./build/vmcu_tests
```

## Dependencies

- CMake 3.20 or newer
- A C++23-capable compiler
- FTXUI 7.0.3 (terminal UI)
- Boost 1.92.0 (headers)
- Catch2 3.16.1 (tests)

CMake fetches FTXUI, Boost, and Catch2 during configuration using FetchContent.

## Technical Highlights

This project was developed as part of the "Fundamntals of advanced C++" class at
AGH University. It incorporates the following C++ language features and libraries covered by the course requirements:

- **Literals:** GPIO modes use binary values such as `0b00` and `0b01`.
- **Ranges and views:** `std::views::iota` and `std::views::transform` generate GPIO register fields. `std::span` provides a non-owning view of pin IDs passed to bulk mode-setting and level-writing operations, while `std::string_view` represents command tokens as slices of the input without copying them.
- **`std::expected`:** Represents parsing and command-execution results, including errors.
- **`std::variant`:** Represents the different supported command types and is dispatched with `std::visit`.
- **Lambdas:** Used for command visitation, ranges transformations, and GPIO register-write callbacks.
- **Type traits:** `std::decay_t` removes reference and `const` qualifiers from the command type, and `std::is_same_v` checks which command type is being handled. Together, they let command execution select the matching compile-time branch.

What's more the project uses following Boost library functionalities:
- **Boost.Container:** `flat_map` stores peripheral registers by address.
- **Boost.Signals2:** Signals register writes to the GPIO controller, which tracks writes and updates the GPIO trace.

The project also includes:
- unit tests using Catch2 library
- usage of non standard FTXUI library for terminal UI

## Possible future improvements
 - timers
 - nvic and interrupts
 - all the other peripheral types such as adc, dac, i2c, uart etc

## Usage of AI:
- UI
- Unit tests
- debugging the core
- boilerplate code
- finding libraries suitable for the project matching assignement criteria
