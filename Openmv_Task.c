#include "Openmv_Task.h"
#include "FreeRTOS.h"
#include "task.h"
#include "openmv.h"
#include "blueteeth.h"      // g_system_mode
#include "route.h"        
#include "beep.h"
#include "motor.h"
#include "semphr.h"


SemaphoreHandle_t xOpenMVReadySemaphore = NULL;
uint8_t g_sel_route = 1;

void Open_MV_task(void * pvParameters)
{
	 xOpenMVReadySemaphore = xSemaphoreCreateBinary();
	
	
	const TickType_t xFrequency = pdMS_TO_TICKS(5);//设置周期
	TickType_t xLastWakeTime = xTaskGetTickCount();
	FrameData_t f;
	uint8_t last_mode = g_system_mode;
	OpenMV.Init();//初始化openmv
	OpenMV.SendMode(last_mode);//上电之后发送模式给openmv
    while(1)
    {
        // 1. 检查模式变化
        if(g_system_mode != last_mode)
        {
            if(g_system_mode == 0)
            {
                OpenMV.SendMode(0);
                g_sel_route = 1;        // 模式0固定路线1
            }
            else if(g_system_mode == 1 || g_system_mode == 2)
            {
                OpenMV.SendMode(g_system_mode);
                g_sel_route = 0;        // 等待图形识别后设置
            }
            else
            {
                OpenMV.SendMode(0);     // 无效模式，回退
                g_sel_route = 0;
            }
            last_mode = g_system_mode;
        }

        // 2. 读取 OpenMV 帧（每次循环都读）
        if(OpenMV.ReadData(&f))
        {
            uint8_t d1 = f.data1;
            if (d1 < 0x10)   // 循迹数据
            {
                rx_data = f;
                xSemaphoreGive(xOpenMVReadySemaphore);  // 通知 PID 任务数据就绪
            }
            else if (d1 == 0x10)   // 图形识别帧
            {
                uint8_t target = f.data2;
                uint8_t mode   = f.data3;
                if (mode == 1 || mode == 2)
                {
                    if (target >= 1 && target <= 4)
                        g_sel_route = target + 1;   // 2~5
                    else
                        g_sel_route = 0;
                }
                OpenMV.AckShape(target, mode);      // 应答
            }
        }

        vTaskDelayUntil(&xLastWakeTime, xFrequency);
    }
}
	

	
	


