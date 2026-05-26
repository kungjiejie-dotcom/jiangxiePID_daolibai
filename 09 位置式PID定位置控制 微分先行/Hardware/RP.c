#include "stm32f10x.h"                  // Device header

void RP_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC2,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);//72MHz/6=12MHz
	
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_AIN;//模拟输入模式，在该模式下GPIO口无效，断开GPIO防止其输入/出对模拟电压造成干扰，是ADC的专属模式
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5;
	GPIO_InitStructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOA,&GPIO_InitStructure);

	
	ADC_InitTypeDef ADC_InitStructure;
	ADC_InitStructure.ADC_Mode=ADC_Mode_Independent;//单个使用，其他是双ADC模式
	ADC_InitStructure.ADC_DataAlign=ADC_DataAlign_Right;//左对齐
	ADC_InitStructure.ADC_ExternalTrigConv=ADC_ExternalTrigConv_None;//此处选用软件触发，不使用外部触发
	ADC_InitStructure.ADC_ContinuousConvMode=DISABLE;//连续转换模式或单次转换
	ADC_InitStructure.ADC_ScanConvMode=DISABLE;//扫描模式或非扫描模式
	ADC_InitStructure.ADC_NbrOfChannel=1;//通道数目（扫描模式下总共用几个通道）
	ADC_Init(ADC2,&ADC_InitStructure);
	
	ADC_Cmd(ADC2,ENABLE);
	
	ADC_ResetCalibration(ADC2);//开始复位校准，把这一位置1
	while (ADC_GetResetCalibrationStatus(ADC2)==SET);//while循环等待复位完成，获取复位状态，读取本位若为1(SET)，则循环为未完成复位校准在空循环里等待，若为0(RESET)，说明复位校准完成，跳出等待。
	ADC_StartCalibration(ADC2);//启动校准
	while (ADC_GetCalibrationStatus(ADC2)==SET);//获取校准状态
}

uint16_t RP_GetValue(uint8_t n)
{
	if(n==1)
	{
		ADC_RegularChannelConfig(ADC2,ADC_Channel_2,1,ADC_SampleTime_55Cycles5);
	}
	else if(n==2)
	{
		ADC_RegularChannelConfig(ADC2,ADC_Channel_3,1,ADC_SampleTime_55Cycles5);
	}
	else if(n==3)
	{
		ADC_RegularChannelConfig(ADC2,ADC_Channel_4,1,ADC_SampleTime_55Cycles5);
	}
	else if(n==4)
	{
		ADC_RegularChannelConfig(ADC2,ADC_Channel_5,1,ADC_SampleTime_55Cycles5);
	}

	ADC_SoftwareStartConvCmd(ADC2,ENABLE);//软件触发转换
	while(ADC_GetFlagStatus(ADC2,ADC_FLAG_EOC)==RESET);//获取标志位状态,SESET(0)表示未完成，条件为真，执行空循环。
	return ADC_GetConversionValue(ADC2);//ADC获取转换值,读取DR寄存器会自动清楚EOC标志位，故此处无需手动清除标标志位
}
