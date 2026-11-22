#include "stm32f10x.h"
#include "bat_test.h"

int main(void)
{
	
	//中断优先级分组
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);//分组0
	Bat_Test();
	
	while(1)
	{
	}
}
