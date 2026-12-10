#ifndef __CONFIG_H
#define __CONFIG_H

#define UART2_RX_LENGTH 100
#define UART2_TX_LENGTH 100
#define PI 3.14159265358979f
#define _2PI 6.28318530717958f
#define deg2rad(a) (PI * (a) / 180)
#define rad2deg(a) (180 * (a) / PI)
#define MOTOR_SPEED_FREQ 930
#define MOTOR_PWM_FREQ 40000
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

// 电路参数：
#define R_SHUNT 0.02           // 电流采样电阻，欧姆
#define OP_GAIN 50             // 运放放大倍数
#define MAX_CURRENT 2          // 最大q轴电流，安培A
#define ADC_REFERENCE_VOLT 3.3 // 电流采样adc参考电压，伏
#define ADC_BITS 12            // ADC精度，bit
#define UDC 12.0f               // 总线电压，伏
#define POLE_PAIRS 7           // 极对数
#define MOTOR_PWM_PERIOD 1800       // 电机PWM周期，htim1.Instance->ARR
#define FOC_HZ 20000.0f           //ADC回调计算得(72000000/2)/1800
#define FOC_DT (1.0f / FOC_HZ)
#define ENCODER_ADC_RANGE 16383
#endif