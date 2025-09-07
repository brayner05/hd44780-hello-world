#include <avr/io.h>
#include <util/delay.h>
#include "hd44780.h"

// LCD Data Macros
#define LCD_DATA_PORT   PORTD
#define LCD_DATA_DDR    DDRD
#define LCD_DB4         PD3
#define LCD_DB5         PD2
#define LCD_DB6         PD1
#define LCD_DB7         PD0

// LCD Config Macros
#define LCD_CONF_PORT   PORTB
#define LCD_CONF_DDR    DDRB
#define LCD_RS          PB4
#define LCD_ENABLE      PB3

// Timing Macros
#define POST_INIT_DELAY_MS 20

int main(void) {
    // Initialize pins.
    LCD_DATA_DDR |= ((1 << LCD_DB4) | (1 << LCD_DB5) | (1 << LCD_DB6) | (1 << LCD_DB7));
    LCD_CONF_DDR |= ((1 << LCD_RS) | (1 << LCD_ENABLE));

    // Define the LCD screen.
    HD44780_Lcd lcd_screen = {
        .data_port = &LCD_DATA_PORT,
        .data_ddr = &LCD_DATA_DDR,
        .pin_db4 = LCD_DB4,
        .pin_db5 = LCD_DB5,
        .pin_db6 = LCD_DB6,
        .pin_db7 = LCD_DB7,
        .conf_port = &LCD_CONF_PORT,
        .conf_ddr = &LCD_CONF_DDR,
        .pin_rs = LCD_RS,
        .pin_enable = LCD_ENABLE
    };

    // Initialize the LCD based on the above data.
    HD44780_init(&lcd_screen);

    // A small delay after initializing to ensure that the data is accepted with error.
    _delay_ms(POST_INIT_DELAY_MS);

    // Print a message to the LCD.
    HD44780_print(&lcd_screen, "Hello, World!");

    while (1) { 
        /* loop forever */ 
    }
}