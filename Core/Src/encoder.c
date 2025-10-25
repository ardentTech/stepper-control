/*
 * encoder.c
 *
 *  Created on: Oct 24, 2025
 *      Author: jondbaker
 */

#include "encoder.h"

void encoder_update_position(Encoder_t *encoder) {
	encoder->previous_position = encoder->position;
	encoder->position = ((int16_t) __HAL_TIM_GET_COUNTER(encoder->timer)) / 2; // TODO dig into the divisor
}
