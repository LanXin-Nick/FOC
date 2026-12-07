#ifndef __MANAGER_H
#define __MANAGER_H

#include "stdint.h"
#include "config.h"

typedef enum
{
  FOC_TYPE_CLOSE = 0,
  FOC_TYPE_SPEED,
  FOC_TYPE_CURRENT,
  FOC_TYPE_POSITION
}u_foc_type;

typedef struct
{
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
}foc1_model_t;

typedef struct
{
  u_foc_type motor_control_type;
  uint8_t u_tx_buf[UART2_TX_LENGTH];
  uint8_t u_rx_buf[UART2_RX_LENGTH];
  uint8_t led_state;
  uint8_t mt6701_rx_data[3];
  uint8_t mt6701_tx_data[3];
  float encoder_angle;//磁编码器角度
  float motor_logic_angle;
  float rotor_zero_angle;// 转子零度偏移值
  float rotor_logic_angle;//转子电角度
  float position;        // 目标角度，单位rad
  float speed;           // 目标速度，单位rad/s
  float torque_norm_d;   // 目标d轴强度，0~1
  float torque_norm_q;   // 目标q轴强度，0~1
  float max_speed;       // 串级控制时的最大速度，单位rad/s
  float max_torque_norm; // 串级控制时的最大q轴力矩，0~1
  foc1_model_t foc1_model;
}u_foc_t;

#endif
