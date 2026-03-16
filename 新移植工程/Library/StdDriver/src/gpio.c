#include "gpio.h"

uint32_t GPIO_GetIntStatus(void)
{
	vu32 reg_val;
	
	reg_val = GPIO_MISC->ISR>>16;
	
	while(GPIO_MISC->ISR);
	
	return reg_val;
}

void GPIO_ClearIntStatus(void)
{
	GPIO_MISC->ISR;
	GPIOA->DATA;
}

void GPIO_PUP_Enable(GPIO_Pin_PUP Pin)
{
	GPIO_MISC->PUE |=Pin;
}

void GPIO_PUP_Disable(GPIO_Pin_PUP Pin)
{
	GPIO_MISC->PUE &=~Pin;
}

void GPIO_EnableTriggleInt(void)
{
	NVIC_EnableIRQ(GPIO_IRQn);
}

void GPIO_DisableTriggleInt(void)
{
	NVIC_DisableIRQ(GPIO_IRQn);
}

void GPIO_EnableWakeUpInt(void)
{
	NVIC_EnableIRQ(GPIO_WAKEUP_IRQn);
}

void GPIO_DisableWakeUpInt(void)
{
	NVIC_DisableIRQ(GPIO_WAKEUP_IRQn);
}

void GPIO_SetTriggerEdge(uint32_t Pin, uint8_t edge)
{
	if(edge & GPIO_TRIGGER_RISING)
	{
		GPIO_MISC->IER |= Pin;
	}
	if(edge & GPIO_TRIGGER_FALLING)
	{
		GPIO_MISC->IER |= (Pin<<16);
	}
}

void GPIO_ClrTriggerEdge(uint32_t Pin, uint8_t edge)
{
	if(edge & GPIO_TRIGGER_RISING)
	{
		GPIO_MISC->IER &= ~Pin;
	}
	if(edge & GPIO_TRIGGER_FALLING)
	{
		GPIO_MISC->IER &= ~(Pin<<16);
	}
}

void GPIO_IntMask(uint32_t Pin)
{
	GPIO_MISC->IMR &=~Pin;
}

void GPIO_IntUnMask(uint32_t Pin)
{
	GPIO_MISC->IMR |=Pin;
}

void GPIO_EnableWakeup(uint32_t Pin)
{
	if(Pin<GPIO_PIN_8)
	{
		GPIO_MISC->CR |= (Pin<<24);
	}
	else
	{
		GPIO_MISC->WKE |= (Pin>>8);
	}
}

void GPIO_DisableWakeup(uint32_t Pin)
{
	if(Pin<GPIO_PIN_8)
	{
		GPIO_MISC->CR &= ~(Pin<<24);
	}
	else
	{
		GPIO_MISC->WKE &= ~(Pin>>8);
	}
}

void GPIO_EnableDebounce(uint32_t Pin)
{
	GPIO_MISC->CR |= (Pin<<8);
}

void GPIO_DisableDebounce(uint32_t Pin)
{
	GPIO_MISC->CR &= ~(Pin<<8);
}

void GPIO_Pin54_Misc(uint32_t mode)
{
	if(mode == GPIO_PIN_MISC_NORMAL)
	{
		GPIO_MISC->CR &=~BIT6;
	}
	else
	{
		GPIO_MISC->CR |=BIT6;
	}
}

void GPIO_Pin55_Misc(uint32_t mode)
{
	if(mode == GPIO_PIN_MISC_NORMAL)
	{
		GPIO_MISC->CR &=~BIT7;
	}
	else
	{
		GPIO_MISC->CR |=BIT7;
	}
}

//void GPIO_Pin_ADC_Enable(uint32_t Pin)
//{
//	GPIO_MISC->ADCIOEN |= Pin;
//}

//void GPIO_Pin_ADC_Disable(uint32_t Pin)
//{
//	GPIO_MISC->ADCIOEN &= ~Pin;
//}

uint8_t GPIO_Pin_Read(GPIO_T *GPIOx, uint32_t Pin)
{
	uint8_t bitstatus = 0x00;	
	if((GPIOx->DATA & Pin))
	{
		bitstatus = TRUE;
	}
	else
	{
		bitstatus = FALSE;
	}
	return bitstatus;
}

void GPIO_Pins_Set(GPIO_T *GPIOx, uint32_t Pins)
{
	GPIOx->DATA |= Pins;
}

void GPIO_Pins_Reset(GPIO_T *GPIOx, uint32_t Pins)
{
	GPIOx->DATA &= ~Pins;
}

void GPIO_StructInit(GPIO_T *GPIOx, GPIO_InitStruct *Initstruct)
{
	if(Initstruct->GPIO_Dir == GPIO_DIR_IN)
	{
		GPIOx->DIR |= (Initstruct->GPIO_Pin);
	}
	else
	{
		GPIOx->DIR &= ~(Initstruct->GPIO_Pin);
	}
	
	if(Initstruct->GPIO_Mode == GPIO_MODE_SF)
	{
		GPIOx->MODE |= (Initstruct->GPIO_Pin);
	}
	else
	{
		GPIOx->MODE &= ~(Initstruct->GPIO_Pin);
	}
}


void GPIO_Set_ADCIO(GPIO_T *GPIOx, uint32_t Pins,uint8_t status)
{
	if(status==1)
	{
	  GPIO_MISC->ADCIOEN|=Pins;
	}
	else
	{
	   GPIO_MISC->ADCIOEN&=~Pins;
	}
}
