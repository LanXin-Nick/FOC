#include "hardware_driver.h"
#include "spi.h"
#include "tim.h"
#include "adc.h"
#include "work.h"

/**
 * @brief  启动磁编码器读取
 * @param  无
 * @retval 无
 * @note   重启时检查返回值：如果上一次传输的 DMA 句柄还没释放（HAL_BUSY）或出错，
 *         HAL_SPI_TransmitReceive_DMA() 会把 SPI 留在 BUSY_TX_RX 状态且不产生任何回调，
 *         链式读取就永久停止。这里用 HAL_SPI_Abort() 清掉残留的 DMA/SPI 状态后重试一次。
 */
void Start_Magnetic_Encoder_Read(void)
{
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET); // 磁编码器mt6701 SPI的片选引脚拉低，开始读取

  if (HAL_SPI_TransmitReceive_DMA(&hspi1, ufoc.encoder.tx_data, ufoc.encoder.rx_data, 3) != HAL_OK)
  {
    HAL_SPI_Abort(&hspi1);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive_DMA(&hspi1, ufoc.encoder.tx_data, ufoc.encoder.rx_data, 3);
  }
}

/**
 * @brief  停止磁编码器读取
 * @param  无
 * @retval 无
 */
void Stop_Magnetic_Encoder_Read(void)
{
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET); // 磁编码器mt6701 SPI的片选引脚拉高，停止读取
}

/**
 * @brief  启动定时器1三路pwm
 * @param  无
 * @retval 无
 */
void Start_Timer1_Channel_PWM(void)
{
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
}

/**
 * @brief  停止定时器1三路pwm
 * @param  无
 * @retval 无
 */
void Stop_Timer1_Channel_PWM(void)
{
  HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);
  HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);
  HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_3);
}

/**
 * @brief  启动定时器3中断
 * @param  无
 * @retval 无
 */
void Start_Timer3_Interrupt(void)
{
  HAL_TIM_Base_Start_IT(&htim3);
}

/**
 * @brief  停止定时器3中断
 * @param  无
 * @retval 无
 */
void Stop_Timer3_Interrupt(void)
{
  HAL_TIM_Base_Stop_IT(&htim3);
}

/**
 * @brief  启动ADC校准
 * @param  无
 * @retval 无
 */
void Start_ADC_Calibration(void)
{
  HAL_ADCEx_Calibration_Start(&hadc1);
  HAL_ADCEx_Calibration_Start(&hadc2);
}

/**
 * @brief  启动ADC采样通道
 * @param  无
 * @retval 无
 */
void Start_ADC_Sample_Channel(void)
{
  HAL_ADCEx_InjectedStart_IT(&hadc1);
  HAL_ADCEx_InjectedStart(&hadc2);
}

/**
 * @brief  停止ADC采样通道
 * @param  无
 * @retval 无
 */
void Stop_ADC_Sample_Channel(void)
{
  HAL_ADCEx_InjectedStop_IT(&hadc1);
  HAL_ADCEx_InjectedStop(&hadc2);
}

/**
 * @brief  设置定时器1三路pwm占空比
 * @param  duty_u: u相占空比
 * @param  duty_v: v相占空比
 * @param  duty_w: w相占空比
 * @retval 无
 */
void Set_Timer1_Channel_PWM_Duty(uint16_t duty_u, uint16_t duty_v, uint16_t duty_w)
{
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, duty_u);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, duty_v);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, duty_w);
}

/**
 * @brief  硬件驱动初始化
 * @param  无
 */
void Hardware_Driver_Init(void)
{
  Start_Timer1_Channel_PWM();

  Start_Timer3_Interrupt();

  Start_ADC_Calibration();

  Start_ADC_Sample_Channel();
}