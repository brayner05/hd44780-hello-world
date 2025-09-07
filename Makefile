# Compiler variables
CC = avr-gcc
CFLAGS = -g -Wall -Werror -Wextra -std=c99 -DF_CPU=16000000UL
INCLUDES =	
LIBRARIES =	

# File variables
SRC_DIR = src
OUT_DIR = out

SOURCES = $(wildcard $(SRC_DIR)/*.c)
TARGET = $(OUT_DIR)/a.hex

all: $(TARGET)

$(TARGET): $(OUT_DIR)/main.elf
	avr-objcopy -O ihex -R .eeprom $< $@

$(OUT_DIR)/main.elf: $(SOURCES)
	mkdir -p out
	$(CC) $(CFLAGS) -mmcu=atmega328p -Os -o $@ $^

clean:
	rm -rf ./out

.PHONY: clean


