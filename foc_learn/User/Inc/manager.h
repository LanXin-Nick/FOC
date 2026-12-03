#ifndef __MANAGER_H
#define __MANAGER_H

#include "stdint.h"
#include "config.h"

typedef struct
{
  uint8_t u_tx_buf[UART2_TX_LENGTH];
  uint8_t u_rx_buf[UART2_RX_LENGTH];
  uint8_t led_state;
}u_foc_t;

#endif
