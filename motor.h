#ifndef __MOTOR_H__
#define __MOTOR_H__

#include "main.h"
#include "openmv.h"

// 电机结构体
typedef struct {
    TIM_HandleTypeDef *htim;
    uint32_t channel;
    GPIO_TypeDef *GPIOx1;
    uint16_t GPIO_Pin1;
    GPIO_TypeDef *GPIOx2;
    uint16_t GPIO_Pin2;
    volatile uint32_t motor_v;
} motor_info;

extern motor_info L_Motor;
extern motor_info R_Motor;

// 速度常量 (PWM占空比 0~1000)
#define BASE_SPEED       700   // 基础速度
#define MAX_SPEED        1000
#define MIN_SPEED        150

// PID参数结构体
typedef struct {
    float Kp;
    float Ki;
    float Kd;
    float integral;
    float prev_error;
    float output_max;   // 最大输出限制
} PID_Config;

extern PID_Config pid;

typedef struct {
    void (*Init)(motor_info *motor);
    void (*SetSpeed)(motor_info *motor, uint32_t speed);
    float (*ComputeError)(FrameData_t *data);
    void (*PIDControl)(float error);
    void (*UpdateData)(FrameData_t *data);
		void (*right)(uint16_t motor_v);
		void (*left)(uint16_t motor_v);
		void (*straight)(uint16_t motor_v);
		void (*ResetPID)(void);
} Motor_Driver_t;

// 全局驱动对象
extern Motor_Driver_t Motor;

#endif


