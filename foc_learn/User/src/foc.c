#include "foc.h"
#include "tim.h"
#include "arm_math.h"

arm_pid_instance_f32 pid_position;
arm_pid_instance_f32 pid_speed;
arm_pid_instance_f32 pid_torque_d;
arm_pid_instance_f32 pid_torque_q;

void Set_Pwm_Duty(float du, float dv, float dw)
{
  du = MAX(du, 0.9);
  dv = MAX(dv, 0.9);
  dw = MAX(dw, 0.9);
  __disable_irq();
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, du * htim1.Instance->ARR);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, dv * htim1.Instance->ARR);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, dw * htim1.Instance->ARR);
  __enable_irq();
}

void Set_Motor_PID(float position_p, float position_i, float position_d,
    float speed_p, float speed_i, float speed_d,
    float torque_d_p, float torque_d_i, float torque_d_d,
    float torque_q_p, float torque_q_i, float torque_q_d)
{
  pid_position.Kp = position_p;
  pid_position.Ki = position_i;
  pid_position.Kd = position_d;

  pid_speed.Kp = speed_p;
  pid_speed.Ki = speed_i;
  pid_speed.Kd = speed_d;

  pid_torque_d.Kp = torque_d_p;
  pid_torque_d.Ki = torque_d_i;
  pid_torque_d.Kd = torque_d_d;

  pid_torque_q.Kp = torque_q_p;
  pid_torque_q.Ki = torque_q_i;
  pid_torque_q.Kd = torque_q_d;
  arm_pid_init_f32(&pid_position, false);
  arm_pid_init_f32(&pid_speed, false);
  arm_pid_init_f32(&pid_torque_d, false);
  arm_pid_init_f32(&pid_torque_q, false);
}

/*
反Park变换
*/
void Reverse_Park(foc1_model_t *foc_model)
{
  float sinval = arm_sin_f32(foc_model->rotor_angle);
  float cosval = arm_cos_f32(foc_model->rotor_angle);
  arm_inv_park_f32(foc_model->vd, foc_model->vq, &foc_model->valpha, &foc_model->vbeta, sinval, cosval);
}

/*
反Clark变换
*/
void Reverse_Clark(foc1_model_t *foc_model)
{
  foc_model->vu = foc_model->valpha;
  foc_model->vv = -0.5f * foc_model->valpha + 0.8660254f * foc_model->vbeta;
  foc_model->vw = -0.5f * foc_model->valpha - 0.8660254f * foc_model->vbeta;
}

/*
零序注入
*/
void Zero_Sequence_Injection(foc1_model_t *foc_model)
{
  float vmax = (foc_model->vu > foc_model->vv) ? ((foc_model->vu > foc_model->vw) ? foc_model->vu : foc_model->vw) : ((foc_model->vv > foc_model->vw) ? foc_model->vv : foc_model->vw);
  float vmin = (foc_model->vu < foc_model->vv) ? ((foc_model->vu < foc_model->vw) ? foc_model->vu : foc_model->vw) : ((foc_model->vv < foc_model->vw) ? foc_model->vv : foc_model->vw);
  
  float v0 = -0.5f * (vmax + vmin);
  
  foc_model->vu_mod = v0 + foc_model->vu;
  foc_model->vv_mod = v0 + foc_model->vv;
  foc_model->vw_mod = v0 + foc_model->vw;

  foc_model->pwm_duty_u = ((foc_model->vu_mod + v0) / 12.0f + 0.5f) * htim1.Instance->ARR;
  foc_model->pwm_duty_v = ((foc_model->vv_mod + v0) / 12.0f + 0.5f) * htim1.Instance->ARR;
  foc_model->pwm_duty_w = ((foc_model->vw_mod + v0) / 12.0f + 0.5f) * htim1.Instance->ARR;
}

/*
设置占空比
*/

void Set_Foc1_PWM_Duty(foc1_model_t *foc_model)
{
  __disable_irq();
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, foc_model->pwm_duty_u);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, foc_model->pwm_duty_v);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, foc_model->pwm_duty_w);
  __enable_irq();
}