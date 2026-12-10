#include "vofa.h"
#include "usart.h"
#include "work.h"

vofa_data_t vofadata;

void Send_Vofa_Data(void)
{
  if (vofadata.tx_busy)
  {
    if (huart2.gState == HAL_UART_STATE_READY)
    {
      vofadata.tx_busy = 0; // 上次发送异常中止（如DMA错误），恢复发送
    }
    return; // 上一帧还没发送完成，本次不发送，避免覆盖 DMA 正在发送的数据
  }

  vofadata.cn_data_buf[0] = ufoc.encoder.encoder_angle;//ufoc.foc1_model.rotor_angle;
  vofadata.cn_data_buf[1] = ufoc.encoder.mechanical_angle;//ufoc.foc1_model.valpha;
  vofadata.cn_data_buf[2] = ufoc.encoder.rotor_angle;//ufoc.foc1_model.vbeta;
  vofadata.cn_data_buf[3] = ufoc.foc1_model.vu;
  vofadata.cn_data_buf[4] = ufoc.foc1_model.vv;
  vofadata.cn_data_buf[5] = ufoc.foc1_model.vw;
  vofadata.cn_data_buf[6] = ufoc.foc1_model.vu_mod;
  vofadata.cn_data_buf[7] = ufoc.encoder.origin_adc_value;
  vofadata.cn_data_buf[8] = ufoc.encoder.motor_zero_adc_value;

  memcpy(vofadata.byte_data_buf, vofadata.cn_data_buf, VOFA_CHANNEL_NUM * 4);
  vofadata.byte_data_buf[VOFA_DATA_LEN - 4] = 0x00;
  vofadata.byte_data_buf[VOFA_DATA_LEN - 3] = 0x00;
  vofadata.byte_data_buf[VOFA_DATA_LEN - 2] = 0x80;
  vofadata.byte_data_buf[VOFA_DATA_LEN - 1] = 0x7F;

  vofadata.tx_busy = 1;
  if (HAL_UART_Transmit_DMA(&huart2, vofadata.byte_data_buf, VOFA_DATA_LEN) != HAL_OK)
  {
    vofadata.tx_busy = 0; // 启动失败（串口正忙），允许下次重发
  }
}

// 串口2 DMA 发送完成（最后一个字节已移出）后才会进入此回调
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == USART2)
  {
    vofadata.tx_busy = 0;
  }
}