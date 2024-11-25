
#ifndef INC_PID_H_
#define INC_PID_H_

#include "main.h"


typedef struct{
	uint32_t last_ts; //last time the control action was computed
	float set_point;
	float integral_error;
	float last_error;
	float k_p;
	float k_i;
	float k_d;
	float max_output;
	float min_output;

}PID_t;

extern PID_t PID_handler;

/**
 * @brief Sructure constructor, initialize PID handler provided
 * as input in order to make it usable.
 *
 * @param 	*p       	  Pointer to PID handler
 * @param 	k_p	  		  Constant kp to be set
 * @param 	k_i	  		  Constant ki to be set
 * @param 	k_d	  		  Constant kd to be set
 * @param 	min_out	  	  Minimum output allowed
 * @param 	max_out	  	  Maximum output allowed
 * @return  void
 */
void pid_init(PID_t *p, float k_p, float k_i, float k_d, float min_out, float max_out);

/**
 * @brief Compute control action.
 *
 * @param 	*p       	  Pointer to PID handler
 * @param 	est_output	  Estimation of current output
 * @return  float     	  Control action
 */
float pid_compute_control_action(PID_t *p, float est_output);

/**
 * @brief Set PID setpoint.
 *
 * @param 	*p       	  Pointer to PID handler
 * @param 	setpoint	  Setpoint to be set
 * @return  void
 */
void pid_set_setpoint(PID_t *p, float setpoint);

/**
 * @brief Get current PID setpoint.
 *
 * @param   *p       	  Pointer to PID handler
 * @return  float     	  PID's current setpoint
 */
float pid_get_setpoint(PID_t *p);

/**
 * @brief Get current PID error.
 *
 * @param   *p       	  Pointer to PID handler
 * @return  float     	  PID's current error
 */
float pid_get_error(PID_t *p);

#endif /* INC_PID_H_ */
