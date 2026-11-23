#ifndef APP_BAT_H
#define APP_BAT_H
 
#include "stm32f10x.h"

//电压检测初始化

//初始化TIM_TRGO

void App_Bat_Init(void);
float App_Bat_Get(void);
void App_Bat_Proc(void);

#endif //防止头文件被重引用

