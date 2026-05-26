#include "stm32f10x.h"                  // Device header

void Encoder_Init(void)
{
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3,ENABLE);//TIM2被用于输出PWM，输入捕获定时器换到TIM3
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);//GPIO时钟查看引脚定义表

	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IPU;//使用上拉输入模式，单片机是弱上拉，强下拉，浮空输入易受干扰。而对于复用输出，本处是用于读取输入的。
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_6|GPIO_Pin_7;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;
	TIM_TimeBaseInitStructure.TIM_ClockDivision=TIM_CKD_DIV1;
	TIM_TimeBaseInitStructure.TIM_CounterMode=TIM_CounterMode_Up;
	TIM_TimeBaseInitStructure.TIM_Period=65536-1;							//ARR自动重装值，此处设置了最大值防止计数溢出
	TIM_TimeBaseInitStructure.TIM_Prescaler=1-1;						//PSC预分频器，标准频率=72M/PSC,此处设置0,不分频,编码器的时钟直接驱动计数器
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter=0;
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStructure);

	TIM_ICInitTypeDef TIM_ICInitStructure;
	TIM_ICStructInit(&TIM_ICInitStructure);
	TIM_ICInitStructure.TIM_Channel=TIM_Channel_1;//此处不能或，GPIO_Pin的定义为any of，Channel是one of
	TIM_ICInitStructure.TIM_ICFilter=0xF;
//	TIM_ICInitStructure.TIM_ICPolarity=TIM_ICPolarity_Rising;//此处给上升沿代表高低电平不反转。也可以删掉
	TIM_ICInit(TIM3,&TIM_ICInitStructure);
	TIM_ICInitStructure.TIM_Channel=TIM_Channel_2;
	TIM_ICInitStructure.TIM_ICFilter=0xF;
//	TIM_ICInitStructure.TIM_ICPolarity=TIM_ICPolarity_Rising;//此处给上升沿代表高低电平不反转。与下面重复配置了也可以删掉
	TIM_ICInit(TIM3,&TIM_ICInitStructure);

	TIM_EncoderInterfaceConfig(TIM3,TIM_EncoderMode_TI12,TIM_ICPolarity_Rising,TIM_ICPolarity_Falling);//要在ICInit下面，覆盖上面

	TIM_Cmd(TIM3,ENABLE);

}

int16_t Encoder_Get(void)
{
	int16_t Temp;
	Temp=TIM_GetCounter(TIM3);
	TIM_SetCounter(TIM3,0);
	return Temp;

}

