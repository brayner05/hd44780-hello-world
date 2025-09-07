#include <avr/io.h>
#include <util/delay.h>
#include "hd44780.h"

static const u16 STARTUP_DELAY_MS = 20;
static const u16 PULSE_HIGH_DELAY_US = 50;
static const u16 PULSE_LOW_DELAY_US = 50;

typedef enum WriteMode {
    WRITEMODE_COMMAND,
    WRITEMODE_DATA
} WriteMode;

/// @brief Set the write mode of the LCD (Command | Data).
static void set_write_mode(const HD44780_Lcd *screen, WriteMode mode) {
    if (mode == WRITEMODE_DATA)
        *screen->conf_port |= (1 << screen->pin_rs);
    else
        *screen->conf_port &= ~(1 << screen->pin_rs);
}

/// @brief Pulse the enable (E) pin of the LCD to accept data/commands.
static void pulse_enable(const HD44780_Lcd *screen) {
    *screen->conf_port |= (1 << screen->pin_enable);
    _delay_us(PULSE_HIGH_DELAY_US);
    *screen->conf_port &= ~(1 << screen->pin_enable);
    _delay_us(PULSE_LOW_DELAY_US);
}

/// @brief Send a 4-bit chunk of data to the LCD.
/// @param dst The target LCD.
/// @param nibble The data to send.
static void send_nibble(const HD44780_Lcd *dst, u8 nibble) {
    u8 mask = ~((1 << dst->pin_db4) | (1 << dst->pin_db5) | (1 << dst->pin_db6) | (1 << dst->pin_db7));
    *dst->data_port &= mask;

    if (nibble & 0x01) *dst->data_port |= (1 << dst->pin_db4);
    if (nibble & 0x02) *dst->data_port |= (1 << dst->pin_db5);
    if (nibble & 0x04) *dst->data_port |= (1 << dst->pin_db6);
    if (nibble & 0x08) *dst->data_port |= (1 << dst->pin_db7);

    pulse_enable(dst);
}

/// @brief Send a byte to the target LCD.
/// @param dst The target LCD.
/// @param data The data to send.
/// @param mode The mode in which to write the data/command.
static void send_byte(const HD44780_Lcd *dst, u8 data, WriteMode mode) {
    set_write_mode(dst, mode);
    send_nibble(dst, data >> 4);
    send_nibble(dst, data & 0x0f);
}

extern void HD44780_init(const HD44780_Lcd *screen) {
    _delay_ms(STARTUP_DELAY_MS);
    set_write_mode(screen, WRITEMODE_COMMAND);

    // It is necessary to send 0x03 3x to on startup.
    send_nibble(screen, 0x03);
    _delay_ms(5);

    send_nibble(screen, 0x03);
    _delay_us(100);

    send_nibble(screen, 0x03);
    _delay_us(100);

    // 4-bit mode.
    send_nibble(screen, 0x02);
    _delay_us(100);

    // 4-bit, 2 lines, 5x8 dots.
    send_byte(screen, 0x28, WRITEMODE_COMMAND);

    // Display ON, cursor OFF.
    send_byte(screen, 0x0C, WRITEMODE_COMMAND);

    // Entry mode: increment.
    send_byte(screen, 0x06, WRITEMODE_COMMAND);

    // Clear the screen.
    send_byte(screen, 0x01, WRITEMODE_COMMAND);
}

extern void HD44780_print(const HD44780_Lcd *dst, const char *restrict str) {
    while (*str != (char) 0x00)
        send_byte(dst, *str++, WRITEMODE_DATA);
}