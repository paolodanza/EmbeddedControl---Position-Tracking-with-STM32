/*
 * a4988.h
 *
 *  Created on: Sep 16, 2024
 *      Author: W
 */
#include <stdio.h>
#include "main.h"

#ifndef STEPPER_A4988_DRIVER_INC_A4988_H_
#define STEPPER_A4988_DRIVER_INC_A4988_H_

#define MM_PER_STEP (float)0.17 // number of MM in one step (full step)
#define STEPS_PER_REV 200 // number of steps in one revolution (full step)
#define MM_PER_REV 34 // number of MM in one rev: MM_PER_STEP*STEPS_PER_REV (full step)

typedef enum{
	STEPPER_CCW, // 0 --> counterclockwise rotation
	STEPPER_CW	 // 1 --> clockwise rotation
}A4988_DIR;

typedef enum{
	STEPPER_OFF, // 0 --> Stepper motor off
	STEPPER_ON	 // 1 --> Stepper motor on
}A4988_STATUS;

typedef struct{
	float position; 	// position of the stepper motor (in MM)
	A4988_DIR direction;
	TIM_HandleTypeDef PWM_tim;	// PWM timer handler
	TIM_HandleTypeDef StepCounter_tim;	// Slave StepCounter timer handler
	uint16_t Dir_Pin;	// DIR Pin
	GPIO_TypeDef *Dir_Port;	// DIR Port
	A4988_STATUS status; // motor status: on / off
} A4988_t;


extern A4988_t Stepper_handler_manual;
extern A4988_t Stepper_handler_auto;


uint8_t Stepper_Init(A4988_t *Stepper, TIM_HandleTypeDef PWM_tim, TIM_HandleTypeDef StepCounter_tim, uint16_t Dir_Pin, GPIO_TypeDef *Dir_Port);

uint8_t Stepper_PerformStepsN(A4988_t *Stepper, uint16_t Nsteps); // performs N steps

uint8_t Stepper_PerformRevsN(A4988_t *Stepper, uint16_t Nrevs); // performs N revs

A4988_DIR Stepper_GetDirection(A4988_t *Stepper);

uint8_t Stepper_SetDirection(A4988_t *Stepper, A4988_DIR direction);

uint8_t Stepper_MoveMM(A4988_t *Stepper, float NewPositionMM); // move towards NewPositionMM

uint8_t Stepper_StartMotor(A4988_t *Stepper);	// starts manually the motor, without specifying number of steps

uint8_t Stepper_StopMotor(A4988_t *Stepper);	// stops the motor

A4988_STATUS Stepper_GetStatus(A4988_t *Stepper);

uint8_t Stepper_SetStatus(A4988_t *Stepper, A4988_STATUS status);

float Stepper_GetPosition(A4988_t *Stepper);

uint8_t Stepper_SetPosition(A4988_t *Stepper, float position);

uint8_t Stepper_UpdatePosition(A4988_t *Stepper, float displacementMM);	// increments/decrements Stepper->position of displacementMM

uint16_t Stepper_GetMMfromCNT(A4988_t *Stepper);	// returns number of MM done since the start of the motor, by reading CNT register of stepper counter timer








#endif /* STEPPER_A4988_DRIVER_INC_A4988_H_ */
