#ifndef __MANAGER_H
#define __MANAGER_H

#include "stdint.h"
#include "config.h"

typedef struct
{
  uint8_t u_tx_buf[UART2_TX_LENGTH];
  uint8_t u_rx_buf[UART2_RX_LENGTH];
  uint8_t led_state;
  uint8_t mt6701_rx_data[3];
  uint8_t mt6701_tx_data[3];
  float encoder_angle;
  float motor_logic_angle;
}u_foc_t;

#endif
