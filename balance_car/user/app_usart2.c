#include "app_usart2.h"

//
//@ 简介：串口2进行初始化，平衡车的调试助手
//
void App_USART2_Init(void)
{
	//引脚初始化
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStruct;
	
	//PA2 TX
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_2;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;//波特率是921 600 921K 故选择2MHz
	
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	//PA3 RX
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_IPU;//USART空闲时是高电平
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_3;
	//GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;//输入模式最大输出速度不用选择
	
	GPIO_Init(GPIOA,&GPIO_InitStruct);

	
	
	//串口初始化
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2,ENABLE);
	
	USART_InitTypeDef USART_InitStruct;
	USART_InitStruct.USART_BaudRate = 9600;//波特率
	USART_InitStruct.USART_HardwareFlowControl = DISABLE;//硬件流控
	USART_InitStruct.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;//数据收发方向  收发双向
	USART_InitStruct.USART_Parity = USART_Parity_No;//校验方式
	USART_InitStruct.USART_StopBits = USART_StopBits_1;//停止位
	USART_InitStruct.USART_WordLength = USART_WordLength_8b;//数据位
	
	USART_Init(USART2,&USART_InitStruct);
	
	//闭合总开关
	USART_Cmd(USART2,ENABLE);
}

