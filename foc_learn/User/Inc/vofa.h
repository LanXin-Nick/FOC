#ifndef __VOFA_H
#define __VOFA_H

#include "Include.h"

#define VOFA_CHANNEL_NUM  9
#define VOFA_DATA_LEN    (VOFA_CHANNEL_NUM * 4 + 4)

typedef struct
{
  float cn_data_buf[VOFA_CHANNEL_NUM];
  uint8_t byte_data_buf[VOFA_DATA_LEN];
  volatile uint8_t tx_busy; // 1:串口2 DMA 正在发送，上一帧还没发完
}vofa_data_t;

extern vofa_data_t vofadata;

void Send_Vofa_Data(void);
#endif