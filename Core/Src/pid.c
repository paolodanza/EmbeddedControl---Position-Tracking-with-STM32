/*
 * pid.c
 *
 *  Created on: Sep 17, 2024
 *      Author: W
 */

#include "pid.h"
#include "math.h"


PID_t PID_handler;

/*Private functions */
static float pid_get_current_sampling_time(PID_t *p);
void pid_update_ts(PID_t *p);

float p_action, i_action, d_action, error_debug;

void pid_init(PID_t *p, float k_p, float k_i, float k_d, float min_out, float max_out){
	p->k_p = k_p;
	p->k_i = k_i;
	p->k_d = k_d;
	p->integral_error = 0;
	p->last_error = 0;
	p->last_updated_ts = 0;
	p->min_output = min_out;
	p->max_output = max_out;
}

void pid_set_setpoint(PID_t *p, float setpoint){
	p->set_point = setpoint;
}

float pid_get_setpoint(PID_t *p){
	return p->set_point;
}

float pid_compute_control_action(PID_t *p, float est_output, float *est_out_derivative){

	float delta_T;
	float error, integral_error;
	float u; /* Control action */
//	static float last_u;
	float derivative;
	//float alpha = 0.9;
	float k_p = p->k_p;

	error = pid_get_setpoint(p) - est_output; //est output è il valore che leggi dal sensore
		//  posizione manuale - lettura motore automatico

	delta_T = pid_get_current_sampling_time(p); // mi da l'ultimo sampling time

//	if(p->k_d != 0.0){ // se kd è diverso da zero allora calcola la derivata
//		if (est_out_derivative == NULL){ // questa versione del pid ha una derivata filtrata (filtro del primo ordine del tipo estimated.. moving average)
//			derivative =(1-alpha)*(error - p->last_error)/delta_T + alpha * p->d_term/(p->k_d * k_p);
//		}else{
//			derivative =(1-alpha)*(*est_out_derivative) + alpha * p->d_term/(p->k_d * k_p);
//		}
//	}else{
//		derivative = 0;
//	}

	// questa versione del pid ha una derivata non filtrata
	if(delta_T != 0){
		derivative =(error - p->last_error)/delta_T;
	}else{
		derivative = 0;
	}


	integral_error = p->integral_error + delta_T * error; //Potrei usare una qualsiasi integrazione, questo è all'indietro, puoi usare trapezi...

	// kp moltiplica tutto, è una possibile implementazione, fai come vuoi
	u = k_p * (error + p->k_i * integral_error + p->k_d * derivative);

	// per debug
	p->p_term = k_p * error;
	p->i_term = k_p * p->k_i * integral_error;
	p->d_term = k_p * p->k_d * derivative;

	p_action = p->p_term;
	i_action = p->i_term;
	d_action = p->d_term;

	/* Reset Windup */
	if (u < p->min_output){
		u = p->min_output;
	}else if (u > p->max_output){
		u = p->max_output;
	}else{
		/* No windup, integral error can be updated! */
		p->integral_error = integral_error;
	}

//	last_u = u;
	p->last_error = error;
	error_debug = error;
	pid_update_ts(p);

	return u;

}
float pid_get_error(PID_t *p){
	return p->last_error;
}
void pid_update_ts(PID_t *p){
	p->last_updated_ts = HAL_GetTick();
}

static float pid_get_current_sampling_time(PID_t *p){
	return (float)(HAL_GetTick() - p->last_updated_ts)/1000.0;
}
