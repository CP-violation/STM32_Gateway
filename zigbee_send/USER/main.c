#include "delay.h"
#include "sys.h"
#include "usart.h"
#include "string.h" 
#include "myiic.h"
#include "bh1750.h"
#include "adc.h"
#include "usart3.h"
#include "math.h"
#include "dht11.h"
#include "stdlib.h"
#include "oled.h"
#include "bmp.h"
//#include "CO2.h"
//定义一些基本变量
//u8 temph;  	    
//u8 humih;
u8 co2;
uint8_t JW01_Data[6];
u8 zihbee_return;
u32 light_intensity;
u8 zigbee_receiove_buf[100];
u8 zigbee_buf[20];
u8 zigbee_son_flag_1=0,zigbee_receive_len=0;
//数据打包函数
void zigbee_send_son(void)
	 {
	 u16 i,j,len=2;
	zigbee_buf[0]=0xFC;
	zigbee_buf[len++]=0x02; //len=3
	zigbee_buf[len++]=0x01; //len=4
		 
	  zigbee_buf[len++]=0xbb;
//		zigbee_buf[len++]=temph;
//		zigbee_buf[len++]=humih;
		 zigbee_buf[len++]=co2;
		 zigbee_buf[len++]=light_intensity>>8;
		 zigbee_buf[len++]=light_intensity;
         zigbee_buf[len++]=zihbee_return;
		 zigbee_buf[len++]=0xbb;//12
     zigbee_buf[1]=len-2;
 	for(j=0;j<len;j++)//循环发送数据
	{
	  while(USART_GetFlagStatus(USART1,USART_FLAG_TC)==RESET);  //等待上次传输完成 
		USART_SendData(USART1,zigbee_buf[j]); 	 //发送数据到串口1
	}

}




	 
int main(void)
{		


   NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
 	delay_init();	    	 //延时函数初始化	  
	uart_init(9600);	
	USART3_Init();
	bh1750_iic_init();//初始化BH1750
//	DHT11_Init();	//DHT11初始化	

	while(1){	


//		delay_ms(200);
//		DHT11_Read_Data(&temph,&humih);
		co2=JW01_Data[1]*256+JW01_Data[2];
		delay_ms(200);
		//显示BH1750的值
		//light_intensity=Conversion();
		//发送数据
		light_intensity=rand();
//		printf("%d %d %f\r\n",data_hum,data_temp,Conversion());
		zigbee_send_son();
		delay_ms(200);
	}	
 }
