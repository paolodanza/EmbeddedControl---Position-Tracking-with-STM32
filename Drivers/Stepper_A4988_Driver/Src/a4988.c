#include "../Inc/a4988.h"


extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim3;

A4988_t Stepper_handler_manual;
A4988_t Stepper_handler_auto;
HAL_TIM_ChannelStateTypeDef  pwm_state = 0;

uint8_t Stepper_Init(A4988_t *Stepper, TIM_HandleTypeDef PWM_tim, TIM_HandleTypeDef StepCounter_tim, uint16_t Dir_Pin, GPIO_TypeDef *Dir_Port){
	uint8_t error = 0;

	// Sanity check
	if(Stepper == NULL || Dir_Port == NULL){
		error = 1;
		return error;
	}
	Stepper -> direction = STEPPER_CCW;
	Stepper -> position = 0;
	Stepper -> PWM_tim = PWM_tim;
	Stepper -> StepCounter_tim = StepCounter_tim;
	Stepper -> Dir_Pin = Dir_Pin;
	Stepper -> Dir_Port = Dir_Port;
	Stepper -> status = STEPPER_OFF;
	HAL_GPIO_WritePin(Stepper->Dir_Port, Stepper->Dir_Pin, Stepper->direction);

	return error;

}

uint8_t Stepper_PerformStepsN(A4988_t *Stepper, uint16_t Nsteps){
	uint8_t error = 0;

	// Sanity check
	if(Stepper == NULL){
		error = 1;
		return error;
	}

	__HAL_TIM_SET_PRESCALER(&(Stepper->StepCounter_tim),0);
	__HAL_TIM_SET_AUTORELOAD(&(Stepper->StepCounter_tim),Nsteps);
	Stepper->StepCounter_tim.Instance->EGR = TIM_EGR_UG;

	if(HAL_TIM_PWM_Start(&(Stepper->PWM_tim), TIM_CHANNEL_1) != HAL_OK){
		error = 1;
	}else{
		Stepper_SetStatus(Stepper, STEPPER_ON);
		error = 0;
	}
	return error;
}

uint8_t Stepper_PerformRevsN(A4988_t *Stepper, uint16_t Nrevs){
	uint8_t error = 0;
	uint16_t Nsteps;

	// Sanity check
	if(Stepper == NULL){
		error = 1;
		return error;
	}

	Nsteps = Nrevs*STEPS_PER_REV;
	error |= Stepper_PerformStepsN(Stepper, Nsteps);

	return error;
}

A4988_DIR Stepper_GetDirection(A4988_t *Stepper){
	uint8_t error;

	// Sanity check
	if(Stepper == NULL){
		error = 1;
	}
	return Stepper->direction;
}

uint8_t Stepper_SetDirection(A4988_t *Stepper, A4988_DIR direction){
	uint8_t error = 0;

	// Sanity check
	if(Stepper == NULL){
		error = 1;
		return error;
	}

	Stepper -> direction = direction;
	HAL_GPIO_WritePin(Stepper->Dir_Port, Stepper->Dir_Pin, direction);
	return error;
}

uint8_t Stepper_MoveMM(A4988_t *Stepper, float NewPositionMM){
	uint8_t error = 0;
	uint16_t Nsteps = 0;

	// Sanity check
	if(Stepper == NULL){
		error = 1;
		return error;
	}

	// check if new position is on the right or the left of the current position, and
	// also greater than MM per step: if so, movement is performed.
	if (NewPositionMM - Stepper -> position > MM_PER_STEP){
		Nsteps = (uint16_t)((NewPositionMM - Stepper->position)/MM_PER_STEP);
		error |= Stepper_SetDirection(Stepper, STEPPER_CW);
		error |= Stepper_PerformStepsN(Stepper, Nsteps);
	}else if(Stepper -> position - NewPositionMM > MM_PER_STEP){
		Nsteps = (uint16_t)((Stepper->position - NewPositionMM)/MM_PER_STEP);
		error |= Stepper_SetDirection(Stepper, STEPPER_CCW);
		error |= Stepper_PerformStepsN(Stepper, Nsteps);
	}
	return error;

}

uint8_t Stepper_StartMotor(A4988_t *Stepper){
	uint8_t error = 0;

	// Sanity check
	if(Stepper == NULL){
		error = 1;
		return error;
	}
	// set slave timer's ARR at maximum value, in order to trigger the interrupt
	// which stops the motor in a long time
	__HAL_TIM_SET_PRESCALER(&(Stepper->StepCounter_tim),0);
	__HAL_TIM_SET_AUTORELOAD(&(Stepper->StepCounter_tim),0XFFFF);
	Stepper->StepCounter_tim.Instance->EGR = TIM_EGR_UG;

	if(HAL_TIM_PWM_Start(&(Stepper->PWM_tim), TIM_CHANNEL_1) != HAL_OK){
		error = 1;
	}
	Stepper_SetStatus(Stepper, STEPPER_ON);
	return error;
}

uint8_t Stepper_StopMotor(A4988_t *Stepper){
	uint8_t error = 0;

	// Sanity check
	if(Stepper == NULL){
		error = 1;
		return error;
	}

	if(HAL_TIM_PWM_Stop(&(Stepper->PWM_tim), TIM_CHANNEL_1) != HAL_OK){
		error = 1;
	}
	Stepper_SetStatus(Stepper, STEPPER_OFF);

	return error;
}

A4988_STATUS Stepper_GetStatus(A4988_t *Stepper){
	uint8_t error = 0;

	// Sanity check
	if(Stepper == NULL){
		error = 1;
	}
	return Stepper->status;
}

uint8_t Stepper_SetStatus(A4988_t *Stepper, A4988_STATUS status){
	uint8_t error = 0;

	// Sanity check
	if(Stepper == NULL){
		error = 1;
		return error;
	}

	Stepper->status = status;
	return error;

}

float Stepper_GetPosition(A4988_t *Stepper){
	uint8_t error = 0;

	// Sanity check
	if(Stepper == NULL){
		error = 1;
	}
	return Stepper->position;
}

uint8_t Stepper_SetPosition(A4988_t *Stepper, float position){
	uint8_t error = 0;

	// Sanity check
	if(Stepper == NULL){
		error = 1;
		return error;
	}
	Stepper->position = position;
	return error;
}

uint8_t Stepper_UpdatePosition(A4988_t *Stepper, float displacementMM){
	uint8_t error = 0;

	// Sanity check
	if(Stepper == NULL){
		error = 1;
		return error;
	}
	if (Stepper_GetDirection(Stepper) == STEPPER_CW){
		Stepper->position += (uint16_t)displacementMM;
	}else{ // Stepper -> direction == CCW
		Stepper->position -= (uint16_t)displacementMM;
	}
	return error;
}


float Stepper_GetMMfromCNT(A4988_t *Stepper, uint32_t cnt){
 uint8_t error = 0;
 if(Stepper == NULL){
  error = 1;
  return error;
 }

 return ((Stepper->StepCounter_tim.Instance->CNT - cnt) * MM_PER_STEP);
}


