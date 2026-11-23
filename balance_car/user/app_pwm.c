#include "app_pwm.h"
#include "math.h"

static void STBY_Pin_Init(void);
static void Motor_L_Init(void);
static void Motor_R_Init(void);

//
//@简介：对TB6612进行初始化
//
void App_PWM_Init(void)
{
	STBY_Pin_Init();//STBY进行初始化
	Motor_L_Init();//对左电机初始化
	Motor_R_Init();//对右电机初始化
}

//
//@简介：控制TB6612进入休眠或者活动状态
//@参数：on   0 - 休眠状态，向STBY写L
//         非零 - 活动状态，向STBY写H
void App_PWM_Cmd(uint8_t on)
{
	if(on == 0)
	{
		GPIO_WriteBit(GPIOA,GPIO_Pin_1,Bit_RESET);
	}
	else{
		GPIO_WriteBit(GPIOA,GPIO_Pin_1,Bit_SET);
	}
}

//
//@简介：设置左电机占空比
//@参数：duty - 占空比具体值   范围： -100.0~100.0  正转（正数）和反转（负数）
void App_PWM_Set_L(float Duty)
{
	float sign;
	if(Duty >= 0) sign = 1;
	else sign = -1;
	
	Duty = fabsf(Duty);//取绝对值
	
	
	if(sign < 0)  //反转
	{
		GPIO_WriteBit(GPIOA,GPIO_Pin_9,Bit_SET);   //AIN1 - 高
		GPIO_WriteBit(GPIOA,GPIO_Pin_10,Bit_RESET);//AIN2 - 低
	}
	else   
	{
		GPIO_WriteBit(GPIOA,GPIO_Pin_9,Bit_RESET);  //AIN1 - 低
		GPIO_WriteBit(GPIOA,GPIO_Pin_10,Bit_SET);   //AIN2 - 高
	}
	//当计数器 CNT < CCR (300) 时，输出有效电平（即高电平）
  uint16_t ccr = Duty / 100.0f *	999;
	
	TIM_SetCompare1(TIM1,ccr);
}

//
//@简介：设置右电机占空比
//@参数：duty - 占空比具体值   范围： -100.0~100.0  正转（正数）和反转（负数）
void App_PWM_Set_R(float Duty)
{
	float sign;
	if(Duty >= 0) sign = 1;
	else sign = -1;
	
	Duty = fabsf(Duty);
	
	if(sign >= 0)//正转
	{
		GPIO_WriteBit(GPIOB,GPIO_Pin_5,Bit_SET);   //BIN1 - 高
		GPIO_WriteBit(GPIOB,GPIO_Pin_7,Bit_RESET);//BIN2 - 低
	}
	else
	{
		GPIO_WriteBit(GPIOB,GPIO_Pin_5,Bit_SET);   //BIN1 - 高
		GPIO_WriteBit(GPIOB,GPIO_Pin_7,Bit_RESET);//BIN2 - 低
	}
	
	uint16_t ccr = Duty * 100.0f * 999;
	
	TIM_SetCompare1(TIM4,ccr);
}

//
//@简介：初始化STBY引脚
//       PA0-Out_PP
//
static void STBY_Pin_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_1;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
	
	GPIO_Init(GPIOA,&GPIO_InitStruct);
}

//
//@简介：左电机初始化
//       AIN1 - PA9 - Out_PP
//       AIN2 - PA10 - Out_PP
static void Motor_L_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	//初始化AIN1和AIN2
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
	
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	//初始化PWM
	//初始化PA8 - AF_PP
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_8;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
	
	GPIO_Init(GPIOA,&GPIO_InitStruct);
	
	//周期（TB6612驱动电机时候，周期越短越好 因为这个Tm纹波大小影响扭矩大小） 占空比 分辨率（占空比可调的最小间隔  10级可调 10% 20% 30%  100级可调 1% 2% 3%）占空比1000级可调
	//综合来说 周期尽可能短 减小分辨率
	
	//对定时器1 进行初始化
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1,ENABLE);
	
	//配置时基单元
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct = {0};
	
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;//计数方向 上计数 下计数  中心对齐
	TIM_TimeBaseInitStruct.TIM_Period = 999;//定时周期           
	TIM_TimeBaseInitStruct.TIM_Prescaler = 0;//预分频器PSC的值
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;//重复计数器RCR
	
	TIM_TimeBaseInit(TIM1,&TIM_TimeBaseInitStruct); 
	
	//配置输出比较
	TIM_OCInitTypeDef TIM_OCInitStruct = {0};
	
	TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;//模式
	TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High;//极性（正）
	TIM_OCInitStruct.TIM_OutputState = ENABLE;
  TIM_OCInitStruct.TIM_Pulse = 0;//CCR的初始值	
	
	TIM_OC1Init(TIM1,&TIM_OCInitStruct);//通道一
	
	//配置MOE开关
	TIM_CtrlPWMOutputs(TIM1,ENABLE);
	
	//定时器总开关
	TIM_Cmd(TIM1,ENABLE);
}


//
//@简介：右电机初始化
//       BIN1 - PA5 - Out-PP
//       BIN2 - PA6 - Out-PP
static void Motor_R_Init(void)
{
		GPIO_InitTypeDef GPIO_InitStruct = {0};
	
	//初始化BIN1和BIN2
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_7;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
	
	GPIO_Init(GPIOB,&GPIO_InitStruct);
		
	//初始化PWM
	//初始化PB6 - AF_PP
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin = GPIO_Pin_6;
	GPIO_InitStruct.GPIO_Speed = GPIO_Speed_2MHz;
	
	GPIO_Init(GPIOB,&GPIO_InitStruct);
		
	//对定时器4 进行初始化
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4,ENABLE);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct = {0};
	
	TIM_TimeBaseInitStruct.TIM_CounterMode = TIM_CounterMode_Up;
	TIM_TimeBaseInitStruct.TIM_Period = 999;//定时周期 
	TIM_TimeBaseInitStruct.TIM_Prescaler = 0;//预分频器PSC的值
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter = 0;
	
	TIM_TimeBaseInit(TIM4,&TIM_TimeBaseInitStruct); 
	
	//配置输出比较
	TIM_OCInitTypeDef TIM_OCInitStruct = {0};
	
	TIM_OCInitStruct.TIM_OCMode = TIM_OCMode_PWM1;//模式
	TIM_OCInitStruct.TIM_OCPolarity = TIM_OCPolarity_High;//极性（正）
	TIM_OCInitStruct.TIM_OutputState = ENABLE;
  TIM_OCInitStruct.TIM_Pulse = 0;//CCR的初始值	
	
	TIM_OC1Init(TIM4,&TIM_OCInitStruct);//通道一
	
	//配置MOE开关
	TIM_CtrlPWMOutputs(TIM4,ENABLE);
	
	//定时器总开关
	TIM_Cmd(TIM4,ENABLE);
	
}









































