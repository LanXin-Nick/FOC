#include "encoder.h"
#include "math.h"
#include "config.h"

void Encoder_Update(encoder_t *encoder, uint32_t adc_value)
{
    encoder->origin_adc_value = adc_value;
    encoder->encoder_angle = _2PI * encoder->origin_adc_value / ENCODER_ADC_RANGE; // 计算编码器角度，单位rad

    uint32_t temp = (encoder->origin_adc_value - encoder->motor_zero_adc_value + ENCODER_ADC_RANGE) % ENCODER_ADC_RANGE;
    encoder->mechanical_angle = (float)temp / (float)ENCODER_ADC_RANGE * _2PI; // 计算机械角度，单位rad
    encoder->rotor_angle = fmodf(encoder->mechanical_angle * POLE_PAIRS, _2PI); // 计算转子电角度，单位rad
}