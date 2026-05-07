#ifndef __USART3_H
#define __USART3_H	 
#include "stm32f10x.h" 

#define USART3_REC_LEN  			200  	//定义最大接收字节数 200 


extern u8  USART3_RX_BUF[USART3_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
extern u8  USART3_COPY_RX_BUF[USART3_REC_LEN]; //复制接收缓冲,方便外部取值
extern u16 USART3_RX_STA; 


void Usart3_Init(u32 bound);
#endif
