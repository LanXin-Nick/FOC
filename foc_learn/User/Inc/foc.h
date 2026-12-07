#ifndef __FOC_H
#define __FOC_H

#include "stdint.h"

/**
 * @brief  FOC控制器模型结构体
 * @note   该结构体用于存储FOC控制器的相关参数
 */
typedef struct
{
  float udc;//总线电压
  float vd;//d轴电压
  float vq;//q轴电压
  float rotor_angle;//转子电角度
  float valpha;//alpha轴电压
  float vbeta;//beta轴电压
  float vu;//u相电压
  float vv;//v相电压
  float vw;//w相电压
  float v0;//零序电压
  float vu_mod;//u相调制电压
  float vv_mod;//v相调制电压
  float vw_mod;//w相调制电压
  uint16_t pwm_duty_u;//u相占空比
  uint16_t pwm_duty_v;//v相占空比
  uint16_t pwm_duty_w;//w相占空比
  uint16_t pwm_period;//PWM周期
}foc1_model_t;

/**
 * @brief  速度环角度生成器结构体
 */
typedef struct
{
  float acc;//加速度，单位rad/s^2
  float target_speed;//目标速度，单位rad/s
  float dead_diff;//死区差值, 单位rad/s
  float dt;//执行周期，单位s

  float speed_diff;//速度差值，单位rad/s
  float acc_dir;//加速度方向，1为正向加速，-1为反向加速
  float speed_integral;//速度积分值，单位rad/s
  float angle_integral;//角度积分值，单位rad

  float current_speed;//当前速度，单位rad/s
  float current_angle;//当前角度，单位rad
}speed_loop_angle_gen_t;

void FOC1_Model_Init(foc1_model_t *foc_model, float udc, uint16_t pwm_period);
void Reverse_Park(foc1_model_t *foc_model);
void Reverse_Clark(foc1_model_t *foc_model);
void Zero_Sequence_Injection(foc1_model_t *foc_model);
void FOC_Voltage_Control(foc1_model_t *foc_model);
void Speed_Loop_Angle_Gen_Init(speed_loop_angle_gen_t *slag, float acc, float target_speed, float dead_diff, float dt);
void Speed_Loop_Angle_Gen_Update(speed_loop_angle_gen_t *slag);
#endif
