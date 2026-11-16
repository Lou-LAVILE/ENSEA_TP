/*
 * utils.c
 *
 *  Created on: 15 nov. 2026
 *      Author: redwo
 */


#include "main.h"
#include "utils.h"
#include "fonts.h"
#include "ssd1315.h"
#include "encoder.h"
#include "stepperMotor.h"

int32_t last_mesure;

void aff_mesure(int32_t mesure){
	char buffer[100];
	ssd1315_Clear(SSD1315_COLOR_BLACK);
	sprintf(buffer, "encoder : %d", mesure);

	ssd1315_Draw_String(0, 0, buffer, &Font_7x10);

	ssd1315_Refresh();
}

void setup(){
	printf("Hello world\r\n");

	ssd1315_Init();
	ssd1315_Clear(SSD1315_COLOR_BLACK);

	char buffer[100];
	ssd1315_Clear(SSD1315_COLOR_BLACK);
	sprintf(buffer, "Hello world");

	ssd1315_Draw_String(0, 0, buffer, &Font_7x10);

	ssd1315_Refresh();

	encoder_init(&htim2, -8, 8);
	int32_t mesure = encoder_read();
	printf("encoder : %d\r\n", mesure);
	aff_mesure(mesure);
	last_mesure = mesure;

	init_stepper(&htim3, htim3.Channel,
			STEPPER_DIR_GPIO_Port, STEPPER_DIR_Pin,
			STEPPER_MS1_GPIO_Port, STEPPER_MS1_Pin,
			STEPPER_MS1_GPIO_Port, STEPPER_MS1_Pin,
			STEPPER_MS1_GPIO_Port, STEPPER_ENN_Pin);


}

void loop(){
	int32_t mesure = encoder_read();
	//printf("encoder : %d\r\n", mesure);
	if(last_mesure!=mesure){
		aff_mesure(mesure);
		launch_stepper(mesure);
	}
	last_mesure = mesure;
}
