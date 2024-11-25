

#include "pid.h"
#include "math.h"


PID_t PID_handler;

void pid_init(PID_t *p, float k_p, float k_i, float k_d, float min_out, float max_out){
	p->k_p = k_p;
	p->k_i = k_i;
	p->k_d = k_d;
	p->integral_error = 0;
	p->last_error = 0;
	p->last_ts = 0;
	p->min_output = min_out;
	p->max_output = max_out;
}



float pid_compute_control_action(PID_t *p, float est_output){

	float delta_T;
	float error, integral_error;
	float u;
	float derivative;

	error = pid_get_setpoint(p) - est_output;
		//  manual motor position - auto motor position (sensor reading)

	delta_T =(float)(HAL_GetTick() - p->last_ts)/1000.0;

	// compute derivative error
	if(delta_T != 0){
		derivative =(error - p->last_error)/delta_T;
	}else{
		derivative = 0;
	}

	// compute integral error
	integral_error = p->integral_error + delta_T * error;

	// compute control action
	u = p->k_p * error + p->k_i * integral_error + p->k_d * derivative;

	// Anti Wind-up
	if (u < p->min_output){
		u = p->min_output;
	}else if (u > p->max_output){
		u = p->max_output;
	}else{
		// no Wind-up
		p->integral_error = integral_error;
	}

	p->last_error = error;
	p->last_ts = HAL_GetTick();

	return u;

}

void pid_set_setpoint(PID_t *p, float setpoint){
	p->set_point = setpoint;
}

float pid_get_setpoint(PID_t *p){
	return p->set_point;
}

float pid_get_error(PID_t *p){
	return p->last_error;
}
