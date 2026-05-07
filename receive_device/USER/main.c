#include "delay.h"
#include "sys.h"
#include "oled.h"
#include "bmp.h"
#include "usart.h"
#include "beep.h"
#include "led.h"
#include "4G.h"
#include "stdio.h"
#include "string.h"
#include "timer.h"
#include "aes.h"

#define Success 1U
#define Failure 0U


const char TCPServer[]="116.204.77.235";		//需要是公网IP，测试可以使用 https://netlab.luatos.com/ 获取临时的
const char Port[]="1008";		//端口号
extern unsigned long  Time_Cont;       //定时器计数器




u8 dataBuf[16];
unsigned char AES128key[16] = "123456789abcdefa";//秘钥
unsigned char AES_IV[16]= "0102030405123456";//向量表


//引入一些基本变量
extern u8 temp,hum,tu;
extern u8 data_co2;
extern u32 light_intensity;
 int main(void)
  {	
 	  
	 NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2); 	 //设置NVIC中断分组2:2位抢占优先级，2位响应优先级 
		//
	  uart1_init(9600);
	   LED_Init();
	   uart2_init(115200);
	   uart3_init(115200);
		delay_init();	    	 //延时函数初始化
//		delay_ms(8000);
		OLED_Init();			//初始化OLED  
		OLED_Clear()  	; 
		BEEP_Init();
	  	initair780();
	    Timer1_Init();
	  
	  	aes_init(AES128key);//AES初始化
	

	while(1) 
	{									  
		 	
		
		
		char send_buf[200] = {0};
		memset(send_buf, 0, 200);    //清空
		strcpy(send_buf, "AT+CIPSTART=\"TCP\",\"");
		strcat(send_buf, TCPServer);
		strcat(send_buf, "\",\"");
		strcat(send_buf, Port);
		strcat(send_buf, "\"\r\n");
		if (sendCommand(send_buf, "CONNECT OK\r\n", 3000, 2) == Success);
		else errorLog(8);
    
		INI:
		
		
			BUZZER=1;
			memset(send_buf, 0, 200);    //清空
		    strcpy(send_buf, "AT+CIPSTART=\"TCP\",\"");
		    strcat(send_buf, TCPServer);
		   strcat(send_buf, "\",\"");
		    strcat(send_buf, Port);
		   strcat(send_buf, "\"\r\n");
		   if (sendCommand(send_buf, "CONNECT OK\r\n", 3000, 2) == Success);
			if (sendCommand("AT+CIPSEND\r\n", ">", 3000, 2) == Success);
			else errorLog(9);

			memset(send_buf, 0, 200);    //清空
			//buf[0]=temp;buf[1]=hum;buf[2]=tu;buf[3]=data_co2;buf[4]=light_intensity;
			sprintf(dataBuf,"#%d,%d,%d,%d,%d$",temp,hum,tu,data_co2,light_intensity);	
			aes_encrypt(dataBuf,send_buf,sizeof(dataBuf), AES_IV);
			
			if (sendCommand(send_buf, send_buf, 3000, 1) == Success);
			else errorLog(10);
			delay_ms(100);
			
			memset(send_buf, 0, 200);    //清空
			send_buf[0] = 0x1a;
			if (sendCommand(send_buf, send_buf, 3000, 2) == Success);
			else errorLog(11);
			BUZZER=0;	
		goto INI;
		if (sendCommand("AT+CIPSHUT\r\n", "OK\r\n", 5000, 10) == Success);
		else errorLog(13);

	
}
}
