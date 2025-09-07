#ifndef HD44780_H
#define HD44780_H

#include <avr/io.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;

typedef struct HD44780_Lcd {
    // Data registers and pins.
    volatile u8 *data_port;
    volatile u8 *data_ddr;
    u8 pin_db4;
    u8 pin_db5;
    u8 pin_db6;
    u8 pin_db7;

    // Configuration registers and pins.
    volatile u8 *conf_port;
    volatile u8 *conf_ddr;
    u8 pin_rs;
    u8 pin_enable;
} HD44780_Lcd;

/// @brief Initialize the HD44780 LCD screen from the data inside the
/// `HD44780_Lcd` struct. This includes preparing the LCD for use, setting the bit-mode,
/// clearing the screen, etc.
/// @param screen A pointer to a struct holding the appropriate information to 
/// initialize the LCD.
extern void HD44780_init(const HD44780_Lcd *screen);

/// @brief Write a string to the LCD screen.
/// @param screen The screen to write to.
/// @param str The string to write.
extern void HD44780_print(const HD44780_Lcd *dst, const char *restrict str);

#endif