# arduino-shields

A collection of C libraries for Arduino shields, for bare-metal AVR microcontrollers using avr-libc.

---

## Overview

This project provides lightweight, portable drivers for common Arduino shields that can be used directly with avr-gcc. Each shield lives in its own subdirectory with a self-contained build system, tests, and simulation support.

## Shields

| Shield | Description |
|--------|-------------|
| [shield_16x2lcd_keypad](shield_16x2lcd_keypad/README.md) | 16x2 LCD Keypad Shield with ADC button reading |

## Dependencies

Each shield depends on the following submodules:

| Submodule | Description |
|-----------|-------------|
| [avr-portable](https://github.com/notweerdmonk/avr-portable) | Header-only GPIO/timer/peripheral abstraction layer for AVR |
| [avr-utils](https://github.com/notweerdmonk/avr-utils) | Utility macros, ASCII constants, and helper functions |
| [avr-lcd](https://github.com/notweerdmonk/avr-lcd) | Modular HD44780 LCD driver library |

## Requirements

- avr-gcc toolchain
- avr-libc
- simavr (for simulation testing)
- avrdude (for flashing to hardware)
- pkg-config (for simavr integration)
- Doxygen (optional, for documentation generation)

---

## Building

### Initialize Submodules

```bash
git submodule update --init --recursive
```

### Build All Shields

```bash
make              # Build all shields (library + tests)
make clean        # Clean all shields
make help         # Show available targets
```

### Build a Single Shield

The `shield_16x2lcd_keypad` shall be used for the subsequent examples. Replace `shield_16x2lcd_keypad` with the name of the desired shield.

```bash
make -C shield_16x2lcd_keypad               # Build shield
make -C shield_16x2lcd_keypad build-lib     # Library only
make -C shield_16x2lcd_keypad build-tests   # Tests only
make -C shield_16x2lcd_keypad clean         # Clean shield
```

### Simulation

```bash
make -C shield_16x2lcd_keypad SIM=1       # Compile for simulation
make -C shield_16x2lcd_keypad SIMTEST=1   # Compile for off-target testing with emulator
make -C shield_16x2lcd_keypad sim         # Run with simavr
make -C shield_16x2lcd_keypad sim-gdb     # Run with GDB
```

### Flashing to Hardware

```bash
make -C shield_16x2lcd_keypad/tests/target flash            # Build and flash
make -C shield_16x2lcd_keypad/tests/target fuse             # Set AVR fuses
make -C shield_16x2lcd_keypad/tests/target serial-monitor   # Open serial monitor
```

---

## Project Structure

```
arduino-shields/
|-- AGENTS.md                     # Development guidelines for AI agents
|-- LICENSE                       # MIT License
|-- Makefile                      # Top-level build dispatcher
|-- shield_16x2lcd_keypad/        # 16x2 LCD Keypad Shield driver
|   |-- config/                   # Compile-time configuration
|   |-- include/                  # Public API headers
|   |-- src/                      # Library source
|   |-- tests/                    # Test/demo firmware
|   |-- lib/                      # Dependency submodules
|   |   |-- avr-portable/
|   |   |-- avr-utils/
|   |   `-- avr-lcd/
|   |-- Makefile
|   |-- Makefile.common
|   `-- README.md
`-- README.md
```

---

## Adding a New Shield

1. Create a new subdirectory: `shield_<name>/`
2. Set up the standard structure: `config/`, `include/`, `src/`, `tests/target/`
3. Copy `Makefile.common` from an existing shield or create your own
4. Add your shield's Makefile that dispatches to `src/` and `tests/`
5. Follow the naming conventions in `AGENTS.md`

---

## License

MIT License - see [LICENSE](LICENSE) for details.

## Author

notweerdmonk (2026)

## Acknowledgements

Documentation created with [OpenCode](https://opencode.ai) (qwen3.6 plus free model).
