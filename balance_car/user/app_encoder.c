#include "app_encoder.h"
#include "delay.h" 
#include "math.h"

static volatile int64_t encoder_l = 0;    //文件内部被使用  encoder在中断被修改(加volatile意思就是说此变量值会被意外修改，禁止优化缓存，禁止指令重排，每次都从内存中读取最新值)
static volatile int64_t encoder_r = 0;
static volatile int8_t direction_l = 1;//左电机旋转的方向，1 - 正转，-1 - 反转
static volatile int8_t direction_r = 1;//右电机旋转的方向，1 - 正转，-1 - 反转
static volatile uint64_t t0_l = 0,t1_l = 0;//左电机编码器发生变化的时间，单位us
static volatile uint64_t t0_r = 0,t1_r = 0;//右电机编码器发生变化的时间，单位us



static void Encoder_L_Init(void);//左编码器初始化
static void Encoder_R_Init(void);//右编码器初始化


//
//@简介：对编码器模块进行初始化
//
void App_Encoder_Init(void)
{
	Encoder_L_Init();
	Encoder_R_Init();
}

//
//@简介：读取左轮胎旋转的角度， 单位：度
//
float App_Encoder_GetPos_L(void)
{
	return encoder_l / 22.0f /(30613.0f / 1500.0f) * 360.0f;//浮点数 
	
}

//
//@简介：读取右轮胎旋转的角度，单位：度
//
float	App_Encoder_GetPos_R(void)
{
	return encoder_r / 22.0f / (30613.0f / 1500.0f) * 360.0f;
}
//
//@简介：读取左轮胎旋转的角速度，omega的值，单位是 度/s
//
float App_Encoder_GetSpeed_L(void)
{
	uint64_t now = GetUs();
	float T;
	if(t0_l - t1_l > now - t0_l)
	{
		T = (t0_l - t1_l)* 1.0e-6f;
	}
	else{
		T = (now - t0_l)* 1.0e-6f;
	}
	return direction_l / T / 22.0f / (30613.0f / 1500.0f) * 360.0f;
}
	
//
//@简介：读取右轮胎旋转的角速度，omega的值，单位是 度/s
//
float App_Encoder_GetSpeed_R(void)
{
	uint64_t now = GetUs();
	float T;
	if(t0_r - t1_r > now - t0_r)
	{
		T = (t0_r - t1_r) * 1.0e-6f;
	}
	else
	{
		T = (now - t0_r) * 1.0e-6f;
	}
	return direction_r / T / 22.0f / (30613.0f / 1500.0f) * 360.0f;
}
//
//@简介：左编码器初始化
//        
static void Encoder_L_Init(void)
{
	//初始化IO引脚  PB14 PB15 - IPU
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStuct = {0};
	
	GPIO_InitStuct.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStuct.GPIO_Pin = GPIO_Pin_14 | GPIO_Pin_15;
	
	GPIO_Init(GPIOB,&GPIO_InitStuct);
	
	// EXTI初始化
	//让EXTI线3监控PB3
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB,GPIO_PinSource3);
	
	//配置EXTI参数
	EXTI_InitTypeDef EXTI_InitStruct;
	EXTI_InitStruct.EXTI_Line = EXTI_Line3;
	EXTI_InitStruct.EXTI_LineCmd = ENABLE;//是否使能刚刚配置好的这条外部中断线
	EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Rising_Falling;//边沿触发
	
	EXTI_Init(&EXTI_InitStruct);
	
	//开启EXTI中断
	NVIC_InitTypeDef NVIC_InitStruct;
	
	NVIC_InitStruct.NVIC_IRQChannel = EXTI3_IRQn;//中断编号
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;//没有抢占优先级，只有子优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
	
	NVIC_Init(&NVIC_InitStruct);

}


//
//@简介：右编码器初始化
//
static void Encoder_R_Init(void)
{
	//初始化IO引脚  PB3 PB4 - IPU
	//PB3 PB4 主功能（复位后默认）：JTDO  JNTRST 是调试接口的引脚  需要重映射才能实现
	
	//关闭JTAG，开启SWD
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable,ENABLE);
	
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStuct = {0};
	
	GPIO_InitStuct.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStuct.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_4;
	
	GPIO_Init(GPIOB,&GPIO_InitStuct);
	
	//EXTI初始化
	//让EXTI线监控PB14
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOB,GPIO_PinSource14);
	
	//配置EXTI参数
	EXTI_InitTypeDef EXTI_InitStruct;
	EXTI_InitStruct.EXTI_Line = EXTI_Line14;
	EXTI_InitStruct.EXTI_LineCmd = ENABLE;//是否使能刚刚配置好的这条外部中断线
	EXTI_InitStruct.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStruct.EXTI_Trigger = EXTI_Trigger_Rising_Falling;//边沿触发
	
	EXTI_Init(&EXTI_InitStruct);
	
	//开启EXTI中断
	NVIC_InitTypeDef NVIC_InitStruct;
	
	NVIC_InitStruct.NVIC_IRQChannel = EXTI15_10_IRQn;//中断编号
	NVIC_InitStruct.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority = 0;//没有抢占优先级，只有子优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority = 0;
	
	NVIC_Init(&NVIC_InitStruct);
}

//
//@简介：EXTI3的中断响应函数，对应右编码器的A相
//
void EXTI3_IRQHandler(void)
{
	//标志位清零
	EXTI_ClearFlag(EXTI_Line3);

	t1_r = t0_r;
	t0_r = GetUs();
			
	uint8_t a = GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_3);//A相当前电压
	uint8_t b = GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_4);//B相当前电压
	
	if(a == Bit_SET)//上升沿
	{
		if(b == Bit_RESET)
		{
			encoder_r++;
			direction_r = 1;
		}
		else
		{
			encoder_r--;
			direction_r = -1;
		}
	}
	else //下降沿
	{
		if(b == Bit_RESET)
		{
			encoder_r--;
			direction_r = -1;
		}
		else
		{
			encoder_r++;
			direction_r = 1;
		}
		
	}
}

//
//@简介：EXTI15_10的中断响应函数，对应左编码器的B相
//
void EXTI15_10_IRQHandler(void)
{
	if(EXTI_GetFlagStatus(EXTI_Line14) == SET)
	{
		EXTI_ClearFlag(EXTI_Line14);

	  t1_l = t0_l;
	  t0_l = GetUs();
	
		uint8_t a = GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_14);//A相当前电压
		uint8_t b = GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_15);//B相当前电压
		
		if(a == Bit_SET)//上升沿
		{
			if(b == Bit_RESET)
			{
				encoder_l--;
				direction_l = -1;
			}
			else
			{
				encoder_l++;
				direction_l = 1;
			}
		}
		else//下降沿
		{
			if(b == Bit_SET)
			{
				encoder_l--;
				direction_l = -1;
			}
			else
			{
				encoder_l++;
				direction_l = 1;
			}
		}
	}
}

























