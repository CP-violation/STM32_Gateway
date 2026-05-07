#include "timer.h"              
#include "stm32f10x.h"             
 #include "oled.h"
extern u8 temp,hum,tu;
extern u8 data_co2;
extern u32 light_intensity;
 
void Timer1_Init(void)
{
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseInitStruct;
	NVIC_InitTypeDef NVIC_InitStruct;
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2,ENABLE);				//定时器1挂接在APB1上
	TIM_InternalClockConfig(TIM2);														//打开定时器内部时钟，这个上电自动打开，不配置也可以
	
	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;		//时钟分频器
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;//定时器计数模式，向上计数
	TIM_TimeBaseInitStruct.TIM_Period=10000-1;								//自动重载值，想要定时的时间
	TIM_TimeBaseInitStruct.TIM_Prescaler=7200-1;							//定时器预分频器
	TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0;						//高级定时器才能用到，用不到，赋值0
	TIM_TimeBaseInit(TIM2,&TIM_TimeBaseInitStruct);						//定时器时基单元初始化
	TIM_ClearFlag(TIM2,TIM_FLAG_Update);											//清除中断标志，因为在初始化时，自动中断一次
	
	TIM_ITConfig(TIM2,TIM_IT_Update,ENABLE);									//开启更新中断
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);				//中断优先级分组
	
	NVIC_InitStruct.NVIC_IRQChannel=TIM2_IRQn;						//选择定时器2中断,在stm32f103x.h里面
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;						//中断使能
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=1;	//中断优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=1;					//响应优先级
	NVIC_Init(&NVIC_InitStruct);
	
	TIM_Cmd(TIM2,ENABLE);
}
 
void TIM2_IRQHandler()
{
	if(TIM_GetITStatus(TIM2,TIM_IT_Update)==SET)//中断标志位置1，接收到中断
	{
		
		OLED_ShowString(2,4,"T",5);
		OLED_ShowNum(10,4,temp,3,12);
		OLED_ShowString(40,4,"H",5);
		OLED_ShowNum(50,4,hum,3,12);
		OLED_ShowString(10,6,"tu",5);
		OLED_ShowNum(40,6,tu,3,12);
		OLED_ShowString(10,2,"co2",5);
		OLED_ShowNum(40,2,data_co2,3,12);
		OLED_ShowString(10,0,"LUX",5);
		OLED_ShowNum(40,0,light_intensity,3,12);
		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);//清除标志位
	}
}