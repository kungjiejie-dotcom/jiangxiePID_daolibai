#ifndef __SERIAL_H
#define __SERIAL_H

#include <stdio.h>

void Serial_Init(void);
void Serial_SendByte(uint8_t Byte);
void Serial_SendArray(uint8_t *Array,uint16_t Length);//指针类型，指向待发送数组的首地址;由于数组无法判定是否结束，故再传递16位的Length
void Serial_SendString(char *String);//发送字符串
uint32_t Serial_Pow(uint32_t X,uint32_t Y);//函数的返回值等于X^Y

void Serial_SendNumber(uint32_t Number,uint8_t Length);//发送数字
void Serial_Printf(char *format,...);//可变参数

uint8_t Serial_GetRxFlag(void);
uint8_t Serial_GetRxData(void);


#endif
