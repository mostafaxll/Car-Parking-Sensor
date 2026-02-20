/*
 * ultrasonic.h
 *
 *  Created on: Oct 3, 2025
 *      Author: User
 */

#ifndef HAL_ULTRASONIC_H_
#define HAL_ULTRASONIC_H_

#include "../MCAL/std_types.h"
#include "../MCAL/gpio.h"



#define ULTRASONIC_TRIGGER_port_id PORTD_ID
#define ULTRASONIC_ECHO_port_id    PORTD_ID
#define ULTRASONIC_ECHO_pin_id     PIN6_ID
#define ULTRASONIC_TRIGGER_pin_id  PIN7_ID




void Ultrasonic_init(void);

void Ultrasonic_Triger(void);

uint16 Ultrasonic_readDistance(void);

void Ultrasonic_edgeProcessing(void);



#endif /* HAL_ULTRASONIC_H_ */
