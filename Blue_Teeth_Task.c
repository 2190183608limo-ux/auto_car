#include "Blue_Teeth_Task.h"


#include "FreeRTOS.h"
#include "task.h"
#include "blueteeth.h"
#include "usart.h"   // 确保 huart3 已初始化

// 蓝牙命令处理任务
// 功能：定期检查蓝牙是否收到完整帧，解析并执行，不影响主循环
void BT_task(void * pvParameters)
{
	
	(void)pvParameters;
    // 1. 初始化蓝牙接收（DMA + 空闲中断）
    Blueteeth.Init();

    // 2. 循环处理
    const TickType_t xFrequency = pdMS_TO_TICKS(50);  // 50ms 检查一次
    TickType_t xLastWakeTime = xTaskGetTickCount();

    while (1)
    {
        // 处理所有待处理的蓝牙帧（可能连续收到多帧）
        // ProcessCommand 内部会检查 bt_handle.bt_frame_ready 标志
        while (bt_handle.bt_frame_ready == 1)
        {
            Blueteeth.ProcessCommand();
        }

        // 精确延时，让出 CPU
        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}

