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

/**
 * @file shield_16x2lcd_keypad.c
 * @brief Implementation of the 16x2 LCD Keypad Shield button reading.
 * @author notweerdmonk
 *
 * Implements ADC-based button detection for the resistor-ladder keypad
 * found on common 16x2 LCD Keypad Shields. Supports both polling and
 * interrupt-driven button sampling.
 */

#include <stdint.h>
#include <shield_16x2lcd_keypad.h>
#include <avr_portable.h>
#include <avr/interrupt.h>

/** @brief Cached button state, updated by ADC interrupt service routine. */
static
volatile
uint16_t SHIELD_IDENTIFIER_INTERNAL(button) = BTN_NONE;

/**
 * @brief ADC conversion complete interrupt handler.
 *
 * Reads the latest ADC result and updates the cached button state.
 */
ISR(ADC_vect) {
  SHIELD_IDENTIFIER_INTERNAL(button) = SHIELD_IDENTIFIER(adc_to_button)();
}

/**
 * @brief Convert raw ADC reading to a button identifier.
 * @return Button identifier based on ADC threshold ranges.
 */
uint16_t SHIELD_IDENTIFIER(adc_to_button)() {
  uint16_t val = PORT_ADC_DATA_REGISTER;

  switch (val) {
    case 0 ... BTN_RIGHT_VAL:
      return BTN_RIGHT;
    case BTN_UP_VAL - BTN_TOLERANCE ... BTN_UP_VAL + BTN_TOLERANCE:
      return BTN_UP;
    case BTN_DOWN_VAL - BTN_TOLERANCE ... BTN_DOWN_VAL + BTN_TOLERANCE:
      return BTN_DOWN;
    case BTN_LEFT_VAL - BTN_TOLERANCE ... BTN_LEFT_VAL + BTN_TOLERANCE:
      return BTN_LEFT;
    case BTN_SELECT_VAL - BTN_TOLERANCE ... BTN_SELECT_VAL + BTN_TOLERANCE:
      return BTN_SELECT;
    default:
      ;
  }
  return BTN_NONE;
}

/**
 * @brief Read the currently pressed button on the keypad.
 * @return Button identifier (BTN_RIGHT, BTN_UP, BTN_DOWN, BTN_LEFT, BTN_SELECT,
 * or BTN_NONE)
 *
 * If interrupt mode is enabled, returns the cached button state.
 * Otherwise, performs a synchronous ADC conversion and returns the result.
 */
uint8_t SHIELD_IDENTIFIER(button)() {
  if (PORT_ADC_IS_INTERRUPT_ENABLED()) {
    /* Return BTN_BUSY if ADC ISR has not completed */
    return PORT_ADC_IS_INTERRUPT_FLAG_SET() ?
      BTN_BUSY :
      SHIELD_IDENTIFIER_INTERNAL(button);
  }

  PORT_ADC_SET_CHAN(BUTTONS_ADC_CHAN);
  PORT_ADC_START_CONVERSION();

  /* Wait for conversion to complete */
  while (PORT_ADC_IS_CONVERTING());

  return SHIELD_IDENTIFIER(adc_to_button)();
}

/**
 * @brief Read and debounce the currently pressed button.
 * @param long_press If non-zero, wait for a long press (held for ~2 seconds)
 * @return Button identifier (BTN_RIGHT, BTN_UP, BTN_DOWN, BTN_LEFT, BTN_SELECT,
 * or BTN_NONE)
 *
 * Reads the button with software debouncing. In interrupt mode, requires more
 * consecutive stable readings (1024 samples) to filter noise. In polling mode,
 * uses a shorter debounce window (256 samples). If long_press is enabled, waits
 * for the button to be held for an extended period before returning.
 */
uint8_t SHIELD_IDENTIFIER(debounce_button)(uint8_t long_press) {
  enum {
    BTN_DEBOUNCE_COUNT = 256,
    BTN_DEBOUNCE_COUNT_WITH_INTERRUPT = 1024
  };
  static uint8_t last_button = BTN_NONE;
  static uint16_t debounce_counter = 0;

  uint8_t current_button = SHIELD_IDENTIFIER(button)();

  do {
    if (current_button == BTN_BUSY) {
      break;
    } else if (current_button == BTN_NONE) {
      debounce_counter = 0;
      break;
    }

    if (
        ++debounce_counter <
        (
          PORT_ADC_IS_INTERRUPT_ENABLED()
            ? BTN_DEBOUNCE_COUNT_WITH_INTERRUPT :
            BTN_DEBOUNCE_COUNT
        )
    ) {
      break;
    } else {
      debounce_counter = 0;
    }

    if ((current_button = SHIELD_IDENTIFIER(button)()) == BTN_BUSY) {
      break;
    } else if (last_button == current_button) {
      if (!long_press) {
        break;
      }
      return current_button;
    }

    return last_button = current_button;
  } while (0);

  return BTN_NONE;
}

/**
 * @brief Initialize the keypad button reading hardware.
 * @param use_interrupt If non-zero, enable ADC interrupt for automatic button
 * sampling.
 *
 * Configures the ADC with AVCC reference and 128 prescaler.
 * Performs an initial conversion to prime the system.
 * If use_interrupt is set, enables auto-trigger and the ADC interrupt.
 */
void SHIELD_IDENTIFIER(init)(char use_interrupt) {
  PORT_ADC_SET_REF(AVCC);
  PORT_ADC_SET_PS(128);

  if (use_interrupt) {
    PORT_ADC_ENABLE_AUTO_TRIGGER();
  }

  PORT_ADC_ENABLE();

  PORT_ADC_START_CONVERSION();
  /* Wait for conversion to complete */
  while (!PORT_ADC_IS_INTERRUPT_FLAG_SET());

  if (use_interrupt) {
    PORT_ADC_ENABLE_INTERRUPT();
  }
}
