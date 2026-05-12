#include "Start_Task.h"

#include "FreeRTOS.h"
#include "task.h"

//启动任务的配置
#define START_TASK_STACK 128
#define START_TASK_PRIORITY 1
TaskHandle_t start_task_handle;
void start_task(void * pvParameters);

///*------------------其他任务配置START-------------------*/

//pid
#define PID_TASK_STACK 512
#define PID_TASK_PRIORITY 3
TaskHandle_t PID_Task_handle;
void PID_Task(void * pvParameters);



//open_mv
#define OPEN_MV_STACK 512
#define OPEN_MV_PRIORITY 2
TaskHandle_t Open_MV_task_handle;
void Open_MV_task(void * pvParameters);

//blue_teeth
#define BT_TASK_STACK 256
#define BT_TASK_PRIORITY 4
TaskHandle_t BT_task_handle;
void BT_task(void * pvParameters);




///*-----------其他任务配置END-------------------*/



/*启动FreeRtos*/
void FreeRtos_start(void)
{
	//1.创建一个启动任务
		xTaskCreate((TaskFunction_t) start_task,  							//任务函数地址
							(char *) "start_task",         							//任务名字字符串
							(configSTACK_DEPTH_TYPE) START_TASK_STACK,	//任务栈大小，最小128，单位为4字节
							(void *) NULL,															//传递给任务的参数
							(UBaseType_t) START_TASK_PRIORITY,					//任务的优先级
							(TaskHandle_t *) &start_task_handle);				//任务句柄的地址
	//2.启动调度器,会自动创建空闲任务
		vTaskStartScheduler();
}

/*启动任务，用来创建其他task*/
void start_task(void * pvParameters)
{
	/*进入临界区，保护临界区内的代码不会被打断*/
	taskENTER_CRITICAL();
	/*----------------------创建任务START---------------------------*/
	xTaskCreate((TaskFunction_t) PID_Task,  							
							(char *) "pid_task",         							
							(configSTACK_DEPTH_TYPE) PID_TASK_STACK,	
							(void *) NULL,															
							(UBaseType_t) PID_TASK_PRIORITY,				
							(TaskHandle_t *) &PID_Task_handle);
	xTaskCreate((TaskFunction_t) Open_MV_task,  							
							(char *) "open_mv_task",         							
							(configSTACK_DEPTH_TYPE) OPEN_MV_STACK,	
							(void *) NULL,															
							(UBaseType_t) OPEN_MV_PRIORITY,				
							(TaskHandle_t *) &Open_MV_task_handle);	
	xTaskCreate((TaskFunction_t) BT_task,  							
							(char *) "bt_task",         							
							(configSTACK_DEPTH_TYPE) BT_TASK_STACK,	
							(void *) NULL,															
							(UBaseType_t) BT_TASK_PRIORITY,				
							(TaskHandle_t *) &BT_task_handle);							

//	
	/*-----------------------创建任务EDN-----------------------------*/

	//删除启动任务自己，启动任务只需要执行一次即可，用完就删
	vTaskDelete(NULL);
	/*退出临界区*/
	taskEXIT_CRITICAL();
}





