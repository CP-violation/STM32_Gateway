#include "delay.h"
#include "usart3.h"
#include "stdarg.h"	 	 
#include "stdio.h"	 	 
#include "string.h"	 
#include "stm32f10x.h"
#include "stm32f10x_usart.h"
u8  USART3_RX_BUF[USART3_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符 
u8  USART3_COPY_RX_BUF[USART3_REC_LEN]; //复制接收缓冲,方便外部取值，最大USART_REC_LEN个字节.末字节为换行符
u16 USART3_RX_STA; 
/******USART3_TX=PB10   USART3_RX=PB11******/
void Usart3_Init(u32 bound)
{     

	NVIC_InitTypeDef NVIC_InitStructure;
          GPIO_InitTypeDef GPIO_InitStructure; 
	    USART_InitTypeDef  USART_InitStructure;
    /* 1)打开端口时钟*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO,ENABLE);     //功能复用I/O口时钟
	
    /*2)串口复位*/   
    USART_DeInit(USART3);     //非必须
    
    /* 3)配置GPIO的模式和IO口 */

	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_10;//TX			   //串口输出PB10
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AF_PP;	    //复用推挽输出
	GPIO_Init(GPIOB,&GPIO_InitStructure);  /* 初始化串口输入IO */
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_11;//RX			 //串口输入PB11
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IN_FLOATING;		  //浮空输入
	GPIO_Init(GPIOB,&GPIO_InitStructure); /* 初始化GPIO */
	
    /* 4)USART串口参数初始化  */

	USART_InitStructure.USART_BaudRate=bound;   //波特率设置	//波特率
	USART_InitStructure.USART_WordLength=USART_WordLength_8b;		//数据长8位
	USART_InitStructure.USART_StopBits=USART_StopBits_1;			//1位停止位
	USART_InitStructure.USART_Parity=USART_Parity_No;				//无效验
	USART_InitStructure.USART_HardwareFlowControl=USART_HardwareFlowControl_None; //失能硬件流
	USART_InitStructure.USART_Mode=USART_Mode_Rx|USART_Mode_Tx;	 //开启发送和接受模式
	USART_Init(USART3,&USART_InitStructure);	/* 初始化USART2 */
	
	/*5) 开启中断并且初始化NVIC（如果需要开启中断）*/
    USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);//使能或者失能指定的USART中断 这里是打开接收中断
	USART_ClearFlag(USART3,USART_FLAG_TC);//清除USARTx的待处理标志位//非必须
	
    /* 设置NVIC参数 */
    
    //NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);   //定义中断优先级分组，多个中断时屏蔽此句放在主函数初始化
    

    NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn; 	   //打开USART3的全局中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2; 	 //抢占优先级为0
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2; 			//响应优先级为0
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; 			 //使能
	NVIC_Init(&NVIC_InitStructure);	
    
    /*6) 使能串口*/
    USART_Cmd(USART3, ENABLE);		   /* 使能USART3 */
}
/*==========================================================================================*/
void USART3_IRQHandler(void)                	//串口3中断服务程序
{
	
	u8 Res;
	
	if(USART_GetITStatus(USART3, USART_IT_RXNE) != RESET)  //接收中断(接收到的数据必须是0x0d 0x0a结尾)
		{
		Res =USART_ReceiveData(USART3);	//读取接收到的数据

		if((USART3_RX_STA&0x8000)==0)//接收未完成
			{
			if(USART3_RX_STA&0x4000)//接收到了回车符0x0d
				{
				if(Res!=0x0a)USART3_RX_STA=0;//接收错误,重新开始   如果接收到的最后一位不是换行符0x0a，代表接受错误
				else USART3_RX_STA|=0x8000;	//接收完成了  （人工置1） 
				}
			else //还没收到0X0D（没有收到回车符）
				{	
				if(Res==0x0d)USART3_RX_STA|=0x4000;
				else
					{
					USART3_RX_BUF[USART3_RX_STA&0X3FFF]=Res ;
					USART3_RX_STA++;
					if(USART3_RX_STA>(USART3_REC_LEN-1))USART3_RX_STA=0;//接收数据错误,重新开始接收	  
					}		 
				}
			}

     } 		
}


