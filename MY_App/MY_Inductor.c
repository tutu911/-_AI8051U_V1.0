/*============================================================================*/
/* 模块名称 : 五路电感ADC采集 (实现)                                           */
/* 文件名称 : MY_Inductor.c                                                    */
/* 硬件接口 : ADC CH0~CH4 (P10~P14) 对应电感1~5                                 */
/*============================================================================*/

#include "MY_Inductor.h"

#define LPF_ALPHA               0.2f    /* 低通滤波系数 (0<alpha<=1) */

/* ADC通道对应电感1~5 */
static const ADC_CHx s_IndCh[MY_IND_NUM] = {ADC_CH0_P10, ADC_CH1_P11, ADC_CH2_P12, ADC_CH3_P13, ADC_CH4_P14};
static float s_FiltPrev[MY_IND_NUM] = {0};  /* 上一次滤波值 (0=首次) */

u16 g_IndRaw[MY_IND_NUM]  = {0};  /* 原始ADC值 */
u16 g_IndFilt[MY_IND_NUM] = {0};  /* 滤波后值 */
u16 g_IndNorm[MY_IND_NUM] = {0};  /* 归一化值 */

/*============================================================================*/
/* 函数    : MY_Inductor_Init                                                 */
/* 功能    : 初始化ADC和五路电感GPIO                                           */
/*============================================================================*/
void MY_Inductor_Init(void)
{
    u8 i;
    ADC_InitTypeDef adc_cfg;

    for (i = 0; i < MY_IND_NUM; i++)
        ADC_GPIO_Init(s_IndCh[i]);

    adc_cfg.ADC_Smpduty    = 10;
    adc_cfg.ADC_Speed      = ADC_SPEED_2X8T;
    adc_cfg.ADC_AdjResult  = ADC_RIGHT_JUSTIFIED;
    adc_cfg.ADC_CsSetup    = 0;
    adc_cfg.ADC_CsHold     = 1;
    ADC_Inilize(&adc_cfg);
    ADC_PowerControl(1);
}

/*============================================================================*/
/* 函数    : MY_Inductor_ReadAll                                              */
/* 功能    : 采集五路原始ADC值 (每路多次采样取均值)                             */
/*============================================================================*/
void MY_Inductor_ReadAll(void)
{
    u8 i, j;
    u32 sum;

    for (i = 0; i < MY_IND_NUM; i++)
    {
        for (sum = 0, j = 0; j < MY_IND_ADC_SAMPLES; j++)
            sum += Get_ADCResult(s_IndCh[i]);
        g_IndRaw[i] = (u16)(sum / MY_IND_ADC_SAMPLES);
    }
}

/*============================================================================*/
/* 函数    : MY_Inductor_Filter                                               */
/* 功能    : 一阶低通滤波: Y(n) = alpha*X(n) + (1-alpha)*Y(n-1)               */
/*           首次调用时(s_FiltPrev==0)直接返回当前值                           */
/*============================================================================*/
void MY_Inductor_Filter(void)
{
    u8 i;
    float filtered;

    for (i = 0; i < MY_IND_NUM; i++)
    {
        if (s_FiltPrev[i] < 1.0f)       /* 首次滤波, 直接返回当前值 */
            filtered = (float)g_IndRaw[i];
        else
            filtered = LPF_ALPHA * g_IndRaw[i] + (1.0f - LPF_ALPHA) * s_FiltPrev[i];

        s_FiltPrev[i] = filtered;
        g_IndFilt[i]  = (u16)filtered;
    }
}

/*============================================================================*/
/* 函数    : MY_Inductor_Normalize                                            */
/* 功能    : 映射到[0, 100], 原始值上限300截断, 公式: norm = val * 100 / 300   */
/*============================================================================*/
void MY_Inductor_Normalize(void)
{
    u8 i;
    u16 val;

    for (i = 0; i < MY_IND_NUM; i++)
    {
        val = g_IndFilt[i];
        if (val > MY_IND_RAW_MAX) val = MY_IND_RAW_MAX;  /* 截断到上限300 */
        g_IndNorm[i] = (u16)(val * MY_IND_NORM_MAX / MY_IND_RAW_MAX);
    }
}
