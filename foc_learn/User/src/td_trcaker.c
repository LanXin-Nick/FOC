#include "td_trcaker.h"

void TD_Tracker_Init(td_tracker_t *tracker, float omega_n, float zeta, float dt)
{
    tracker->input_u = 0.0f;
    tracker->omega_n = omega_n;
    tracker->zeta = zeta;
    tracker->dt = dt;
}

/**
 * @brief  更新TD跟踪器
 * @param  tracker: TD跟踪器结构体指针
 * @param  input_u: 输入信号
 * @retval 输出信号
 * @note   该函数实现了TD跟踪器的更新算法，计算输出信号及其一阶、二阶导数，公式如下：
 *         output_y2 = input_u * omega_n^2 - 2 * zeta * omega_n * output_y1 - omega_n^2 * output_y
 */
float TD_Tracker_Update(td_tracker_t *tracker, float input_u)
{
    float temp1 = input_u * (tracker->omega_n * tracker->omega_n);
    float temp2 = 2.0f * tracker->zeta * tracker->omega_n * tracker->output_y1;
    float temp3 = (tracker->omega_n * tracker->omega_n) * tracker->output_y;

    tracker->output_y2 = temp1 - temp2 - temp3;

    tracker->output_y1 += tracker->output_y2 * tracker->dt;
    tracker->output_y += tracker->output_y1 * tracker->dt;

    return tracker->output_y;
}