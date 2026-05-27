/*============================================================================*/
/* 模块名称 : 双路电机驱动 (实现)                                              */
/* 文件名称 : MY_Motor.c                                                       */
/* 硬件接口 : PWMB CH5=P50, CH7=P52 / 方向IO P51,P53 / 编码器Timer3,Timer4    */
/*============================================================================*/

#include "MY_Motor.h"

u16 g_MotorPwmMax = 0;  /* PWM最大占空比值 */

/*============================================================================*/
/* 函数    : MY_Motor_Init                                                    */
/* 功能    : 初始化双路PWM+方向IO+编码器定时器                                  */
/*============================================================================*/
void MY_Motor_Init(void)
{
    PWMx_InitDefine pwm_cfg;
    u16 period = (u16)(MAIN_Fosc / MY_MOTOR_PWM_FREQ);
    g_MotorPwmMax = period;

    /* PWMB CH5 (左,P50) */
    pwm_cfg.PWM_Mode      = CCMRn_PWM_MODE1;
    pwm_cfg.PWM_Duty      = 0;
    pwm_cfg.PWM_EnoSelect = ENO5P;
    PWM_Configuration(PWM5, &pwm_cfg);

    /* PWMB CH7 (右,P52) */
    pwm_cfg.PWM_EnoSelect = ENO7P;
    PWM_Configuration(PWM7, &pwm_cfg);

    /* PWMB通用寄存器 */
    pwm_cfg.PWM_Period        = period;
    pwm_cfg.PWM_DeadTime      = 0;
    pwm_cfg.PWM_MainOutEnable = ENABLE;
    pwm_cfg.PWM_CEN_Enable    = ENABLE;
    PWM_Configuration(PWMB, &pwm_cfg);

#ifdef AI8051U_32Bit
    PWM5_USE_P50();
    PWM7_USE_P52();
#endif

    /* 方向IO初始化 */
    GPIO_Init(GPIO_P5, GPIO_Pin_LOW, GPIO_Mode_Out_PP);
    gpio_write_pin(P51, LOW);
    gpio_write_pin(P53, LOW);
    UpdatePwmCh(PWM5, 0);
    UpdatePwmCh(PWM7, 0);

    /* 编码器定时器初始化 (Timer3=左, Timer4=右) */
    Timer_EncInit(Timer3 | Timer4);
}

/*============================================================================*/
/* 函数    : MY_Motor_SetSpeed                                                */
/* 功能    : 双路电机占空比赋值 (正值=前进, 负值=后退, 自动限幅)                */
/*============================================================================*/
void MY_Motor_SetSpeed(s16 l_duty, s16 r_duty)
{
    s16 abs_l, abs_r;
    s16 max = (s16)g_MotorPwmMax;

    /* 限幅 */
    if (l_duty > max) l_duty = max; else if (l_duty < -max) l_duty = -max;
    if (r_duty > max) r_duty = max; else if (r_duty < -max) r_duty = -max;

    abs_l = (l_duty < 0) ? -l_duty : l_duty;
    abs_r = (r_duty < 0) ? -r_duty : r_duty;

    /* 左电机 */
    gpio_write_pin(P51, (l_duty < 0) ? HIGH : LOW);
    UpdatePwmCh(PWM5, abs_l);

    /* 右电机 */
    gpio_write_pin(P53, (r_duty < 0) ? HIGH : LOW);
    UpdatePwmCh(PWM7, abs_r);
}

/*============================================================================*/
/* 函数    : MY_Motor_Brake                                                   */
/* 功能    : 双路电机急停 (PWM清零+方向IO拉低, 边界保护)                       */
/*============================================================================*/
void MY_Motor_Brake(void)
{
    UpdatePwmCh(PWM5, 0);
    UpdatePwmCh(PWM7, 0);
    gpio_write_pin(P51, LOW);
    gpio_write_pin(P53, LOW);
}
