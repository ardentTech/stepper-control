/*
 * encoder.h
 *
 *  Created on: Oct 24, 2025
 *      Author: jondbaker
 */

#ifndef INC_ENCODER_H_
#define INC_ENCODER_H_

#include "stm32c0xx_nucleo.h"

typedef struct {
	int16_t position;
	int16_t previous_position;
	int16_t speed;
	TIM_HandleTypeDef *timer;
} Encoder_t;

void encoder_update_position(Encoder_t *encoder);

#endif /* INC_ENCODER_H_ */
