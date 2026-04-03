# shield_16x2lcd_keypad

A driver library for the common 16x2 LCD Keypad Shield used with Arduino boards, ported to AVR microcontrollers using avr-libc.

---

## Features

- **ADC Button Reading**: Reads 5 buttons (Right, Up, Down, Left, Select) through a single ADC pin via resistor ladder
- **Interrupt-Driven Mode**: Optional ADC auto-trigger with interrupt for non-blocking button sampling
- **Polling Mode**: Synchronous ADC conversion for simple use cases
- **Portable**: Uses the avr-portable abstraction layer for MCU independence
- **Lightweight**: Minimal RAM and flash footprint

## Supported MCUs

- ATmega328P (tested)

## Requirements

- avr-gcc toolchain
- avr-libc
- simavr (for simulation testing)
- avrdude (for flashing to hardware)

---

## Quick Start

```c
#include <shield_16x2lcd_keypad.h>
#include <avr_lcd.h>

int main(void) {
    // Initialize LCD
    avr_lcd_set_pins(NULL);
    avr_lcd_reset();
    avr_lcd_setup();
    avr_lcd_put_string("Press a button");

    // Initialize keypad (1 = interrupt mode, 0 = polling)
    shield_16x2lcd_keypad_init(1);

    sei();  // Enable global interrupts

    while (1) {
        uint8_t btn = shield_16x2lcd_keypad_button();
        if (btn == BUTTON_NONE) {
            continue;
        }

        switch (btn) {
            case BUTTON_RIGHT:
                // Handle right button
                break;
            case BUTTON_UP:
                // Handle up button
                break;
            case BUTTON_DOWN:
                // Handle down button
                break;
            case BUTTON_LEFT:
                // Handle left button
                break;
            case BUTTON_SELECT:
                // Handle select button
                break;
        }
    }

    return 0;
}
```

## Installation

### Option 1: Use Precompiled Library

1. Copy `include/` directory to your project
2. Copy `lib/libshield16x2keypadlcd.a` (generated after building) to your project
3. Add include paths: `-Iinclude`
4. Link with: `-L. -lshield16x2keypadlcd`

```bash
# Build the library first
make build-lib

# In your project:
avr-gcc -mmcu=atmega328p -Iinclude your_main.c -L. -lshield16x2keypadlcd -llcd -o your_project.elf
```

### Option 2: Compile from Source

1. Copy `include/` and `src/` directories to your AVR project
2. Add `src/shield_16x2lcd_keypad.c` to your build
3. Add include paths: `-Iinclude`

```bash
avr-gcc -mmcu=atmega328p -Iinclude -Iport src/shield_16x2lcd_keypad.c your_main.c -o your_project.elf
```

---

## Button ADC Values

The shield uses a resistor ladder to map each button to a different ADC voltage. The following thresholds are used:

| Button     | ADC Range    | ID Value |
|------------|-------------|----------|
| Right      | 0 - 50      | 0        |
| Up         | 51 - 146    | 1        |
| Down       | 147 - 329   | 2        |
| Left       | 330 - 505   | 3        |
| Select     | 506 - 740   | 4        |
| None       | 741 - 1023  | 5        |

## Keypad Schematic

```
               ▲
               │
               ❚ R2             ┌────────────┐
     RIGHT     │                │ R2 = 2K2 Ω │
  ┌────●⎺⎺●────┼────● ADC0      │Button  ADC0│
  │            │                │------------│
  │            ❚ R3  330 Ω      │RIGHT   0   │
  │    UP      │                │UP      133 │
  ├────●⎺⎺●────┤                │DOWN    308 │
  │            │                │LEFT    481 │
  │            ❚ R4  620 Ω      │SELECT  721 │
  │   DOWN     │                │            │
  ├────●⎺⎺●────┤                │R2 = 2K Ω   │
  │            │                │Button  ADC0│
  │            ❚ R5   1K Ω      │------------│
  │   LEFT     │                │RIGHT   0   │
  ├────●⎺⎺●────┤                │UP      146 │
  │            │                │DOWN    329 │
  │            ❚ R6  3K3 Ω      │LEFT    505 │
  │  SELECT    │                │SELECT  740 │
  ├────●⎺⎺●────┘                └────────────┘
  │
  ⏚
```

