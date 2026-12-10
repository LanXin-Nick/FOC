#ifndef __ENCODER_H
#define __ENCODER_H

#include "stdint.h"
typedef struct
{
  uint8_t rx_data[3]; // SPI接收数据
  uint8_t tx_data[3]; // SPI发送数据
  uint16_t origin_adc_value; // 原始ADC值
  uint16_t motor_zero_adc_value; // 电机0度位置ADC值
  float encoder_angle; // 编码器角度，单位rad
  float mechanical_angle; // 机械角度，单位rad
  float rotor_angle; // 转子电角度，单位rad
}encoder_t;

void Encoder_Update(encoder_t *encoder, uint32_t adc_value);
#endif