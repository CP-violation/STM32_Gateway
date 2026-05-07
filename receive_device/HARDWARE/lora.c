#include "lora.h"
#include "sys.h"
#include "delay.h"
#include "usart3.h"
#include "string.h"
#include "stdio.h"
#include "usart.h"
#include "oled.h"


//设备工作模式(用于记录设备状态)
u8 Lora_mode=0;//0:配置模式 

extern u8 USART_RX_BUF[USART_REC_LEN];     //接收缓冲,最大USART_REC_LEN个字节.
EXTI_InitTypeDef EXTI_InitStructure;
NVIC_InitTypeDef NVIC_InitStructure;


//LORA模块发送数据
void LoRa_SendData(void)
{    
    	u8 temp[256] = "Hello Lora !!!";

			u3_printf("%s\r\n",temp);
			
}


//Lora模块接收数据
void LoRa_ReceData(void)
{
		u16 len=0;  

  if(USART3_RX_STA&0x8000)
	{
		OLED_ShowString(10,6,"ok",5);
		len = USART3_RX_STA&0X7FFF;
		USART3_RX_BUF[len]=0;//添加结束符
		USART3_RX_STA=0;
		u3_printf("%s\r\n",USART3_RX_BUF);
			
  }

}

//发送和接收数据处理进程
//void LoRa_Process(void)
//{
//	 u8 key=0;
//	 u8 t=0;
//	 static u8 n = 1;	

//   while(1)
//		{
//			if(n==1)
//			{
//			 printf("按下KEY0发送数据\r\n");
//			 n++;
//			}
//	     key = KEY_Scan(0);
//	    if(key==KEY0_PRES)
//			{
//				if(n==2)
//				{
//					printf("KEY0已被按下\r\n");
//				  LoRa_SendData();//发送数据  
//					printf("数据已被发送\r\n");
//				}
//			}
//		  LoRa_ReceData();
//		  t++;
//			if(t==20)
//			{
//					t=0;
//					LED1=~LED1;
//			}		
//						delay_ms(10);	
//			
//	  }
//}


//void Lora_Test(void)
//{   
//	  u8 t=0;
//		u8 key=0;

//		while(1)
//		{ 

//			printf("按下KEY_UP进入数据测试\r\n");
//		  key = KEY_Scan(0);
//			if(key==WKUP_PRES)
//			{
//	      printf("进入数据测试\r\n");
//			  LoRa_Process();//开始数据测试
//			}
//				 t++;
//				if(t==30)
//				{
//					t=0;
//					LED1=~LED1;
//				}
//				delay_ms(10);
//		}
//}
