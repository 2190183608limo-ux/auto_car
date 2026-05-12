#ifndef __BEEP_H__
#define __BEEP_H__


#include "main.h"


typedef enum 
{ 
	on=1,
	off=0
}beep_stata;

void beep_drv(uint8_t n,uint32_t ms,beep_stata stata);



#endif /* __BEEP_H__ */

