#include "stm32f10x.h"

#define PA1(a)	if (a)	\
					GPIO_SetBits(GPIOA,GPIO_Pin_0);\
					else		\
					GPIO_ResetBits(GPIOA,GPIO_Pin_0)
					
#define PA1_IN   GPIO_ReadInputDataBit(GPIOA,GPIO_Pin_0)
					
void DHT11_IO_OUT(void);
int DHT11_Check(void);
int DHT11_Read_Data(int *temp,int *humi);
void DHT11_Init(void);









