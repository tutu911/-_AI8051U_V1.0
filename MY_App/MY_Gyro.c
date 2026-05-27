/*============================================================================*/
/* 模块名称 : 陀螺仪数据采集 LSM6DSR (实现)                                     */
/* 文件名称 : MY_Gyro.c                                                        */
/* 硬件接口 : Soft SPI (SCK=P43, MISO=P41, MOSI=P42, CS=P40)                    */
/* 量程配置 : 陀螺仪2000dps, 加速度计2g                                         */
/*============================================================================*/

#include "MY_Gyro.h"
#include <math.h>

#define GYRO_SENS_2000DPS    (2000.0f / 32768.0f)   /* 陀螺仪灵敏度: deg/s per LSB */
#define ACCEL_SENS_2G        (2.0f / 32768.0f)       /* 加速度计灵敏度: g per LSB */
#define RAD2DEG              57.29578f               /* 弧度转角度 */

float g_GyroYawRate = 0.0f;    /* Z轴角速度 (deg/s) */
float g_GyroPitch   = 0.0f;    /* 俯仰角 (度) */
float g_GyroZOffset = 0.0f;    /* Z轴零漂值 */

/*============================================================================*/
/* 函数    : MY_Gyro_Init                                                     */
/* 功能    : 初始化LSM6DSR + 静止采样200次计算Z轴零漂                           */
/*============================================================================*/
void MY_Gyro_Init(void)
{
    u16 i;
    s16 ax, ay, az, gx, gy, gz;
    float sum_gz = 0.0f;

    lsm6dsr_init();

    /* 静止状态下采集200次Z轴陀螺仪数据, 取均值作为零漂 */
    for (i = 0; i < MY_GYRO_ZERO_SAMPLES; i++)
    {
        lsm6dsr_read_raw_data(&ax, &ay, &az, &gx, &gy, &gz);
        sum_gz += (float)gz;
        delay_ms(2);
    }
    g_GyroZOffset = sum_gz / MY_GYRO_ZERO_SAMPLES * GYRO_SENS_2000DPS;
}

/*============================================================================*/
/* 函数    : MY_Gyro_Update                                                   */
/* 功能    : 读取Z轴角速度 (扣除零漂) + 计算俯仰角                              */
/*============================================================================*/
void MY_Gyro_Update(void)
{
    s16 ax, ay, az, gx, gy, gz;
    float ax_g, az_g;

    lsm6dsr_read_raw_data(&ax, &ay, &az, &gx, &gy, &gz);

    /* Z轴角速度, 扣除零漂 */
    g_GyroYawRate = (float)gz * GYRO_SENS_2000DPS - g_GyroZOffset;

    /* 俯仰角: 由加速度计X和Z分量计算 */
    ax_g = (float)ax * ACCEL_SENS_2G;
    az_g = (float)az * ACCEL_SENS_2G;
    g_GyroPitch = atan2f(-ax_g, az_g) * RAD2DEG;
}
