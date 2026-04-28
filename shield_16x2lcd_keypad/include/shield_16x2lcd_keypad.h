/*
 * arduino-shields - collection of libraries for Arduino shields using avr-libc
 * Copyright (C) 2026 notweerdmonk
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 * 
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE 
 * SOFTWARE.
 */

#ifndef _SHIELD_16x2LCD_KEYPAD_H_
#define _SHIELD_16x2LCD_KEYPAD_H_

/**
 * @file shield_16x2lcd_keypad.h
 * @brief Public API for the 16x2 LCD Keypad Shield.
 * @author notweerdmonk
 *
 * Provides button reading via ADC and initialization functions for the
 * common 16x2 LCD Keypad Shield. Buttons are read through a resistor
 * ladder on ADC0.
 */

#include <shield_16x2lcd_keypad_config.h>
#include <avr_utility.h>

/** @brief Shield name identifier used in macro expansion. */
#define SHIELD_NAME 16x2lcd_keypad

/**
 * @brief Generate a shield-prefixed identifier.
 * @param x Suffix to append (e.g., SHIELD_IDENTIFIER(init) expands to
 * shield_16x2lcd_keypad_init)
 */
#define SHIELD_IDENTIFIER(x) \
  AVR_UTIL_CONCAT(AVR_UTIL_CONCAT(AVR_UTIL_CONCAT(shield_, SHIELD_NAME), _), x)

/**
 * @brief Generate an internal (private) shield identifier with
 * double-underscore prefix.
 * @param x Suffix to append
 */
#define SHIELD_IDENTIFIER_INTERNAL(x) \
  AVR_UTIL_CONCAT(__, SHIELD_IDENTIFIER(x))

/*
 * 16x2 LCD Keypad Shield
 * Keypad Schematic
 *
 *                    ▲
 *                    │
 *                    ❚ R2             ┌────────────┐
 *          RIGHT     │                │ R2 = 2K2 Ω │
 *   ┌──────●⎺⎺●──────┼──────● ADC0    │Button  ADC0│
 *   │                │                │------------│
 *   │                ❚ R3  330 Ω      │RIGHT   0   │
 *   │       UP       │                │UP      133 │
 *   ├──────●⎺⎺●──────┤                │DOWN    308 │
 *   │                │                │LEFT    481 │
 *   │                ❚ R4  620 Ω      │SELECT  721 │
 *   │      DOWN      │                │            │
 *   ├──────●⎺⎺●──────┤                │R2 = 2K Ω   │
 *   │                │                │Button  ADC0│
 *   │                ❚ R5   1K Ω      │------------│
 *   │      LEFT      │                │RIGHT   0   │
 *   ├──────●⎺⎺●──────┤                │UP      146 │
 *   │                │                │DOWN    329 │
 *   │                ❚ R6  3K3 Ω      │LEFT    505 │
 *   │     SELECT     │                │SELECT  740 │
 *   ├──────●⎺⎺●──────┘                └────────────┘
 *   │                                 
 *   ⏚
 *
 */

/**
 * @brief ADC threshold values for each button.
 *
 * These values define the upper bounds of the ADC reading ranges
 * used to identify which button is pressed on the resistor ladder.
 */
enum {
  BUTTON_TOLERANCE  = 50,
  BUTTON_RIGHT_VAL  = 50,
  BUTTON_UP_VAL     = 146,
  BUTTON_DOWN_VAL   = 329,
  BUTTON_LEFT_VAL   = 505,
  BUTTON_SELECT_VAL = 740,
  BUTTON_NONE_VAL   = 1023
};

/**
 * @brief Button identifiers returned by the button reading function.
 */
enum SHIELD_IDENTIFIER(buttons) {
  BUTTON_RIGHT     = 0,
  BUTTON_UP        = 1,
  BUTTON_DOWN      = 2,
  BUTTON_LEFT      = 3,
  BUTTON_SELECT    = 4,
  BUTTON_NONE      = 5
};

/**
 * @brief Hardware configuration constants for the button ADC channel.
 */
enum {
  BUTTON_ADC_PORT_NUM  = 2,
  BUTTON_ADC_PIN       = 0,
  BUTTON_ADC_CHAN      = 0
};

/**
 * @brief Convert raw ADC reading to a button identifier.
 * @return Button identifier (BUTTON_RIGHT, BUTTON_UP, BUTTON_DOWN, BUTTON_LEFT,
 * BUTTON_SELECT, or BUTTON_NONE)
 */
uint16_t SHIELD_IDENTIFIER(adc_to_button)();

/**
 * @brief Read the currently pressed button on the keypad.
 *
 * If interrupt mode is enabled, returns the cached button state.
 * Otherwise, performs a synchronous ADC conversion and returns the result.
 *
 * @return Button identifier (BUTTON_RIGHT, BUTTON_UP, BUTTON_DOWN, BUTTON_LEFT,
 * BUTTON_SELECT, or BUTTON_NONE)
 */
uint8_t SHIELD_IDENTIFIER(button)();

/**
 * @brief Read and debounce the currently pressed button.
 * @param long_press If non-zero, wait for a long press (held for ~2 seconds)
 * @return Button identifier (BUTTON_RIGHT, BUTTON_UP, BUTTON_DOWN, BUTTON_LEFT,
 * BUTTON_SELECT, or BUTTON_NONE)
 *
 * Reads the button with software debouncing. In interrupt mode, requires more
 * consecutive stable readings to filter noise. In polling mode, uses a shorter
 * debounce window. If long_press is enabled, waits for the button to be held
 * for an extended period before returning.
 */
uint8_t SHIELD_IDENTIFIER(debounce_button)(uint8_t long_press);

/**
 * @brief Initialize the keypad button reading hardware.
 * @param use_interrupt If non-zero, enable ADC interrupt for automatic button
 * sampling.
 *
 * Configures the ADC with AVCC reference and 128 prescaler.
 * Performs an initial conversion to prime the system.
 */
void SHIELD_IDENTIFIER(init)(char use_interrupt);

#endif /* _SHIELD_16x2LCD_KEYPAD_H_ */
