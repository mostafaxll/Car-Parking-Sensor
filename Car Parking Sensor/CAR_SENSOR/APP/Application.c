#include <util/delay.h>
#include <avr/interrupt.h>
#include "avr/io.h"

#include "../HAL/buzzer.h"
#include "../HAL/lcd.h"
#include "../HAL/LED.h"
#include "../HAL/ultrasonic.h"
#include "../MCAL/icu.h"
#include "../MCAL/gpio.h"
#include "../MCAL/common_macros.h"
#include "../MCAL/std_types.h"

volatile uint16 sensor_distance = 0;

int main(void)
{
    /* Initialize all modules */
	Buzzer_init();
    LCD_init();
    LEDS_init();
    Ultrasonic_init();

    sei();  // Enable global interrupts

    LCD_clearScreen();

    while (1)
    {

        /* --- Read sensor --- */
        sensor_distance = Ultrasonic_readDistance();

        /* --- Display --- */
        LCD_moveCursor(0, 0);
        LCD_displayString("Distance = ");
        LCD_intgerToString(sensor_distance);
        LCD_displayString(" CM   "); // spaces overwrite old digits

        /* --- Control outputs --- */
        if (sensor_distance > 20)
        {
            Buzzer_OFF();
            LED_OFF(LED_RED);
            LED_OFF(LED_GREEN);
            LED_OFF(LED_BLUE);
            LCD_moveCursor(1, 0);
            LCD_displayString("                "); // clear STOP line
        }
        else if (sensor_distance >= 16)
        {
            Buzzer_OFF();
            LED_ON(LED_RED);
            LED_OFF(LED_GREEN);
            LED_OFF(LED_BLUE);
            LCD_moveCursor(1, 0);
            LCD_displayString("                ");
        }
        else if (sensor_distance >= 11)
        {
            Buzzer_OFF();
            LED_ON(LED_RED);
            LED_ON(LED_GREEN);
            LED_OFF(LED_BLUE);
            LCD_moveCursor(1, 0);
            LCD_displayString("                ");
        }
        else if (sensor_distance >= 6)
        {
            Buzzer_OFF();
            LED_ON(LED_RED);
            LED_ON(LED_GREEN);
            LED_ON(LED_BLUE);
            LCD_moveCursor(1, 0);
            LCD_displayString("                ");
        }
        else  // <= 5 cm
        {
        	Buzzer_ON();
            LCD_moveCursor(1, 0);
            LCD_displayString("!!! STOP !!!    ");
            LED_ON(LED_RED);
            LED_ON(LED_GREEN);
            LED_ON(LED_BLUE);
            _delay_ms(150);
            LED_OFF(LED_RED);
            LED_OFF(LED_GREEN);
            LED_OFF(LED_BLUE);
        }

        _delay_ms(200); // refresh rate
    }
}
