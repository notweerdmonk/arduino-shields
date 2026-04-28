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
 * @file config.h
 * @brief Shield-specific configuration header for the 16x2 LCD Keypad shield.
 * @author notweerdmonk
 *
 * This header defines compile-time configuration options and feature flags
 * for the shield_16x2lcd_keypad module. Use this file to enable or disable
 * shield-specific features before compilation.
 */

#ifndef _SHIELD_16x2LCD_KEYPAD_CONFIG_H_
#define _SHIELD_16x2LCD_KEYPAD_CONFIG_H_

/* Versioning */
#define MAJOR_VERSION 1
#define MINOR_VERSION 0
#define REVISION      0

/* F_CPU */
/* !!! IMPORTANT !!! always define F_CPU before including any AVR headers */
#ifndef F_CPU
#error *** F_CPU not defined! ***
#endif

/******************************************************************************/
/* Project Configuration Flags */
/******************************************************************************/

/**
 * @defgroup Project configuration
 * @{
 */

/**
 * @def ARDUINO_16X2LCD_KEYPAD_SHIELD_RUNTIME_CONFIG
 * @brief
 * Enable runtime hardware representation selection (call lcd_set_pins with
 * config). When enabled, overrides any other hardware representation mode.
 */
// #define ARDUINO_16X2LCD_KEYPAD_SHIELD_RUNTIME_CONFIG

/**
 * @def ARDUINO_16X2LCD_KEYPAD_SHIELD_UART_IOSTREAM
 * @brief
 * Enable use of UART in I/O streams (stdin/stdout/stderr)
 */
// #define ARDUINO_16X2LCD_KEYPAD_SHIELD_UART_IOSTREAM

/**
 * @def ARDUINO_16X2LCD_KEYPAD_SHIELD_UART_MATCH
 * @brief
 * Enable UART input pattern match
 */
// #define ARDUINO_16X2LCD_KEYPAD_SHIELD_UART_MATCH

/**
 * @def ARDUINO_16X2LCD_KEYPAD_SHIELD_STRNCMP_MATCH
 * @brief
 * Use strncmp for pattern matching
 */
// #define ARDUINO_16X2LCD_KEYPAD_SHIELD_STRNCMP_MATCH

/**
 * @def ARDUINO_16X2LCD_KEYPAD_SHIELD_EMIT_TRIGGER
 * @brief
 * Emit a trigger signal that can be used by logic analyser to start capture
 */
// #define ARDUINO_16X2LCD_KEYPAD_SHIELD_EMIT_TRIGGER

/**
 * @def ARDUINO_16X2LCD_KEYPAD_SHIELD_SIMULATION
 * @brief
 * SIM denotes that source code will compiled for simulation
 */
// #define ARDUINO_16X2LCD_KEYPAD_SHIELD_SIMULATION

/**
 * @def ARDUINO_16X2LCD_KEYPAD_SHIELD_SIMTEST
 * @brief
 * Denotes that source code will be compiled for off-target testing
 */
// #define ARDUINO_16X2LCD_KEYPAD_SHIELD_SIMTEST

/**
 * @def ARDUINO_16X2LCD_KEYPAD_SHIELD_DEMO
 * @brief
 * Demo mode with serial communication program
 */
// #define ARDUINO_16X2LCD_KEYPAD_SHIELD_DEMO

/**
 * @def ARDUINO_16X2LCD_KEYPAD_SHIELD_DEBUG
 * @brief
 * Enable debug build with debugging information and symbols
 */
// #define ARDUINO_16X2LCD_KEYPAD_SHIELD_DEBUG

/**
 * @def ARDUINO_16X2LCD_KEYPAD_SHIELD_SAVE_TEMPS
 * @brief
 * Preserve compilation intermediaries
 */
// #define ARDUINO_16X2LCD_KEYPAD_SHIELD_SAVE_TEMPS

/**
 * @def ARDUINO_16X2LCD_KEYPAD_SHIELD_OPTIM
 * @brief
 * Set the compiler optimization level (-O0, -O1, -O2, -O3, -Os, etc.)
 */
// #define ARDUINO_16X2LCD_KEYPAD_SHIELD_OPTIM -O2

/*@}*/


#endif /* _SHIELD_16x2LCD_KEYPAD_CONFIG_H_ */
