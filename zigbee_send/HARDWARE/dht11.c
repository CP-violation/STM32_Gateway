
/*-------------------------------------------------*/
/*                                                 */
/*   		     DHT11采集温湿度                    */
/*                                                 */
/*-------------------------------------------------*/

// 硬件连接：
// DATA：PA6 

#include "stm32f10x.h"  //包含需要的头文件
#include "dht11.h"      //包含需要的头文件 
#include "delay.h"      //包含需要的头文件


/*-------------------------------------------------*/
/*函数名：复位DHT11                                */
/*参  数：无                                       */
/*返回值：无                                       */
/*-------------------------------------------------*/  
void DHT11_Rst(void)	   
{                 
  DHT11_IO_OUT(); 	//设置IO输出模式
  DHT11_OUT(0); 	//拉低IO
  delay_ms(30);      //拉低至少18ms，我们拉低30
  DHT11_OUT(1); 	//拉高IO
  delay_us(30);      //主机拉高20~40us，我们拉高30us
}

/*-------------------------------------------------*/
/*函数名：等待DHT11的回应                           */
/*参  数：无                                       */
/*返回值：1错误 0正确                               */
/*-------------------------------------------------*/ 
char DHT11_Check(void) 	   
{   
	char timeout;                            //定义一个变量用于超时判断  
	
	timeout = 0;                             //超时变量清零    
	DHT11_IO_IN();                           //IO设置输入模式
    while((DHT11_DQ_IN == 1) && (timeout < 70))//DHT11会拉低40~50us,我们等待70us超时时间	
	{	 
		timeout++;                           //超时变量+1
		delay_us(1);                       	 //延时1us
	} 
	if(timeout >= 70)return 1;               //如果timeout>=70,说明是因为超时退出的while循环，返回1表示错误
	else timeout = 0;                        //反之，说明是因为等到了DHT11拉低IO，退出的while循环，正确并清零timeout
    while((DHT11_DQ_IN == 0) && (timeout < 70))//DHT11拉低后会再次拉高40~50us,,我们等待70us超时时间	
	{ 		
		timeout++;                           //超时变量+1
		delay_us(1);                          //延时1us
	}
	if(timeout >= 70)return 2;               //如果timeout>=70,说明是因为超时退出的while循环，返回2表示错误  
	return 0;                                //反之正确，返回0
}
/*-------------------------------------------------*/
/*函数名：读取一个位                                */
/*参  数：无                                       */
/*返回值：1或0                                     */
/*-------------------------------------------------*/ 
char DHT11_Read_Bit(void) 			 
{
 	char timeout;                          	   //定义一个变量用于超时判断  
	
	timeout = 0;                               //清零timeout	
	while((DHT11_DQ_IN == 1) && (timeout < 40))//每一位数据开始，是12~14us的低电平，我们等40us
	{   
		timeout++;                             //超时变量+1
		delay_us(1);                            //延时1us
	}
	timeout = 0;                               //清零timeout	
	while((DHT11_DQ_IN == 0) && (timeout < 60))//接下来，DHT11会拉高IO，根据拉高的时间判断是0或1，我们等60us
	{  
		timeout++;                             //超时变量+1
		delay_us(1);                            //延时1us
	}
	delay_us(35);                               //延时35us
	if(DHT11_DQ_IN)return 1;                   //如果延时后，是高电平，那么本位接收的是1，返回1
	else return 0;		                       //反之延时后，是低电平，那么本位接收的是0，返回0
}

/*-------------------------------------------------*/
/*函数名：读取一个字节                              */
/*参  数：无                                       */
/*返回值：数据                                      */
/*-------------------------------------------------*/ 
u8 DHT11_Read_Byte(void)    
{        
    char i;                       				//定义一个变量用于for循环  
	char dat;                              		//定义一个变量用于保存数据 
	dat = 0;	                        		//清除保存数据的变量
	for (i = 0; i < 8; i++){              		//一个字节8位，循环8次	
   		dat <<= 1;                    			//左移一位，腾出空位    
	    dat |= DHT11_Read_Bit();      			//读取一位数据
    }						    
    return dat;                   				//返回一个字节的数据
}

/*-------------------------------------------------*/
/*函数名：读取一次数据温湿度                         */
/*参  数：temp:温度值                               */
/*参  数：humi:湿度值                               */
/*返回值：1错误 0正确                               */
/*-------------------------------------------------*/ 
u8 DHT11_Read_Data(u8 *temph,u8 *humih)    
{        
 	u8 buf[5];
	u8 i;
	DHT11_Rst();
	if(DHT11_Check()==0)
	{
		for(i=0;i<5;i++)//读取40位数据
		{
			buf[i]=DHT11_Read_Byte();
		}
		if((buf[0]+buf[1]+buf[2]+buf[3])==buf[4])
		{			
			*humih=buf[0];
//			*humil=buf[1];
			*temph=buf[2];
//			*templ=buf[3];
		}else return 1;
	}else return 2;
	return 0;	    
}

/*-------------------------------------------------*/
/*函数名：初始化DHT11                              */
/*参  数：无                                       */
/*返回值：1错误 0正确                              */
/*-------------------------------------------------*/    	 
char DHT11_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;                  //定义一个IO端口参数结构体
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE); //使能PA端口时钟
	
	GPIO_InitStructure.GPIO_Pin =  GPIO_Pin_6;            //准备设置PA8
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;     //速率50Mhz
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   	  //推免输出方式
	GPIO_Init(GPIOA, &GPIO_InitStructure);            	  //设置PA8	
	DHT11_Rst();                                          //复位DHT11
	return DHT11_Check();                                 //返回DHT11的回复状态
}





