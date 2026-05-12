#include "blueteeth.h"


#include "usart.h"       // 包含 huart2 定义
#include "stdio.h"
#include "string.h"
#include "stdlib.h" 
#include "motor.h"       // 需要访问 PID 结构体

// 全局句柄
BT_Handle_t bt_handle = {0};
volatile uint8_t g_system_mode = 0; 

// 重启DMA接收
static void BT_Restart_Rx(void)
{
    HAL_UARTEx_ReceiveToIdle_DMA(&huart3, bt_handle.bt_rx_buf, BT_RX_BUF_SIZE);
}

// 初始化蓝牙串口接收（使用空闲中断 + DMA）
static void BT_Init(void)
{
    // 启用串口空闲中断
    __HAL_UART_ENABLE_IT(&huart3, UART_IT_IDLE);
    // 首次启动DMA接收
    BT_Restart_Rx();
}


// 解析命令字符串 (如 "mode:0", "kp=50")
static BT_CmdType Parse_Command(char *str, int *value)
{
    // 清除可能存在的 \r\n
    char *p = str;
    while(*p && *p != '\r' && *p != '\n') p++;
    *p = '\0';  // 截断

    // 解析 mode:xx
	if(strncmp(str, "mode:", 5) == 0) {
        *value = atoi(str + 5);//atoi解析整数
        return BT_CMD_MODE;
    }//解析kx=xx
     else if(strncmp(str, "kp=", 3) == 0) {
        *value = atof(str + 3);//atof解析浮点数
        return BT_CMD_KP;
    }
    else if(strncmp(str, "ki=", 3) == 0) {
        *value = atof(str + 3);
        return BT_CMD_KI;
    }
    else if(strncmp(str, "kd=", 3) == 0) {
        *value = atof(str + 3);
        return BT_CMD_KD;
    }
    return BT_CMD_UNKNOWN;
}

// 执行命令（更新PID参数或模式）
static void Execute_Command(BT_CmdType cmd, int value)
{
    switch(cmd)
    {
        case BT_CMD_MODE:
            // 模式 0,1,2 可自定义，这里仅打印
            printf("Set mode: %d\r\n", value);
						g_system_mode = value;  
            break;
        case BT_CMD_KP:
            pid.Kp = (float)value;
            printf("Kp updated to: %.1f\r\n", pid.Kp);
            break;
        case BT_CMD_KI:
            pid.Ki = (float)value / 10.0f;   // 假设 ki=50 表示 5.0
            printf("Ki updated to: %.1f\r\n", pid.Ki);
            break;
        case BT_CMD_KD:
            pid.Kd = (float)value;
            printf("Kd updated to: %.1f\r\n", pid.Kd);
            break;
        default:
            break;
    }
}

// 处理接收到的命令
void BT_Process_Command(void)
{
    if(bt_handle.bt_frame_ready == 0) return;
    // 将缓冲区视为字符串进行解析
    char *cmd_str = (char*)bt_handle.bt_rx_buf;
    int value = 0;
    BT_CmdType cmd = Parse_Command(cmd_str, &value);
    if(cmd != BT_CMD_UNKNOWN) {
        Execute_Command(cmd, value);
    } else {
        printf("Unknown command: %s\r\n", cmd_str);
    }

    // 处理完毕，清标志并重启接收
    bt_handle.bt_frame_ready = 0;
    bt_handle.bt_rx_len = 0;
    BT_Restart_Rx();  // 必须重启DMA
}

// ---------- 驱动结构体实例化 ----------
Bluetooth_Driver_t Blueteeth = {
    .Init = BT_Init,
    .ProcessCommand = BT_Process_Command,
    .RestartRx = BT_Restart_Rx,
};









