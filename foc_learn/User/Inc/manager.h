#ifndef __MANAGER_H
#define __MANAGER_H

#include "stdint.h"
#include "config.h"
#include "foc.h"

typedef enum
{
  FOC_TYPE_CLOSE = 0,//关闭FOC控制
  FOC_TYPE_OPEN_LOOP,//开环控制
  FOC_TYPE_SPEED_LOOP,//速度闭环控制
  FOC_TYPE_CURRENT_LOOP,//电流闭环控制
  FOC_TYPE_POSITION_LOOP,//位置闭环控制
}u_foc_type;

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
  speed_loop_angle_gen_t speed_loop;
}u_foc_t;

#endif
