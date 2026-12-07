#ifndef __FOC_H
#define __FOC_H

#include "stdint.h"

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

void FOC1_Model_Init(foc1_model_t *foc_model, float udc, uint16_t pwm_period);
void Reverse_Park(foc1_model_t *foc_model);
void Reverse_Clark(foc1_model_t *foc_model);
void Zero_Sequence_Injection(foc1_model_t *foc_model);
void FOC_Voltage_Control(foc1_model_t *foc_model);
#endif
