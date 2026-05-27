/*============================================================================*/
/* 模块名称 : 核心控制 (实现)                                                   */
/* 文件名称 : MY_Control.c                                                     */
/* 算法     : 差比和偏差计算 + 并联PID (速度环+转向环)                           */
/*============================================================================*/

#include "MY_Control.h"

/* 默认PID参数 (可运行时由无线串口或EEPROM修改) */
#define SPD_KP      1.0f
#define SPD_KI      0.1f
#define SPD_KD      0.0f
#define SPD_IMAX    500.0f

#define STR_KP      2.0f
#define STR_KI      0.05f
#define STR_KD      0.0f
#define STR_IMAX    300.0f

static pid_param_t s_PidSpeed;      /* 速度环PID */
static pid_param_t s_PidSteer;      /* 转向环PID */

s16 g_Deviation  = 0;   /* 赛道偏差 */
s16 g_TargetSpeed = 500; /* 目标速度 (编码器脉冲/周期, 初始值) */
s16 g_SpeedOut   = 0;   /* 速度环输出 */
s16 g_SteerOut   = 0;   /* 转向环输出 */

/*============================================================================*/
/* 函数    : MY_Control_Init                                                  */
/* 功能    : 初始化速度环+转向环PID参数                                         */
/*============================================================================*/
void MY_Control_Init(void)
{
    s_PidSpeed.kp   = SPD_KP;
    s_PidSpeed.ki   = SPD_KI;
    s_PidSpeed.kd   = SPD_KD;
    s_PidSpeed.imax = SPD_IMAX;
    PidInit(&s_PidSpeed);

    s_PidSteer.kp   = STR_KP;
    s_PidSteer.ki   = STR_KI;
    s_PidSteer.kd   = STR_KD;
    s_PidSteer.imax = STR_IMAX;
    PidInit(&s_PidSteer);
}

/*============================================================================*/
/* 函数    : MY_Control_CalcDeviation                                         */
/* 功能    : 差比和算法: 五路电感归一化值 → 赛道偏差值                           */
/*          公式: (右侧和 - 左侧和) / 总和 * 100                                */
/*          电感排列: ind[0]最左, ind[4]最右, ind[2]居中                        */
/*============================================================================*/
void MY_Control_CalcDeviation(void)
{
    s32 left, right, sum;

    left  = (s32)g_IndNorm[0] + g_IndNorm[1];
    right = (s32)g_IndNorm[3] + g_IndNorm[4];
    sum   = left + right;

    if (sum > 0)
        g_Deviation = (s16)((right - left) * 100 / sum);
    else
        g_Deviation = 0;
}

/*============================================================================*/
/* 函数    : MY_Control_SpeedLoop                                             */
/* 功能    : 速度环: 编码器脉冲平均值作为反馈, 计算PID输出                        */
/*============================================================================*/
void MY_Control_SpeedLoop(void)
{
    s16 speed_fb;
    float err, out;

    speed_fb = MY_Encoder_ReadAvg();     /* 当前速度反馈 */
    err      = (float)(g_TargetSpeed - speed_fb);
    out      = PidLocCtrl(&s_PidSpeed, err);

    g_SpeedOut = (s16)out;
}

/*============================================================================*/
/* 函数    : MY_Control_SteerLoop                                             */
/* 功能    : 转向环: 赛道偏差值作为误差, 计算PID输出                              */
/*============================================================================*/
void MY_Control_SteerLoop(void)
{
    float err = (float)g_Deviation;      /* 目标偏差=0 (居中) */
    float out = PidLocCtrl(&s_PidSteer, err);

    g_SteerOut = (s16)out;
}

/*============================================================================*/
/* 函数    : MY_Control_MotorOut                                              */
/* 功能    : 并联PID输出: 左=速度+转向, 右=速度-转向                             */
/*============================================================================*/
void MY_Control_MotorOut(void)
{
    s16 l, r;

    l = g_SpeedOut + g_SteerOut;
    r = g_SpeedOut - g_SteerOut;

    MY_Motor_SetSpeed(l, r);
}
