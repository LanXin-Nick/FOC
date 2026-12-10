#ifndef __MANAGER_H
#define __MANAGER_H

#include "stdint.h"
#include "config.h"
#include "foc.h"
#include "encoder.h"
#include "td_trcaker.h"

typedef enum
{
  FOC_TYPE_CLOSE = 0,//关闭FOC控制
  FOC_TYPE_GET_ZERO,//获取电机零点位置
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
  uint32_t time_count;
  encoder_t encoder;
  foc1_model_t foc1_model;
  speed_loop_angle_gen_t speed_loop;
  td_tracker_t td_tracker;
}u_foc_t;

#endif
