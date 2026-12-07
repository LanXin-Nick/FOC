#ifndef __HARDWARE_DRIVER_H
#define __HARDWARE_DRIVER_H

#include "stdint.h"

void Start_Magnetic_Encoder_Read(void);
void Stop_Magnetic_Encoder_Read(void);
void Start_Timer1_Channel_PWM(void);
void Stop_Timer1_Channel_PWM(void);
void Start_Timer3_Interrupt(void);
void Stop_Timer3_Interrupt(void);
void Start_ADC_Sample_Channel(void);
void Stop_ADC_Sample_Channel(void);
void Start_ADC_Calibration(void);
void Set_Timer1_Channel_PWM_Duty(uint16_t duty_u, uint16_t duty_v, uint16_t duty_w);
void Hardware_Driver_Init(void);
#endif