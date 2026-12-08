#include "work.h"
#include "tim.h"
#include "hardware_driver.h"

u_foc_t ufoc;

/**
 * @brief  设备初始化
 */
void Device_Init(void)
{
    memset(&ufoc, 0, sizeof(u_foc_t));
    ufoc.motor_control_type = FOC_TYPE_SPEED_LOOP;
    Start_Magnetic_Encoder_Read();
    HAL_Delay(10); // 等待磁编码器mt6701上电稳定，避免读取到错误数据
    ufoc.rotor_zero_angle = ufoc.encoder_angle; // 将当前编码器角度作为转子零度偏移值
    FOC1_Model_Init(&ufoc.foc1_model, UDC, htim1.Instance->ARR); // 初始化FOC控制器，总线电压12V,PWM周期htim1.Instance->ARR
    Speed_Loop_Angle_Gen_Init(&ufoc.speed_loop, 50, 0, 0.0001, FOC_DT);
}

/**
 * @brief  电机运行
 */
void Motor_Run(void)
{
    switch (ufoc.motor_control_type)
    {
    case FOC_TYPE_CLOSE:
        /* 关闭FOC控制逻辑 */
        break;

    case FOC_TYPE_OPEN_LOOP:
        /* 开环控制逻辑 */
        ufoc.foc1_model.vd = 0;
        ufoc.foc1_model.vq = 5;

        ufoc.foc1_model.rotor_angle += 0.04;

        if (ufoc.foc1_model.rotor_angle > 2 * PI)
        {
          ufoc.foc1_model.rotor_angle -= 2 * PI;
        }
        FOC_Voltage_Control(&ufoc.foc1_model);
        Set_Timer1_Channel_PWM_Duty(ufoc.foc1_model.pwm_duty_u, ufoc.foc1_model.pwm_duty_v, ufoc.foc1_model.pwm_duty_w);
        break;

    case FOC_TYPE_SPEED_LOOP:
        /* 速度闭环控制逻辑 */
        Speed_Loop_Angle_Gen_Init(&ufoc.speed_loop, ufoc.speed_loop.acc, ufoc.speed_loop.target_speed, 0.0001, FOC_DT);
        Speed_Loop_Angle_Gen_Update(&ufoc.speed_loop);
        ufoc.foc1_model.rotor_angle = ufoc.speed_loop.current_angle;
//        ufoc.foc1_model.vd = 0;
//        ufoc.foc1_model.vq = 1;
        FOC_Voltage_Control(&ufoc.foc1_model);
        Set_Timer1_Channel_PWM_Duty(ufoc.foc1_model.pwm_duty_u, ufoc.foc1_model.pwm_duty_v, ufoc.foc1_model.pwm_duty_w);
        break;

    case FOC_TYPE_CURRENT_LOOP:
        /* 电流闭环控制逻辑 */

        break;

    case FOC_TYPE_POSITION_LOOP:
        /* 位置闭环控制逻辑 */
        break;

    default:
        break;
    }
}