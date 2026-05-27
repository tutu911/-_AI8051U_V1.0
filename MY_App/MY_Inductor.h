/*============================================================================*/
/* 模块名称 : 五路电感ADC采集                                                  */
/* 文件名称 : MY_Inductor.h                                                    */
/* 依赖     : AI8051U_ADC.h, LQ_ADC.h                                          */
/*============================================================================*/

#ifndef __MY_INDUCTOR_H
#define __MY_INDUCTOR_H

#include "include.h"

#define MY_IND_NUM              5       /* 电感路数 */
#define MY_IND_ADC_SAMPLES      8       /* 每路ADC采样次数 (取均值) */
#define MY_IND_NORM_MAX         100     /* 归一化上限 (0~100) */
#define MY_IND_RAW_MAX          300     /* 原始值上限, 超出截断 */

/*============================================================================*/
/* 全局变量                                                                     */
/*============================================================================*/

extern u16 g_IndRaw[MY_IND_NUM];        /* 五路电感原始ADC值 */
extern u16 g_IndFilt[MY_IND_NUM];       /* 五路电感滤波后值 */
extern u16 g_IndNorm[MY_IND_NUM];       /* 五路电感归一化值 */

/*============================================================================*/
/* 函数声明                                                                     */
/*============================================================================*/

void MY_Inductor_Init(void);            /* ADC初始化 */
void MY_Inductor_ReadAll(void);         /* 采集五路原始ADC值 (多次采样取均值) */
void MY_Inductor_Filter(void);          /* 低通滤波 */
void MY_Inductor_Normalize(void);       /* 归一化到[0, MY_IND_NORM_MAX] */

#endif
