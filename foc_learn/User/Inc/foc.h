#ifndef __FOC_H
#define __FOC_H

#include "Include.h"

void Set_Pwm_Duty(float du, float dv, float dw);

void Set_Motor_PID(float position_p, float position_i, float position_d,
    float speed_p, float speed_i, float speed_d,
    float torque_d_p, float torque_d_i, float torque_d_d,
    float torque_q_p, float torque_q_i, float torque_q_d);

void Reverse_Park(foc1_model_t *foc_model);
void Reverse_Clark(foc1_model_t *foc_model);
void Zero_Sequence_Injection(foc1_model_t *foc_model);
void Set_Foc1_PWM_Duty(foc1_model_t *foc_model);
#endif
