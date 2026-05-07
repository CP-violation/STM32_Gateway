

#include "4G.h"
#include "string.h"
#include "usart.h"
#include "sys.h"
#include "oled.h"
unsigned long  Time_Cont = 0;       //定时器计数器
#define Success 1U
#define Failure 0U

extern u8 temp,hum,tu;
extern u8 data_co2;
extern u32 light_intensity;



void Clear_Buffer(void)//清空串口2缓存
{
//	printf(buf_uart2.buf);  //清空前打印信息
    delay_ms(100);
    buf_uart2.index=0;
    memset(buf_uart2.buf,0,BUFLEN);
}

void initair780(void)
{
	if (sendCommand("AT\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(1);

	if (sendCommand("AT&F\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(1);

	if (sendCommand("AT+CSQ\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(1);
	delay_ms(100);

	if (sendCommandReceive2Keyword("AT+CPIN?\r\n", "READY","OK\r\n" ,3000, 10) == Success);
	else errorLog(1);
	delay_ms(100);

	if (sendCommand("AT+COPS?\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(1);
	delay_ms(100);

	if (sendCommandReceive2Keyword("AT+CREG?\r\n", ",1","OK\r\n", 3000, 10) == Success);	//本地SIM卡
	else if(sendCommandReceive2Keyword("AT+CREG?\r\n", ",5", "OK\r\n",3000, 10) == Success	);//漫游SIM卡
	else	errorLog(3);

	if (sendCommand("AT+CIPSHUT\r\n", "OK\r\n", 5000, 10) == Success);
	else errorLog(13);

	if (sendCommandReceive2Keyword("AT+CGATT?\r\n", "+CGATT: 1","OK\r\n" ,3000, 10) == Success);
	else errorLog(1);
	delay_ms(100);

	if (sendCommand("AT+CSTT\r\n", "OK\r\n", 5000, 10) == Success);
	else errorLog(1);
	delay_ms(100);

	if (sendCommand("AT+CIICR\r\n", "OK\r\n", 3000, 10) == Success);
	else errorLog(1);
	delay_ms(100);

	if (sendCommandReceive2Keyword("AT+CIFSR\r\n", ".","\r\n" ,3000, 10) == Success);
	else errorLog(1);
	delay_ms(100);

}

void Sys_Soft_Reset(void)
{  
    SCB->AIRCR =0X05FA0000|(uint32_t)0x04;      
}

void errorLog(int num)
{
	//printf("ERROR%d\r\n",num);
	while (1)
	{
		if (sendCommand("AT\r\n", "OK\r\n", 100, 10) == Success)
		{
			Sys_Soft_Reset();
		}
		delay_ms(200);
	}
}

unsigned char nibble2c(unsigned char c)
{
   if ((c>='0') && (c<='9'))
      return c-'0' ;
   if ((c>='A') && (c<='F'))
      return c+10-'A' ;
   if ((c>='a') && (c<='a'))
      return c+10-'a' ;
   return 0 ;
}

unsigned char hex2c(unsigned char c1, unsigned char c2)
{
   if((int)c1>= 0)
     return c1*16 + c2 ;
   return 0 ;
}

unsigned int sendCommandHex(char *Command, unsigned long Timeout, unsigned char Retry)
{
	unsigned char n;
	unsigned char dat = 0,dat1 = 0,dat_hex = 0;
	 Clear_Buffer();
	for (n = 0; n < Retry; n++)
	{
		char send_buf[200] = {0};
		memset(send_buf, 0, 200);    //清空 
		
//		printf("\r\n***************send****************\r\n");
//		printf((const char*)Command);
		
		for(int i = 0 ; i < strlen(Command) ;i++)
		{
			
			if(i%2==0)
			{
				dat = nibble2c(Command[i]);	//获取奇数位的数据
			}
				
			if(i%2==1)
			{
				dat1 = nibble2c(Command[i]);	//获取偶数位的数据

				dat_hex = hex2c(dat,dat1);	//汇总成一个HEX数据	

				send_buf[i/2]=dat_hex;	//拼接到send_buf，等待发送
			}
					
		}
//		 printf((const char*)send_buf);
		 Uart2_SendStr((uint8_t *)send_buf);	
		Time_Cont = 0;
		while (Time_Cont < Timeout)
		{
			delay_ms(100);
			Time_Cont += 100;
			if (strstr((const char*)buf_uart2.buf, (const char*)send_buf) != NULL)
			{				
//				printf("\r\n***************receive****************\r\n");
//				printf((const char*)buf_uart2.buf);
				Clear_Buffer();
				return Success;
			}
			
		}
		Time_Cont = 0;
	}
//	printf("\r\n***************receive****************\r\n");
//	printf((const char*)buf_uart2.buf);
	Clear_Buffer();
	return Failure;
}

unsigned int sendCommand(char *Command, char *Response, unsigned long Timeout, unsigned char Retry)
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
	
	
	
	
	
	
	unsigned char n;
     Clear_Buffer();
	for (n = 0; n < Retry; n++)
	{
		
		Uart2_SendStr((uint8_t *)Command);
//		printf("\r\n***************send****************\r\n");
//		printf((const char*)Command);
		
		Time_Cont = 0;
		while (Time_Cont < Timeout)
		{
			delay_ms(50);
			Time_Cont += 100;
			if (strstr((const char*)buf_uart2.buf, (const char*)Response) != NULL)
			{				
//				printf("\r\n***************receive****************\r\n");
//				printf((const char*)buf_uart2.buf);
				Clear_Buffer();
				return Success;
			}
			
		}
		Time_Cont = 0;
	}
//	printf("\r\n***************receive****************\r\n");
//	printf((const char*)buf_uart2.buf);
	Clear_Buffer();
	return Failure;
}

unsigned int sendCommandReceive2Keyword(char *Command, char *Response, char *Response2, unsigned long Timeout, unsigned char Retry)
{
	unsigned char n;
	Clear_Buffer();
	for (n = 0; n < Retry; n++)
	{
		
		 Uart2_SendStr((uint8_t *)Command);
//		printf("\r\n***************send****************\r\n");
//		printf((const char*)Command);
		
		Time_Cont = 0;
		while (Time_Cont < Timeout)
		{
			delay_ms(100);
			Time_Cont += 100;
			if (strstr((const char*)buf_uart2.buf, (const char*)Response) != NULL  && strstr((const char*)buf_uart2.buf, (const char*)Response2) != NULL)
			{				
//				printf("\r\n***************receive****************\r\n");
//				printf((const char*)buf_uart2.buf);
				Clear_Buffer();
				return Success;
			}
			
		}
		Time_Cont = 0;
	}
//	printf("\r\n***************receive****************\r\n");
//	//Uart1_SendStr((const char*)buf_uart2.buf);
//	printf((const char*)buf_uart2.buf);
	Clear_Buffer();
	return Failure;
}


