#include "beep.h"

#include "gpio.h"

void beep_drv(uint8_t n,uint32_t ms,beep_stata stata)
{
	if(stata == off)
	{
		HAL_GPIO_WritePin(beep_GPIO_Port,beep_Pin,GPIO_PIN_RESET);
	}else{
		for(uint8_t i=0;i<n;i++)
		{
			HAL_GPIO_WritePin(beep_GPIO_Port,beep_Pin,GPIO_PIN_SET);
			HAL_Delay(ms);
			HAL_GPIO_WritePin(beep_GPIO_Port,beep_Pin,GPIO_PIN_RESET);
			HAL_Delay(ms);
		}
	}
}






