#include "usart.h"
#include "stm32f10x.h"

void Clear_Buffer(void);//Çå¿Õ»º´æ	
void initair780(void);
void Sys_Soft_Reset(void);
void errorLog(int num);
unsigned char nibble2c(unsigned char c);
unsigned char hex2c(unsigned char c1, unsigned char c2);
unsigned int sendCommandHex(char *Command, unsigned long Timeout, unsigned char Retry);
unsigned int sendCommand(char *Command, char *Response, unsigned long Timeout, unsigned char Retry);
unsigned int sendCommandReceive2Keyword(char *Command, char *Response, char *Response2, unsigned long Timeout, unsigned char Retry);

