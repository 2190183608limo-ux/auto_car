#include "PID_Task.h"

#include "motor.h"
#include "openmv.h"
#include "blueteeth.h"
#include "route.h"
#include "beep.h"
#include "blueteeth.h"
#include "Openmv_Task.h"//g_sel_route

#include "FreeRTOS.h"
#include "task.h"
#include "semphr.h"

void PID_Task(void * pvParameters)
{
	
	if (xSemaphoreTake(xOpenMVReadySemaphore, pdMS_TO_TICKS(8000)) != pdTRUE)
    {
        // 8秒超时，如果还没收到数据，停车并死循环（安全处理）
        while(1) 
				{
            Motor.SetSpeed(&L_Motor, 0);
            Motor.SetSpeed(&R_Motor, 0);
            vTaskDelay(100);
        }
		}


    const TickType_t xFrequency = pdMS_TO_TICKS(10);   // 10ms 周期
    TickType_t xLastWakeTime = xTaskGetTickCount();

    uint8_t last_mode  = g_system_mode;
    uint8_t last_route = g_sel_route;
    // ---------- 初始化驱动 ----------

    Motor.Init(&L_Motor);               // 初始化左电机（若尚未初始化）
    Motor.Init(&R_Motor);               // 初始化右电机
    while (1)
    {
			  // 检测模式或路线变化，重新配置
        if (g_system_mode != last_mode || g_sel_route != last_route)
        {
            // ---------- 模式 0：固定为路线 1 ----------
            if (g_system_mode == 0)
            {
                // 保证路线强制为 1
                route1();
            }
            // ---------- 模式 1 或 2：根据图形选择路线 ----------
            else if (g_system_mode == 1 || g_system_mode == 2)
            {
                if (g_sel_route >= 2 && g_sel_route <= 5)
                {
                    switch (g_sel_route)
                    {
                        case 2: route2(); break;
                        case 3: route3(); break;
                        case 4: route4(); break;
                        case 5: route5(); break;
                    }
                }
                else
                {
                    // 还没识别到图形，停车等待
                    Route_Reset();
                    Motor.SetSpeed(&L_Motor, 0);
                    Motor.SetSpeed(&R_Motor, 0);
                }
            }
            // ---------- 其他模式：停车 ----------
            else
            {
                Route_Reset();
                Motor.SetSpeed(&L_Motor, 0);
                Motor.SetSpeed(&R_Motor, 0);
            }

            last_mode  = g_system_mode;
            last_route = g_sel_route;
        }

        // 执行巡线
        if (g_system_mode == 0 || g_system_mode == 1 || g_system_mode == 2)
        {
            Route_Step();   
        }
        else
        {
            Motor.SetSpeed(&L_Motor, 0);
            Motor.SetSpeed(&R_Motor, 0);
            vTaskDelay(10);
            continue;
        }

        vTaskDelayUntil(&xLastWakeTime, xFrequency);
		}
 
}

