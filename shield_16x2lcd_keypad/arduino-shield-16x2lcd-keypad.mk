export ARDUINO_16X2LCD_KEYPAD_SHIELD_DEP_LIBS_MODULES := $(DEP_LIBS_MODULES) avr-lcd avr-portable avr-utils

ifeq ($(strip $(ARDUINO_16X2LCD_KEYPAD_SHIELD_ROOT_DIR)),)
ARDUINO_16X2LCD_KEYPAD_SHIELD_ROOT_DIR := $(PROJECT_ROOT)
endif

ifeq ($(strip $(ARDUINO_16X2LCD_KEYPAD_SHIELD_LIB_DIR)),)
ARDUINO_16X2LCD_KEYPAD_SHIELD_LIB_DIR := $(LIB_DIR)
endif

INCLUDE_DIRS := \
$(foreach d,config include port,$(ARDUINO_16X2LCD_KEYPAD_SHIELD_ROOT_DIR)/$(d)) \
$(foreach d, $(ARDUINO_16X2LCD_KEYPAD_SHIELD_DEP_LIBS_MODULES), $(ARDUINO_16X2LCD_KEYPAD_SHIELD_LIB_DIR)/$(d)/include) \
$(foreach d, $(ARDUINO_16X2LCD_KEYPAD_SHIELD_DEP_LIBS_MODULES), $(ARDUINO_16X2LCD_KEYPAD_SHIELD_LIB_DIR)/$(d)/port)

# This variable is defined at the top-level (project root level) Makefile to
# include the required upper directories containing header files.
# It needs to be defined on the command line to run make from any lower
# directory.
export ARDUINO_16X2LCD_KEYPAD_SHIELD_INCLUDE_DIRS := $(foreach i, $(INCLUDE_DIRS), $(realpath $(i)))
export ARDUINO_16X2LCD_KEYPAD_SHIELD_INCLUDE_HEADERS := $(foreach dir, $(abspath $(ARDUINO_16X2LCD_KEYPAD_SHIELD_INCLUDE_DIRS)), $(wildcard $(dir)/*.h))
export ARDUINO_16X2LCD_KEYPAD_SHIELD_INCLUDE := $(foreach i, $(ARDUINO_16X2LCD_KEYPAD_SHIELD_INCLUDE_DIRS), -I$(realpath $(i)))

override CFLAGS += $(ARDUINO_16X2LCD_KEYPAD_SHIELD_INCLUDE)

ifeq ($(strip $(BUILD_LIB)),)
LDFLAGS += -L$(ARDUINO_16X2LCD_KEYPAD_SHIELD_LIB_DIR)
LDLIBS += -lshield16x2lcdkeypad
endif
