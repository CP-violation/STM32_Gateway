#include "usart3.h"
#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include "delay.h"
#include "oled.h"
								 
void USART3_Init()
{
   GPIO_InitTypeDef itd;
   USART_InitTypeDef uitd;

    NVIC_InitTypeDef nitd;
	
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2,ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
    
  
    itd.GPIO_Mode=GPIO_Mode_AF_PP;                     
    itd.GPIO_Pin=GPIO_Pin_2;      
    itd.GPIO_Speed=GPIO_Speed_50MHz;                   
    GPIO_Init(GPIOA,&itd);
    
    itd.GPIO_Pin=GPIO_Pin_3;
    itd.GPIO_Mode=GPIO_Mode_IN_FLOATING;
    GPIO_Init(GPIOA,&itd);

 
    uitd.USART_BaudRate=9600;
    uitd.USART_HardwareFlowControl=USART_HardwareFlowControl_None;
    uitd.USART_Mode=USART_Mode_Rx|USART_Mode_Tx;
    uitd.USART_Parity=USART_Parity_No;
    uitd.USART_StopBits=USART_StopBits_1;
    uitd.USART_WordLength=USART_WordLength_8b;
    
    USART_Init(USART2,&uitd);
    
    USART_Cmd(USART2,ENABLE);
    
     NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);                 //NVIC中断配置

    nitd.NVIC_IRQChannel=USART2_IRQn;
    nitd.NVIC_IRQChannelCmd=ENABLE;
    nitd.NVIC_IRQChannelPreemptionPriority=3;
    nitd.NVIC_IRQChannelSubPriority=3;
    NVIC_Init(&nitd);
    
    USART_ITConfig(USART2,USART_IT_RXNE,ENABLE);
	

}
void Z_USART_SendData(uint16_t data){
    while(!USART_GetFlagStatus(USART2,USART_FLAG_TXE));
    USART_SendData(USART2,data);
}

int fputc2(int ch, FILE *f){
    //sendbyte为自己写的发送一个数据的函数
    Z_USART_SendData(ch);
    return ch;
}

extern uint8_t JW01_Data[6];

void USART2_IRQHandler(void){
    static int index=0;
    if(USART_GetFlagStatus(USART2,USART_FLAG_RXNE)){
        uint16_t data=USART_ReceiveData(USART2);
        if(index==0&&data!=0x2C) ;
        else{
            JW01_Data[index]=data;
            if(++index>=6){
                index=0;
            }
        }
        USART_ClearITPendingBit(USART2,USART_FLAG_RXNE);
    }
}
	