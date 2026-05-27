/*============================================================================*/
/* 模块名称 : 核心控制 (差比和 + 并联PID)                                       */
/* 文件名称 : MY_Control.h                                                     */
/* 依赖     : LQ_PID.h, MY_Inductor.h, MY_Encoder.h, MY_Motor.h                */
/*============================================================================*/

#ifndef __MY_CONTROL_H
#define __MY_CONTROL_H

#include "include.h"

/*============================================================================*/
/* 全局变量                                                                     */
/*============================================================================*/

extern s16  g_Deviation;                /* 赛道偏差值 (差比和计算结果) */
extern s16  g_TargetSpeed;              /* 目标速度 (编码器脉冲数) */
extern s16  g_SpeedOut;                 /* 速度环PID输出 */
extern s16  g_SteerOut;                 /* 转向环PID输出 */

/*============================================================================*/
/* 函数声明                                                                     */
/*============================================================================*/

void MY_Control_Init(void);             /* 初始化PID参数 */
void MY_Control_CalcDeviation(void);    /* 差比和算法: 五路电感→赛道偏差 */
void MY_Control_SpeedLoop(void);        /* 速度环PID: 编码器反馈→g_SpeedOut */
void MY_Control_SteerLoop(void);        /* 转向环PID: 偏差值→g_SteerOut */
void MY_Control_MotorOut(void);         /* 并联PID输出→双路电机PWM */

#endif
