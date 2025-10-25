/*
 * encoder.c
 *
 *  Created on: Oct 24, 2025
 *      Author: jondbaker
 */

#include "encoder.h"

void encoder_update_position(Encoder_t *encoder, uint32_t count) {
	encoder->previous_position = encoder->position;
	encoder->position = ((int16_t) count) / 4;
}
