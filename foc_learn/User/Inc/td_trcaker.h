#ifndef __TD_TRACKER_H
#define __TD_TRACKER_H

#include "stdint.h"

typedef struct
{
  float input_u; // 输入信号
  float omega_n; // 收敛因子
  float zeta; // 阻尼比
  float dt; // 执行周期

  float output_y; // 输出信号
  float output_y1; // 输出信号一阶导数
  float output_y2; // 输出信号二阶导数
}td_tracker_t;

void TD_Tracker_Init(td_tracker_t *tracker, float omega_n, float zeta, float dt);
float TD_Tracker_Update(td_tracker_t *tracker, float input_u);
#endif