/*
 * stepper.h
 *
 *  Created on: Oct 10, 2025
 *      Author: jondbaker
 */

#ifndef STEPPER_H_
#define STEPPER_H_

#include "stm32c031xx.h"

#define PHASES 4

typedef enum {
	CW = 0,
	CCW,
} Direction_t;

typedef enum {
	FULL_DRIVE = 0,
	HALF_DRIVE,
	WAVE_DRIVE
} DriveMode_t;

typedef struct {
	GPIO_TypeDef *port;
	uint16_t pin;
} Phase_t;

typedef struct Stepper_t {
	Direction_t direction;
	DriveMode_t drive_mode;
	uint8_t next_step;
	Phase_t phases[PHASES];
	int16_t position;
	int16_t previous_position;
	int16_t speed;
} Stepper_t;

void stepper_step(Stepper_t *stepper);
void stepper_reverse(Stepper_t * stepper);

#endif /* STEPPER_H_ */
