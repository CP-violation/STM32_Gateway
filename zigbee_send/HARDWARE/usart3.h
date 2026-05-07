#ifndef __USART3_H
#define __USART3_H
#include "stdio.h"	
#include "sys.h" 
#define USART_DEBUG		USART1		//调试打印所使用的串口组
#define EN_USART3_RX 			1		//使能（1）/禁止（0）串口1接收
#define USART_REC_LEN  			20 	//定义最大接收字节数 200
extern u16 USART3_RX_STA;         		//接收状态标记	
extern u8  USART3_RX_BUF[USART_REC_LEN];
void USART3_Init();
void USART2_IRQHandler(void);
void Usart_SendString( unsigned char *str, unsigned short len);
void USART3_Send_Data(u8 *buf,u16 len);
//void zigbee_send_son(void);
//void zigbee_send_son_RST(void);
void UsartPrintf(USART_TypeDef *USARTx, char *fmt,...);
void Z_USART_SendData(uint16_t data);
int fputc2(int ch, FILE *f);
#endif


