#include "stm32f10x.h"
#include "usart1.h"
#include "usart3.h"
#include "lora.h"
#include "delay.h"
#include "dht11.h"
#include "adc.h"
#include "led.h"
//char lora_tx_data[100];
//char lora_rx_data[100];
//int temperature,humidity;//温湿度
extern __IO u32 ADC_ConvertedValue;//ADC数据
////int light,rain;
int temph,humh,tu;
float ad;
u8 lora_return;
u8 lora_receive_buf[100];
u8 lora_buf[20];
u8 parity;
//数据打包函数
void lora_send_son(void)
	 {
	 u16 i,j;
	 u16 len=2;
	 lora_buf[0]=0xFC;
	 lora_buf[len++]=0x02; //len=3
	 lora_buf[len++]=0x3E; //len=4

	  lora_buf[len++]=temph;
	  lora_buf[len++]=humh;
	  lora_buf[len++]=tu;
      lora_buf[len++]=0x3C;
	for(j=2;j<len;j++)
	{
        parity^=lora_buf[j];
	}
	lora_buf[len++]=parity;
	lora_buf[1]=len-2;
 	for(j=0;j<len;j++)//循环发送数据
	{
	  while(USART_GetFlagStatus(USART3,USART_FLAG_TC)==RESET);  //等待上次传输完成 
		USART_SendData(USART3,lora_buf[j]); 	 //发送数据到串口1
	}

}
int main(void)
{ 
  SystemInit();	//配置系统时钟为 72M  
	//传感器初始化
	ADC1_2_Init();
	    
   NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);	
	Usart3_Init(115200);  //串口3初始化为115200 
	LED_Init();
	DHT11_Init();
	
	while(1)
	{	

		//数据处理
		DHT11_Read_Data(&temph,&humh);//温湿度
		ad=(ADC_ConvertedValue & 0xffff)*3.3/4096;
		tu =(int)(100-(float)(ad/3.3*100));//温湿度
//		printf("%d,%d,%f,%d\r\n",temph,humh,ad,tu);
//		temph=4;humh=2;tu=7;
		//数据发送
		lora_send_son();
    	GPIO_SetBits(GPIOC,GPIO_Pin_13);//设置该位为高电平
		delay_ms(500);
		GPIO_ResetBits(GPIOC,GPIO_Pin_13);	
		delay_ms(500);
		
	}
	 
}




