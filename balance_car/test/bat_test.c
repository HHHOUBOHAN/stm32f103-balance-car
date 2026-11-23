#include "app_bat.h"
#include "app_usart2.h"
#include "app_bat.h"
#include "delay.h"
//
//@简介：电压电压监控模块的测试程序
//       通过串口发送给电脑
//       用Vofa显示曲线

void Bat_Test(void)
{
	App_USART2_Init();//初始化串口2（用来打印数据）
	App_Bat_Init();//电压检测模块初始化
	
	while(1)
	{
		//每隔十秒显示一个数据点
		float volt = App_Bat_Get();
		
		My_USART_Printf(USART2,"%.3f\n",volt);
		
		Delay(10);
	}
}


