
#include "buzzer.h"
#include "../MCAL/gpio.h"

void Buzzer_init(void)
{

	GPIO_setupPinDirection(PORTC_ID ,5,PIN_OUTPUT);
	GPIO_writePin(PORTC_ID ,5,LOGIC_LOW);


}
void Buzzer_ON(void)
{

	GPIO_writePin(PORTC_ID ,5,LOGIC_HIGH);

}
void Buzzer_OFF(void)
{

	GPIO_writePin(PORTC_ID ,5,LOGIC_LOW);

}
