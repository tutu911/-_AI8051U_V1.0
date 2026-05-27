/*============================================================================*/
/* 工程     : 飞檐走壁组 智能车                                                 */
/* 主频     : 40MHz                                                           */
/*============================================================================*/

#include "include.h"

/*============================================================================*/
/* 任务调度:                                                                   */
/*   FLAG_5MS  → ADC采集→滤波→归一化 + 编码器脉冲读取更新                       */
/*   FLAG_10MS → 差比和偏差计算 + 速度环PID + 转向环PID + 电机PWM更新           */
/*============================================================================*/

void main(void)
{
    System_Init();

    MY_Motor_Init();
    MY_Inductor_Init();
    MY_Gyro_Init();
    MY_Control_Init();
    MY_TimerISR_Init();

    Global_IRQ_Enable();

    while (1)
    {
        /*------------------ 5ms 任务 ------------------*/
        if (MY_TimerISR_Check(FLAG_5MS))
        {
            MY_TimerISR_Clear(FLAG_5MS);

            MY_Inductor_ReadAll();       /* ADC采集 (8次均值) */
            MY_Inductor_Filter();        /* 低通滤波 */
            MY_Inductor_Normalize();     /* 归一化到 0~100 */

            MY_Encoder_UpdateTotal();    /* 编码器脉冲→累计里程 */
        }

        /*------------------ 10ms 任务 ------------------*/
        if (MY_TimerISR_Check(FLAG_10MS))
        {
            MY_TimerISR_Clear(FLAG_10MS);

            MY_Control_CalcDeviation();  /* 差比和 → 偏差值 */
            MY_Control_SpeedLoop();      /* 速度环PID */
            MY_Control_SteerLoop();      /* 转向环PID */
            MY_Control_MotorOut();       /* 并联输出 → PWM */
        }
    }
}
