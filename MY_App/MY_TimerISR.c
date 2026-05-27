/*============================================================================*/
/* 模块名称 : 定时中断标志位 (实现)                                             */
/* 文件名称 : MY_TimerISR.c                                                    */
/* 硬件资源 : Timer1, 5ms自动重装, 1T模式                                       */
/* 注意     : 使用前需在 AI8051U_Timer_Isr.c 中注释掉原有的 Timer1_ISR_Handler  */
/*============================================================================*/

#include "MY_TimerISR.h"

u16 g_TimerFlags = 0;

static u8 s_cnt_10ms = 0;   /* 10ms 分频计数器 (每2次5ms中断计1) */

/*============================================================================*/
/* 中断    : Timer1_ISR_Handler (5ms)                                        */
/* 功能    : 每5ms置位FLAG_5MS, 每10ms置位FLAG_10MS                           */
/*============================================================================*/
void Timer1_ISR_Handler(void) interrupt TMR1_VECTOR
{
    g_TimerFlags |= FLAG_5MS;

    s_cnt_10ms++;
    if (s_cnt_10ms >= 2)
    {
        s_cnt_10ms = 0;
        g_TimerFlags |= FLAG_10MS;
    }
}

/*============================================================================*/
/* 函数    : MY_TimerISR_Init                                                 */
/* 功能    : 配置Timer1为5ms定时中断, 16位自动重装, 1T模式                      */
/*============================================================================*/
void MY_TimerISR_Init(void)
{
    TIM_InitTypeDef tim_cfg;
    u32 temp;
    u8  freq_ps;
    u16 period;

    temp = 5 * (MAIN_Fosc / 1000);       /* 5ms = 200000个时钟 (40MHz) */

    freq_ps = (u8)(temp >> 16);          /* 200000 >> 16 = 3, 即4分频 */
    period  = (u16)(65535UL - temp / (freq_ps + 1)); /* 65535 - 50000 = 15535 */

    tim_cfg.TIM_Mode      = TIM_16BitAutoReload;
    tim_cfg.TIM_ClkSource = TIM_CLOCK_1T;
    tim_cfg.TIM_ClkOut    = DISABLE;
    tim_cfg.TIM_Value     = period;
    tim_cfg.TIM_PS        = freq_ps;
    tim_cfg.TIM_Run       = ENABLE;
    Timer_Inilize(Timer1, &tim_cfg);

    NVIC_Timer1_Init(ENABLE, Priority_1);

    g_TimerFlags = 0;
    s_cnt_10ms   = 0;
}

/*============================================================================*/
/* 函数    : MY_TimerISR_Check                                                */
/* 功能    : 检查指定标志位是否置位, 返回匹配到的标志位 (0=未置位)              */
/*============================================================================*/
u16 MY_TimerISR_Check(u16 mask)
{
    return (g_TimerFlags & mask);
}

/*============================================================================*/
/* 函数    : MY_TimerISR_Clear                                                */
/* 功能    : 清除指定标志位                                                    */
/*============================================================================*/
void MY_TimerISR_Clear(u16 mask)
{
    g_TimerFlags &= ~mask;
}
