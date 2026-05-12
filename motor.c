#include "motor.h"
#include "tim.h"
#include "openmv.h"

static float last_error = 0;

motor_info L_Motor =
{
	.htim      = &htim1,
	.channel   = TIM_CHANNEL_4,
	.GPIOx1		 = L_Motor1_GPIO_Port,	
	.GPIO_Pin1 = L_Motor1_Pin,
	.GPIOx2    = L_Motor2_GPIO_Port,
	.GPIO_Pin2 = L_Motor2_Pin,
	.motor_v   = 0
};

motor_info R_Motor =
{
	.htim      = &htim3,
	.channel   = TIM_CHANNEL_2,
	.GPIOx1		 = R_Motor1_GPIO_Port,	
	.GPIO_Pin1 = R_Motor1_Pin,
	.GPIOx2    = R_Motor2_GPIO_Port,
	.GPIO_Pin2 = R_Motor2_Pin,
	.motor_v   = 0
};
// PID参数 (可调)
PID_Config pid = {
    .Kp = 50.0f,      // 比例系数
    .Ki = 0.5f,       // 积分系数
    .Kd = 10.0f,      // 微分系数
    .integral = 0,
    .prev_error = 0,
    .output_max = 400 // 最大调整量 (防止速度突变)
};

// 电机初始化
static void Motor_Init(motor_info *motor)
{
    HAL_TIM_PWM_Start(motor->htim, motor->channel);
    HAL_GPIO_WritePin(motor->GPIOx1, motor->GPIO_Pin1, GPIO_PIN_SET);
    HAL_GPIO_WritePin(motor->GPIOx2, motor->GPIO_Pin2, GPIO_PIN_RESET);
}

// 设置电机速度 (0~1000)
static void Set_Motor_Speed(motor_info *motor, uint32_t speed)
{
    if(speed > MAX_SPEED) speed = MAX_SPEED;
    if(speed < MIN_SPEED) speed = MIN_SPEED;
    motor->motor_v = speed;
    __HAL_TIM_SET_COMPARE(motor->htim, motor->channel, speed);
}

// 误差计算函数 (输入5路传感器数据，输出归一化误差 -2~+2)
static float Compute_Error(FrameData_t *data)
{
    const int8_t weight[5] = {-2, -1, 0, 1, 2};
    float weighted_sum = 0;
    uint8_t sum = 0;
    uint8_t values[5] = {data->data1, data->data2, data->data3, data->data4, data->data5};
    
    for(int i=0; i<5; i++) {
        weighted_sum += values[i] * weight[i];
        sum += values[i];
    }

    static float last_error = 0;
    if(sum == 0) {
        // 没有检测到黑线 -> 保持上次误差或执行找线逻辑
        return last_error; 
    }
    
    float error = weighted_sum / sum;
    last_error = error;
    return error;
}

static void turn_right(uint16_t motor_v) 
	{
        Motor.SetSpeed(&L_Motor, motor_v);
        Motor.SetSpeed(&R_Motor, 0);
   }
    // 左转：右轮快、左轮停
static void turn_left(uint16_t motor_v) 
	{
        Motor.SetSpeed(&L_Motor, 0);
        Motor.SetSpeed(&R_Motor, motor_v);
  }
    
    // 直行：两轮同速（短暂不巡线）
static void go_straight(uint16_t motor_v) 
	{
        Motor.SetSpeed(&L_Motor, motor_v);
        Motor.SetSpeed(&R_Motor, motor_v);
	}

// PID控制函数
static void Motor_PID_Control(float error)
{
    
    
    // 1. 比例项
    float P = pid.Kp * error;
    
    // 2. 积分项 (限幅防止积分饱和)
    pid.integral += error;
    if(pid.integral > pid.output_max) pid.integral = pid.output_max;
    if(pid.integral < -pid.output_max) pid.integral = -pid.output_max;
    float I = pid.Ki * pid.integral;
    
    // 3. 微分项
    float D = pid.Kd * (error - last_error);
    last_error = error;
    
    // 4. 总调整量
    float adjustment = P + I + D;
    
    // 限幅
    if(adjustment > pid.output_max) adjustment = pid.output_max;
    if(adjustment < -pid.output_max) adjustment = -pid.output_max;
    
    // 5. 计算左右电机速度
    int32_t L_speed = (int32_t)BASE_SPEED + (int32_t)adjustment;
    int32_t R_speed = (int32_t)BASE_SPEED - (int32_t)adjustment;
    
    // 6. 限幅到允许范围
    if(L_speed > MAX_SPEED) L_speed = MAX_SPEED;
    if(L_speed < MIN_SPEED) L_speed = MIN_SPEED;
    if(R_speed > MAX_SPEED) R_speed = MAX_SPEED;
    if(R_speed < MIN_SPEED) R_speed = MIN_SPEED;
    
    // 7. 设置电机速度
    Set_Motor_Speed(&L_Motor, (uint32_t)L_speed);
    Set_Motor_Speed(&R_Motor, (uint32_t)R_speed);
}

static void Motor_ResetPID(void) {
    pid.integral = 0;
    extern float last_error;   //将 last_error 也清零
    last_error = 0;
}

// 更新OpenMV数据的统一接口 (在主循环中调用)
static void Update_OpenMV_Data(FrameData_t *data)
{
    float error = Compute_Error(data);
    Motor_PID_Control(error);
}


Motor_Driver_t Motor = {
    .Init = Motor_Init,
    .SetSpeed = Set_Motor_Speed,
    .ComputeError = Compute_Error,
    .PIDControl = Motor_PID_Control,
    .UpdateData = Update_OpenMV_Data,
	  .right = turn_right,
		.left = turn_left,
		.straight = go_straight,
		.ResetPID = Motor_ResetPID
};

