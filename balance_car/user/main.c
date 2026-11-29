#include "stm32f10x.h"
#include "bat_test.h"
#include "delay.h"
#include "app_bat.h"
#include "app_button.h"
#include "app_pwm.h"
#include "pwm_test.h"
#include "encoder_test.h"


int main(void)
{
	
	//中断优先级分组
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);//分组0  没有抢占优先级，只有四位子优先级
//	Encoder_M_Method_Test();
	Encoder_T_Method_Test();
//	Encoder_Test();
	App_Bat_Init();
	App_Button_Init();
	App_PWM_Init();
//	PWM_Test();
	while(1)
	{
		App_Bat_Proc();
		App_Button_Proc();
	}
}




//static uint32_t lastTime = 0;//上次LED切换的时间
//static uint8_t stage = 0; //当前LED状态 0-熄灭 1-点亮

//static void OnboardLED_Init(void);
//static void OnboardLED_Proc(void);

//int main(void)
//{
//	
//	//中断优先级分组
//	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);//分组0
//	
////	Bat_Test();
//	OnboardLED_Init();
//	while(1)
//	{
//		OnboardLED_Proc();
//	}
//}
////
////@简介：板载LED初始化，PC13 - Out_PP
////
//static void OnboardLED_Init(void)
//{
//	//PC13 OUT PP
//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
//	
//	GPIO_InitTypeDef GPIO_InitStruct;
//	
//	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
//	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_13;
//	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
//	
//	GPIO_Init(GPIOC,&GPIO_InitStruct);
//}
////
////@简介：板载LED的任务切片
////
//static void OnboardLED_Proc(void)
//{
//	uint32_t now = GetTick();
//	
//	if(stage == 0 && now - lastTime > 100)
//	{
//		GPIO_WriteBit(GPIOC,GPIO_Pin_13,Bit_RESET);//点亮
//		stage = 1; 
//		lastTime = now;
//	}
//	else if(stage == 1 && now - lastTime > 100)
//	{
//		GPIO_WriteBit(GPIOC,GPIO_Pin_13,Bit_SET);
//		stage = 0;
//		lastTime = now;
//	}
//}
