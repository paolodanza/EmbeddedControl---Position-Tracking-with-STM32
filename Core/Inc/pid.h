/*
 * pid.h
 *
 *  Created on: Sep 17, 2024
 *      Author: W
 */

#ifndef INC_PID_H_
#define INC_PID_H_

#include "main.h"


typedef struct{
	uint32_t last_updated_ts; //ultima volta che ho fatto l'update
	float set_point;
	float integral_error;	// me lo devo per forza ricordare? Si perchè è una somma di errori
	float last_error;		// questo mi serve per la parte derivativa
	float k_p;
	float k_i;
	float k_d;
	float max_output;
	float min_output;
	//float neg_deadzone;	Queste togliamole perchè sono più complicate
	//float pos_deadzone;
	/* For debugging */
	float p_term;
	float i_term;
	float d_term;

}PID_t;

extern PID_t PID_handler;

void pid_init(PID_t *p, float k_p, float k_i, float k_d, float min_out, float max_out);
void pid_set_setpoint(PID_t *p, float setpoint);
float pid_get_setpoint(PID_t *p);
float pid_compute_control_action(PID_t *p, float est_output, float *est_out_derivative);
float pid_get_error(PID_t *p);
void pid_update_ts(PID_t *p);

#endif /* INC_PID_H_ */
