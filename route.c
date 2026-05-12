#include "route.h"

#include "motor.h"
#include "openmv.h"
#include "beep.h"
#include "FreeRTOS.h"
#include "task.h"


static inline uint8_t Sensor_Count(void)
{
    return rx_data.data1 + rx_data.data2 + rx_data.data3 + rx_data.data4 + rx_data.data5;
}


// 当前路线数据
static const RouteAction_t *curr_actions = NULL;
static uint8_t curr_num = 0;

// 路口执行状态
static uint8_t action_index = 0;        // 下一个要执行的动作索引
static uint8_t confirm_cnt = 0;
static uint8_t finished = 0;            // 路线是否已完成

// 可调参数
#define COUNT_THRESHOLD   3
#define CONFIRM_NEED      5
#define TURN_DELAY_MS     800
#define STRAIGHT_DELAY_MS 500
#define TURN_SPEED        700
#define STRAIGHT_SPEED    500

// 设置新路线，并重置状态机
void Route_Set(const RouteAction_t *actions, uint8_t num)
{
    curr_actions = actions;
    curr_num = num;
    action_index = 0;
    confirm_cnt = 0;
    finished = 0;
}

// 强制重置（用于中途停止）
void Route_Reset(void)
{
    curr_actions = NULL;
    curr_num = 0;
    action_index = 0;
    confirm_cnt = 0;
    finished = 1;   // 让路线停止
    Motor.SetSpeed(&L_Motor, 0);
    Motor.SetSpeed(&R_Motor, 0);
}

// 在 PID_Task 的每次循环中调用，处理一步巡线/转弯
// 返回 1 表示本条路线已结束，0 表示仍在运行
uint8_t Route_Step(void)
{
    if (finished) return 1;
    if (curr_actions == NULL || curr_num == 0) return 0;

    uint8_t count = Sensor_Count();

    if (count < COUNT_THRESHOLD) {
        // 正常巡线
        Motor.ComputeError((FrameData_t *)&rx_data);
        confirm_cnt = 0;
        return 0;
    }

    confirm_cnt++;
    if (confirm_cnt <= CONFIRM_NEED) {
        // 防抖尚未完成，继续巡线
        Motor.ComputeError((FrameData_t *)&rx_data);
        return 0;
    }

    // ---------- 确认到达路口 ----------
    confirm_cnt = 0;

    if (action_index >= curr_num) {
        // 已执行完所有动作，额外检测到路口 → 停车，结束
        Motor.SetSpeed(&L_Motor, 0);
        Motor.SetSpeed(&R_Motor, 0);
        finished = 1;
        beep_drv(1, 800, on);   // 终点蜂鸣一声
        return 1;
    }

    // 执行当前动作（阻塞等待）
    RouteAction_t act = curr_actions[action_index];
    switch (act) {
        case ACTION_RIGHT:
            Motor.right(TURN_SPEED);
            vTaskDelay(pdMS_TO_TICKS(TURN_DELAY_MS));
            break;
        case ACTION_LEFT:
            Motor.left(TURN_SPEED);
            vTaskDelay(pdMS_TO_TICKS(TURN_DELAY_MS));
            break;
        case ACTION_STRAIGHT:
            Motor.straight(STRAIGHT_SPEED);
            vTaskDelay(pdMS_TO_TICKS(STRAIGHT_DELAY_MS));
            break;
    }

    Motor.ResetPID();
    action_index++;

    // 检查是否刚刚执行了最后一个动作
    if (action_index >= curr_num) {
        Motor.SetSpeed(&L_Motor, 0);
        Motor.SetSpeed(&R_Motor, 0);
        finished = 1;
        beep_drv(1, 800, on);
        return 1;
    }

    return 0;
}

// ========== 五条路线定义 ==========
static const RouteAction_t seq1[] = {ACTION_RIGHT, ACTION_LEFT, ACTION_STRAIGHT, ACTION_RIGHT, ACTION_LEFT, ACTION_RIGHT};
static const RouteAction_t seq2[] = {ACTION_RIGHT, ACTION_LEFT, ACTION_LEFT, ACTION_RIGHT, ACTION_LEFT};
static const RouteAction_t seq3[] = {ACTION_LEFT, ACTION_STRAIGHT, ACTION_RIGHT, ACTION_RIGHT, ACTION_LEFT, ACTION_LEFT};
static const RouteAction_t seq4[] = {ACTION_RIGHT, ACTION_LEFT, ACTION_RIGHT, ACTION_RIGHT, ACTION_LEFT, ACTION_RIGHT};
static const RouteAction_t seq5[] = {ACTION_RIGHT, ACTION_LEFT, ACTION_RIGHT, ACTION_RIGHT, ACTION_LEFT, ACTION_LEFT};

void route1(void) { Route_Set(seq1, sizeof(seq1)/sizeof(seq1[0])); }
void route2(void) { Route_Set(seq2, sizeof(seq2)/sizeof(seq2[0])); }
void route3(void) { Route_Set(seq3, sizeof(seq3)/sizeof(seq3[0])); }
void route4(void) { Route_Set(seq4, sizeof(seq4)/sizeof(seq4[0])); }
void route5(void) { Route_Set(seq5, sizeof(seq5)/sizeof(seq5[0])); }


