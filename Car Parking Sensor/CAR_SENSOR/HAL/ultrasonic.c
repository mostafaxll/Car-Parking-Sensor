/*
 * ultrasonic.c
 *
 *  Created on: Oct 3, 2025
 *      Author: User
 */


#include "ultrasonic.h"
#include <util/delay.h>
#include "../MCAL/icu.h"




volatile uint8 g_edgeCount=0;
volatile uint16 g_timeHigh=0;


static ICU_ConfigType g_ultrasonic_ICU_Config =
{
		F_CPU_8,
		RAISING
};



void Ultrasonic_init(void)
{
	ICU_init(&g_ultrasonic_ICU_Config);
	ICU_setCallBack(Ultrasonic_edgeProcessing);
	GPIO_setupPinDirection(ULTRASONIC_TRIGGER_port_id,ULTRASONIC_TRIGGER_pin_id,PIN_OUTPUT);
	GPIO_setupPinDirection(ULTRASONIC_ECHO_port_id,ULTRASONIC_ECHO_pin_id,PIN_INPUT);



}


void Ultrasonic_Triger(void){
	GPIO_writePin(ULTRASONIC_TRIGGER_port_id,ULTRASONIC_TRIGGER_pin_id , LOGIC_HIGH);
	_delay_us(10);
	GPIO_writePin(ULTRASONIC_TRIGGER_port_id,ULTRASONIC_TRIGGER_pin_id , LOGIC_LOW);

}

uint16 Ultrasonic_readDistance(void)
{

	uint16 distance = 0;
	g_edgeCount = 0;
	Ultrasonic_Triger();

	distance=(uint16)(g_timeHigh / 117.6);

	return (distance + 1);
}


void Ultrasonic_edgeProcessing(void)
{
	g_edgeCount++;
	if(g_edgeCount == 1)
	{
		ICU_clearTimerValue();
		ICU_setEdgeDetectionType(FALLING);
	}
	else if(g_edgeCount == 2)
	{


		g_timeHigh = ICU_getInputCaptureValue();

		ICU_setEdgeDetectionType(RAISING);
	}
}



