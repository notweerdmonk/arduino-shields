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
uint16_t SHIELD_IDENTIFIER_INTERNAL(button) = BUTTON_NONE;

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
    case 0 ... BUTTON_RIGHT_VAL:
      return BUTTON_RIGHT;
    case BUTTON_RIGHT_VAL + 1 ... BUTTON_UP_VAL:
      return BUTTON_UP;
    case BUTTON_UP_VAL + 1 ... BUTTON_DOWN_VAL:
      return BUTTON_DOWN;
    case BUTTON_DOWN_VAL + 1 ...  BUTTON_LEFT_VAL:
      return BUTTON_LEFT;
    case BUTTON_LEFT_VAL + 1 ... BUTTON_SELECT_VAL:
      return BUTTON_SELECT;
  }
  return BUTTON_NONE;
}

/**
 * @brief Read the currently pressed button on the keypad.
 * @return Button identifier (BUTTON_RIGHT, BUTTON_UP, BUTTON_DOWN, BUTTON_LEFT, BUTTON_SELECT, or BUTTON_NONE)
 *
 * If interrupt mode is enabled, returns the cached button state.
 * Otherwise, performs a synchronous ADC conversion and returns the result.
 */
uint8_t SHIELD_IDENTIFIER(button)() {
  if (PORT_ADC_IS_INTERRUPT_ENABLED()) {
    return SHIELD_IDENTIFIER_INTERNAL(button);
  }

  PORT_ADC_SET_CHAN(BUTTON_ADC_CHAN);
  PORT_ADC_START_CONVERSION();

  /* Wait for conversion to complete */
  while (PORT_ADC_IS_CONVERTING());
  //while (!PORT_ADC_IS_INTERRUPT_FLAG_SET());
  /* Clear ADIF by writing one to it */
  //PORT_ADC_CLEAR_INTERRUPT_FLAG();

  return SHIELD_IDENTIFIER(adc_to_button)();
}

/**
 * @brief Initialize the keypad button reading hardware.
 * @param use_interrupt If non-zero, enable ADC interrupt for automatic button sampling.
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
