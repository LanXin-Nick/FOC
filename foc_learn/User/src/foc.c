#include "foc.h"
#include "math.h"

#define _2PI 6.28318530717958f
/**
 * @brief  初始化FOC控制器
 * @param  foc_model: FOC控制器模型结构体指针
 * @param  udc: 总线电压，单位V
 * @param  pwm_period: PWM周期
 */
void FOC1_Model_Init(foc1_model_t *foc_model, float udc, uint16_t pwm_period)
{
  foc_model->udc = udc;
  foc_model->pwm_period = pwm_period;
}

/**
 * @brief  反Park变换
 * @param  foc_model: FOC控制器模型结构体指针
 */
void Reverse_Park(foc1_model_t *foc_model)
{
  float sin_theta = sinf(foc_model->rotor_angle);
  float cos_theta = cosf(foc_model->rotor_angle);

  foc_model->valpha = foc_model->vd * cos_theta - foc_model->vq * sin_theta;
  foc_model->vbeta = foc_model->vd * sin_theta + foc_model->vq * cos_theta;
}

/**
 * @brief  反Clark变换
 * @param  foc_model: FOC控制器模型结构体指针
 */
void Reverse_Clark(foc1_model_t *foc_model)
{
  foc_model->vu = foc_model->valpha;
  foc_model->vv = -0.5f * foc_model->valpha + 0.8660254f * foc_model->vbeta;
  foc_model->vw = -0.5f * foc_model->valpha - 0.8660254f * foc_model->vbeta;
}

/**
 * @brief  零序注入
 * @param  foc_model: FOC控制器模型结构体指针
 */
void Zero_Sequence_Injection(foc1_model_t *foc_model)
{
  float vmax = (foc_model->vu > foc_model->vv) ? ((foc_model->vu > foc_model->vw) ? foc_model->vu : foc_model->vw) : ((foc_model->vv > foc_model->vw) ? foc_model->vv : foc_model->vw);
  float vmin = (foc_model->vu < foc_model->vv) ? ((foc_model->vu < foc_model->vw) ? foc_model->vu : foc_model->vw) : ((foc_model->vv < foc_model->vw) ? foc_model->vv : foc_model->vw);
  
  float v0 = -0.5f * (vmax + vmin);
  
  foc_model->vu_mod = v0 + foc_model->vu;
  foc_model->vv_mod = v0 + foc_model->vv;
  foc_model->vw_mod = v0 + foc_model->vw;

  foc_model->pwm_duty_u = ((foc_model->vu_mod + v0) / foc_model->udc + 0.5f) * foc_model->pwm_period;
  foc_model->pwm_duty_v = ((foc_model->vv_mod + v0) / foc_model->udc + 0.5f) * foc_model->pwm_period;
  foc_model->pwm_duty_w = ((foc_model->vw_mod + v0) / foc_model->udc + 0.5f) * foc_model->pwm_period;
}

/**
 * @brief  FOC电压控制算法
 * @param  foc_model: FOC控制器模型结构体指针
 */
void FOC_Voltage_Control(foc1_model_t *foc_model)
{
  Reverse_Park(foc_model);
  Reverse_Clark(foc_model);
  Zero_Sequence_Injection(foc_model);
}

/**
 * @brief  初始化速度环角度生成器
 * @param  slag: 速度环角度生成器结构体指针
 * @param  acc: 加速度，单位rad/s^2
 * @param  target_speed: 目标速度，单位rad/s
 * @param  dead_diff: 死区差值，单位rad/s
 * @param  dt: 时间间隔，单位s
 */
void Speed_Loop_Angle_Gen_Init(speed_loop_angle_gen_t *slag, float acc, float target_speed, float dead_diff, float dt)
{
  slag->acc = acc;
  slag->target_speed = target_speed;
  slag->dead_diff = dead_diff;
  slag->dt = dt;
}

/**
 * @brief  更新速度环角度生成器
 * @param  slag: 速度环角度生成器结构体指针
 */
void Speed_Loop_Angle_Gen_Update(speed_loop_angle_gen_t *slag)
{
  slag->speed_diff = slag->target_speed - slag->current_speed;

  if (fabsf(slag->speed_diff) > slag->dead_diff)
  {
    slag->acc_dir = (slag->speed_diff > 0) ? 1.0f : -1.0f;
  }
  else
  {
    slag->speed_diff = 0.0f;
    slag->acc_dir = 0.0f;
  }

  slag->speed_integral += slag->acc * slag->acc_dir * slag->dt;
  slag->angle_integral += slag->speed_integral * slag->dt;

  slag->current_speed = slag->speed_integral;
  
  if (slag->angle_integral > _2PI)
  {
    slag->angle_integral -= _2PI;
  }
  slag->current_angle = slag->angle_integral; // 保持角度在0~2π范围内
}