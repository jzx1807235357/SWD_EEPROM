#include "adc.h"

void ADC_GPIO_Config(void)
{
    GPIO_InitStruct GPIO_Init = {0};
	
    GPIO_Init.GPIO_Pin  = GPIO_PIN_0|GPIO_PIN_1;
    GPIO_Init.GPIO_Dir  = GPIO_DIR_IN;
    GPIO_Init.GPIO_Mode = GPIO_MODE_SF;
    GPIO_StructInit(GPIOA, &GPIO_Init);
		CLK_Disable(CLK_ADC);
}


void ADC_Current_Source_Enable(void)
{
	ADC->CS |=BIT18;
}

void ADC_Current_Source_Disable(void)
{
	ADC->CS &=~BIT18;
}

void ADC_Signal_Rang_Choose(uint8_t sel)
{
	ADC->RC = sel;
}

void ADC_Convert_Mode_Choose(uint8_t sel)
{
	if(SINGAL_MODE == sel)
	{
		ADC->RC &=~BIT2;
	}
	else
	{
		ADC->RC |=BIT2;
	}
}

void ADC_Enable(void)
{
	ADC->CR |=BIT29;
}

void ADC_Disable(void)
{
	ADC->CR &=~BIT29;
}

void ADC_Reset_Hold(void)
{
	ADC->CR |=BIT28;
}

void ADC_Reset_Release(void)
{
	ADC->CR &=~BIT28;
}

void ADC_OOP_Enable(void)
{
	ADC->CR |=BIT27;
}

void ADC_OOP_Disable(void)
{
	ADC->CR &=~BIT27;
}

void ADC_IOP_Enable(void)
{
	ADC->CR |=BIT26;
}

void ADC_IOP_Disable(void)
{
	ADC->CR &=~BIT26;
}

void ADC_Ofs_Trim_Enable(void)
{
	ADC->CR |=BIT25;
}

void ADC_Ofs_Trim_Disable(void)
{
	ADC->CR &=~BIT25;
}

uint32_t ADC_Get_Convert_Value(void)
{
	return ADC->DR;
}

void ADC_Start_Convert(void)
{
	ADC->SS |=BIT0;
}

uint8_t ADC_Check_Convert_Done(void)
{
	return (ADC->SS & 0x01);
}

void ADC_Clear_Convert_Done_Flag(void)
{
	ADC->DR = 0x01;
}

void ADC_StructInit(ADC_InitStruct *Initstruct)
{
	ADC->CR &=~(0x0e080000);
	
	ADC->CR |= (uint32_t)(Initstruct->ofs_cfg << 20) 
				| (uint32_t)(Initstruct->PGA_cfg << 16) 
				| (uint32_t)(Initstruct->ch << 12)
				| (uint32_t)(Initstruct->power_consume << 9)
				| (uint32_t)(Initstruct->covert_time);
}