## API Reference

### Initialization

```c
/**
 * @brief Initialize the keypad button reading hardware.
 * @param use_interrupt If non-zero, enable ADC interrupt for automatic button sampling.
 */
void shield_16x2lcd_keypad_init(char use_interrupt);
```

### Button Reading

```c
/**
 * @brief Read the currently pressed button.
 * @return Button identifier (BUTTON_RIGHT, BUTTON_UP, BUTTON_DOWN, BUTTON_LEFT, BUTTON_SELECT, or BUTTON_NONE)
 */
uint8_t shield_16x2lcd_keypad_button(void);

/**
 * @brief Convert raw ADC reading to a button identifier.
 * @return Button identifier based on ADC threshold ranges.
 */
uint16_t shield_16x2lcd_keypad_adc_to_button(void);
```

### Button Constants

```c
enum {
    BUTTON_RIGHT     = 0,
    BUTTON_UP        = 1,
    BUTTON_DOWN      = 2,
    BUTTON_LEFT      = 3,
    BUTTON_SELECT    = 4,
    BUTTON_NONE      = 5
};
```

### Hardware Configuration Constants

```c
enum {
    BUTTON_ADC_PORT_NUM  = 2,   // ADC port number
    BUTTON_ADC_PIN       = 0,   // ADC pin number
    BUTTON_ADC_CHAN      = 0,   // ADC channel (ADC0)
    BUTTON_DEBOUNCE_MS   = 50   // Debounce time in milliseconds
};
```

## Building

### From Shield Root

```bash
make              # Build library + tests
make build-lib    # Build library only
make build-tests  # Build tests only
make clean        # Clean all
```

### Simulation

```bash
make SIM=1              # Compile for simulation
make SIMTEST=1          # Compile for off-target testing with emulator
make sim                # Run with simavr
make sim-gdb            # Run with simavr in GDB mode
```

### Flashing to Hardware

```bash
make -C tests/target flash              # Build and flash to AVR
make -C tests/target fuse               # Set AVR fuses
make -C tests/target serial-monitor     # Open serial monitor
```

### Other Build Targets

```bash
make size               # Show memory usage
make disasm             # Generate disassembly
make help               # Show available targets
```

### Build Flags

| Flag | Default | Description |
|------|---------|-------------|
| `DEVICE` | atmega328p | Target AVR device |
| `CLOCK` | 16000000 | CPU clock frequency in Hz |
| `DEBUG` | (unset) | Enable debug build |
| `SIM` | (unset) | Compile for simulation |
| `SIMTEST` | (unset) | Compile for off-target testing |
| `OPTIM` | -Os | Compiler optimization level |

## Example: Complete Demo

See `tests/target/main.c` for a complete demo that initializes the LCD and displays which button is pressed.

---

## Dependencies

This shield library depends on:

- **avr-portable**: Hardware abstraction layer for GPIO/ADC/timers
- **avr-utils**: Utility macros and ASCII constants
- **avr-lcd**: LCD driver library (for the test firmware)

## Directory Structure

```
shield_16x2lcd_keypad/
|-- config/
|   `-- config.h                # Project compilation flags
|-- include/
|   `-- shield_16x2lcd_keypad.h # Public API header
|-- lib/                        # Built library output
|-- src/
|   `-- shield_16x2lcd_keypad.c # Implementation
|-- tests/
|   `-- target/
|       |-- main.c              # Test/demo firmware
|       `-- Makefile
|-- Makefile
|-- Makefile.common
`-- README.md
```

---

## License

MIT License - see LICENSE file for details.

## Author

notweerdmonk (2026)

## Acknowledgements

Documentation created with [OpenCode](https://opencode.ai) (qwen3.6 plus free model).
