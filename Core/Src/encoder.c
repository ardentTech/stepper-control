/*
 * encoder.c
 *
 *  Created on: Oct 24, 2025
 *      Author: jondbaker
 */

#include "encoder.h"

void encoder_update_position(Encoder_t *encoder) {
	int16_t new_position = (int16_t) __HAL_TIM_GET_COUNTER(encoder->timer) / 4;
	if (new_position != encoder->position) {
		encoder->previous_position = encoder->position;
		encoder->position = new_position;
	}
}
