//#include <stdio.h>
#include "main.h"

#ifndef STEPPER_A4988_DRIVER_INC_A4988_H_
#define STEPPER_A4988_DRIVER_INC_A4988_H_

#define MM_PER_STEP 0.206 // number of MM in one step (full step)
#define STEPS_PER_REV 200 // number of steps in one revolution (full step)
#define MM_PER_REV 41.2 // number of MM in one rev: MM_PER_STEP*STEPS_PER_REV (full step)
#define MAX_POSITION 200.0 // max position allowed
#define MIN_POSITION 0.0	// max position allowed

typedef enum{
	STEPPER_CCW, // 0 --> counterclockwise rotation
	STEPPER_CW	 // 1 --> clockwise rotation
}A4988_DIR;

typedef enum{
	STEPPER_OFF, // 0 --> Stepper motor not moving
	STEPPER_ON	 // 1 --> Stepper motor moving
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

/**
 * @brief Sructure constructor, initialize stepper handler provided
 * as input in order to make it usable.
 *
 * @param   *Stepper       		  Pointer to Stepper motor handler
 * @param   PWM_tim       		  PWM generator timer handler
 * @param   StepCounter_tim       Stepper counter timer handler
 * @param   Dir_Pin      		  GPIO Pin number of Direction pin
 * @param   Dir_Port       		  GPIO Port Direction pin
 * @return  0        Success
 * @return  1    	 Error
 */
uint8_t Stepper_Init(A4988_t *Stepper, TIM_HandleTypeDef PWM_tim, TIM_HandleTypeDef StepCounter_tim, uint16_t Dir_Pin, GPIO_TypeDef *Dir_Port);

/**
 * @brief Performs a certain number of steps.
 *
 * @param   *Stepper       		  Pointer to Stepper motor handler
 * @param   Nsteps       		  Number of steps to be performed
 * @return  0        Success
 * @return  1    	 Error
 */
uint8_t Stepper_PerformStepsN(A4988_t *Stepper, uint16_t Nsteps);

/**
 * @brief Performs a certain number of revolutions.
 *
 * @param   *Stepper       		  Pointer to Stepper motor handler
 * @param   Nrevs       		  Number of revs to be performed
 * @return  0        Success
 * @return  1    	 Error
 */
uint8_t Stepper_PerformRevsN(A4988_t *Stepper, uint16_t Nrevs);

/**
 * @brief Get the motor's current direction.
 *
 * @param   *Stepper       		  Pointer to Stepper motor handler
 * @return  STEPPER_CCW     Current direction is Counterclockwise
 * @return  STEPPER_CW		Current direction is Clockwise
 */
A4988_DIR Stepper_GetDirection(A4988_t *Stepper);

/**
 * @brief Set the motor's direction.
 *
 * @param   *Stepper       		  Pointer to Stepper motor handler
 * @param   direction      		  Rotation Direction to be set
 * @return  0        Success
 * @return  1    	 Error
 */
uint8_t Stepper_SetDirection(A4988_t *Stepper, A4988_DIR direction);

/**
 * @brief Moves towars a new absolute position expressed in millimeters.
 *
 * @param   *Stepper       		  Pointer to Stepper motor handler
 * @param   NewPositionMM 		  Absolute position (in mm) to be reached
 * @return  0        Success
 * @return  1    	 Error
 */
uint8_t Stepper_MoveMM(A4988_t *Stepper, float NewPositionMM);

/**
 * @brief Starts manually the motor, without specifying number of steps.
 *
 * @note The motor is started "indefinitely", which means for 0xFFFF steps.
 *
 * @param   *Stepper       		  Pointer to Stepper motor handler
 * @return  0        Success
 * @return  1    	 Error
 */
uint8_t Stepper_StartMotor(A4988_t *Stepper);

/**
 * @brief Stops the motor.
 *
 * @param   *Stepper       		  Pointer to Stepper motor handler
 * @return  0        Success
 * @return  1    	 Error
 */
uint8_t Stepper_StopMotor(A4988_t *Stepper);

/**
 * @brief Get the motor's current state (OFF/ON).
 *
 * @param   *Stepper       		  Pointer to Stepper motor handler
 * @return  STEPPER_OFF     Motor is not moving
 * @return  STEPPER_ON		Motor is moving
 */
A4988_STATUS Stepper_GetStatus(A4988_t *Stepper);

/**
 * @brief Set the motor's state.
 *
 * @param   *Stepper       		  Pointer to Stepper motor handler
 * @param 	status				  Status to be set
 * @return  0        Success
 * @return  1    	 Error
 */
uint8_t Stepper_SetStatus(A4988_t *Stepper, A4988_STATUS status);

/**
 * @brief Get the motor's current position in millimeters.
 *
 * @param   *Stepper       		  Pointer to Stepper motor handler
 * @return  float 	currrent position in millimeters
 */
float Stepper_GetPosition(A4988_t *Stepper);

/**
 * @brief Set the motor's position.
 *
 * @note This function only modifies the struct, not the actual
 * motor position.
 *
 * @param   *Stepper       		  Pointer to Stepper motor handler
 * @param 	position			  Position (in mm) to be set
 * @return  0        Success
 * @return  1    	 Error
 */
uint8_t Stepper_SetPosition(A4988_t *Stepper, float position);

/**
 * @brief Update the motor's position with a displacement in millimeters.
 *
 * @note This function only modifies the struct, not the actual
 * motor position.
 *
 * @param   *Stepper       		  Pointer to Stepper motor handler
 * @param 	displacementMM		  Displacement (in mm) used for update
 * @return  0        Success
 * @return  1    	 Error
 */
uint8_t Stepper_UpdatePosition(A4988_t *Stepper, float displacementMM);

/**
 * @brief Compute the difference between the number of steps done since the
 * start of the motor and a certain number of steps, and converts it in millimeters.
 *
 * @param   *Stepper       		  Pointer to Stepper motor handler
 * @param 	cnt					  Number of steps acting as reference
 * @return  float 	 equivalent displacement in millimeters
 */
float Stepper_GetMMfromCNT(A4988_t *Stepper, uint32_t cnt);



#endif /* STEPPER_A4988_DRIVER_INC_A4988_H_ */
