/*
 * stepper.c
 *
 *  Created on: Oct 10, 2025
 *      Author: jondbaker
 */

#include <stdint.h>
#include "stepper.h"

#define GPIOAEN (1U<<0)
#define GPIOBEN (1U<<1)
#define FULL_DRIVE_STEPS 4
#define WAVE_DRIVE_STEPS 4
#define HALF_DRIVE_STEPS 8

static void set_next_step(Stepper_t *stepper, uint8_t max_steps);
static void step_with_state(Stepper_t *stepper, uint8_t step[4]);
static void step_full_drive(Stepper_t *stepper);
static void step_half_drive(Stepper_t *stepper);
static void step_wave_drive(Stepper_t *stepper);

static const uint8_t FULL_DRIVE_PATTERN[FULL_DRIVE_STEPS][PHASES] = {
		{1, 1, 0, 0},
		{0, 1, 1, 0},
		{0, 0, 1, 1},
		{1, 0, 0, 1},
};
static const uint8_t HALF_DRIVE_PATTERN[HALF_DRIVE_STEPS][PHASES] = {
		{1, 0, 0, 1},
		{1, 0, 0, 0},
		{1, 1, 0, 0},
		{0, 1, 0, 0},
		{0, 1, 1, 0},
		{0, 0, 1, 0},
		{0, 0, 1, 1},
		{0, 0, 0, 1},
};
static const uint8_t WAVE_DRIVE_PATTERN[WAVE_DRIVE_STEPS][PHASES] = {
		{1, 0, 0, 0},
		{0, 1, 0, 0},
		{0, 0, 1, 0},
		{0, 0, 0, 1},
};

// TODO pass in phases to configure GPIOs
void stepper_init(void) {
	// enable clock access to GPIOA
	RCC->IOPENR |= GPIOAEN;

	// PA0
	GPIOA->MODER |= (1U<<0);
	GPIOA->MODER &= ~(1U<<1);

	// PA1
	GPIOA->MODER |= (1U<<2);
	GPIOA->MODER &= ~(1U<<3);

	// PA4
	GPIOA->MODER |= (1U<<8);
	GPIOA->MODER &= ~(1U<<9);

	// enable clock access to GPIOB
	RCC->IOPENR |= GPIOBEN;
	// PB1
	GPIOB->MODER |= (1U<<2);
	GPIOB->MODER &= ~(1U<<3);
}

static void step_full_drive(Stepper_t *stepper) {
	step_with_state(stepper, FULL_DRIVE_PATTERN[stepper->next_step]);
	set_next_step(stepper, FULL_DRIVE_STEPS);
}

static void step_half_drive(Stepper_t *stepper) {
	step_with_state(stepper, HALF_DRIVE_PATTERN[stepper->next_step]);
	set_next_step(stepper, HALF_DRIVE_STEPS);
}

static void step_wave_drive(Stepper_t *stepper) {
	step_with_state(stepper, WAVE_DRIVE_PATTERN[stepper->next_step]);
	set_next_step(stepper, WAVE_DRIVE_STEPS);
}

static void set_next_step(Stepper_t *stepper, uint8_t max_steps) {
	if (stepper->direction == CW) {
		stepper->next_step = (stepper->next_step == max_steps - 1) ? 0 : stepper->next_step + 1;
	} else {
		stepper->next_step = (stepper->next_step == 0) ? max_steps - 1 : stepper->next_step - 1;
	}
}

static void step_with_state(Stepper_t *stepper, uint8_t step[4]) {
	for (uint8_t i = 0; i < PHASES; i++) {
		if (step[i] == 1) {
			stepper->phases[i].port->BSRR |= (1U << stepper->phases[i].pin);
		} else {
			stepper->phases[i].port->BSRR |= (1U << (stepper->phases[i].pin + 16));
		}
	}
}

void stepper_step(Stepper_t *stepper) {
	switch(stepper->drive_mode) {
	case FULL_DRIVE:
		step_full_drive(stepper);
		break;
	case HALF_DRIVE:
		step_half_drive(stepper);
		break;
	case WAVE_DRIVE:
		step_wave_drive(stepper);
		break;
	}
}

void stepper_toggle_direction(Stepper_t *stepper) {
	if (stepper->direction == CW) {
		stepper->direction = CCW;
	} else {
		stepper->direction = CW;
	}
}
