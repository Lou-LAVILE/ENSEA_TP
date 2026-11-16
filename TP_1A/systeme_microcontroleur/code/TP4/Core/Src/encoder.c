/*
 * encoder.c
 *
 *  Created on: 16 nov. 2026
 *      Author: redwo
 */

#include "main.h"
#include "encoder.h"

static ENCODER encoder;

void encoder_init(TIM_HandleTypeDef * htim_param, int32_t min, int32_t max){
	HAL_TIM_Encoder_Start(htim_param, htim_param->Channel);
	encoder.htim = htim_param;
	encoder.max_value = max;
	encoder.min_value = min;

	encoder.htim->Instance->CNT = 0;
}

int32_t encoder_read(){
	int32_t count = encoder.htim->Instance->CNT;
	if(count>encoder.max_value){
		return encoder.max_value;
	}else if(count<encoder.min_value){
		return encoder.min_value;
	}else{
		return count;
	}
}
