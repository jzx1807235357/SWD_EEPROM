/**********************************************/
//  2021.4.26
//  
/**********************************************/


#include "gpio.h"


//**************************************************//
// 获取触发IO中断标志，读取后自动清0。
// 返回bit15~bit0 对应IO中断15~0
//**************************************************//
uint32_t GPIO_GetIntStatus(void)
{
	vu32 reg_val;
	
	reg_val = GPIO_MISC->ISR>>16;
	
	return reg_val;
}


//**************************************************//
// 清IO中断标志，读取后自动清0。
// 
//**************************************************//
void GPIO_ClearIntStatus(void)
{
	vu32 r;
	
	r = GPIO_MISC->ISR;
	r = GPIOA->DATA;
}

//**************************************************//
//  GPIO0到GPIO31 内部上拉电阻使能
// 
//**************************************************//

void GPIO_PUP_Enable(GPIO_Pin_PUP Pin)
{
	GPIO_MISC->PUE |=Pin;
}


//**************************************************//
// GPIO0到GPIO31 内部上拉电阻废除
// 
//**************************************************//
void GPIO_PUP_Disable(GPIO_Pin_PUP Pin)
{
	GPIO_MISC->PUE &=~Pin;
}


//**************************************************//
// IO中断使能
// 
//**************************************************//
void GPIO_EnableTriggleInt(void)
{
	NVIC_EnableIRQ(GPIO_IRQn);
}

//**************************************************//
// 取消IO中断
// 
//**************************************************//
void GPIO_DisableTriggleInt(void)
{
	NVIC_DisableIRQ(GPIO_IRQn);
}


//**************************************************//
// IO唤醒中断使能
// 
//**************************************************//
void GPIO_EnableWakeUpInt(void)
{
	NVIC_EnableIRQ(GPIO_WAKEUP_IRQn);
}


//**************************************************//
// 取消IO唤醒中断
// 
//**************************************************//
void GPIO_DisableWakeUpInt(void)
{
	NVIC_DisableIRQ(GPIO_WAKEUP_IRQn);
}


//**************************************************//
// 设置IO中断触发模式
// PIN范围设置  GPIO15 ~ GPIO0
// BIT31~BIT16：对应GPIO15~GPIO0 下沿中断使能
// BIT15~BIT0： 对应GPIO15~GPIO0  上沿中断使能
//**************************************************//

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

//**************************************************//
// 设置IO中断触发模式
// PIN范围设置  GPIO15 ~ GPIO0
// BIT31~BIT16：对应GPIO15~GPIO0  取消下沿中断使能
// BIT15~BIT0： 对应GPIO15~GPIO0  取消上沿中断使能
//**************************************************//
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




//**************************************************//
// 使能对应IO中断   IO范围 GPIO15~GPIO0
// 
//**************************************************//
void GPIO_IntMask(uint32_t Pin)
{
	GPIO_MISC->IMR |=Pin;
}

//**************************************************//
// 取消使能对应IO中断   IO范围 GPIO15~GPIO0
// 
//**************************************************//
void GPIO_IntUnMask(uint32_t Pin)
{
	GPIO_MISC->IMR &=~Pin;
}


//**************************************************//
// 使能IO唤醒   IO范围 GPIO15~GPIO0
// GPIO7~GPIO0: GPIO_MISC->CR BIT31~BIT24
// GPIO15~GPIO8: GPIO_MISC->WKE BIT7~BIT0
//**************************************************//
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


//**************************************************//
// 取消使能IO唤醒   IO范围 GPIO15~GPIO0
// GPIO7~GPIO0: GPIO_MISC->CR BIT31~BIT24
// GPIO15~GPIO8: GPIO_MISC->WKE BIT7~BIT0
//**************************************************//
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


//**************************************************//
// 使能IO去抖   IO范围 GPIO15~GPIO0
// GPIO15~GPIO0: GPIO_MISC->CR BIT23~BIT8
// 
//**************************************************//
void GPIO_EnableDebounce(uint32_t Pin)
{
	GPIO_MISC->CR |= (Pin<<8);
}

//**************************************************//
// 取消使能IO去抖   IO范围 GPIO15~GPIO0
// GPIO15~GPIO0: GPIO_MISC->CR BIT23~BIT8
// 
//**************************************************//
void GPIO_DisableDebounce(uint32_t Pin)
{
	GPIO_MISC->CR &= ~(Pin<<8);
}

//**************************************************//
// GPIO54模式设置   
// 0：GPIO
// 1: PWM4 mode
//**************************************************//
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


//**************************************************//
// GPIO55模式设置   
// 0：GPIO
// 1: PWM4 mode
//**************************************************//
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

//**************************************************//
// 当GPIO设置为输入状态，通过此函数读取GPIO电平状态 
// 0：low
// 1: high
//**************************************************//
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


//**************************************************//
// 当GPIO设置为输出状态，通过此函数对相应GPIO置1 
// 
//**************************************************//
void GPIO_Pins_Set(GPIO_T *GPIOx, uint32_t Pins)
{
	GPIOx->DATA |= Pins;
}

//**************************************************//
// 当GPIO设置为输出状态，通过此函数对相应GPIO置0 
// 
//**************************************************//
void GPIO_Pins_Reset(GPIO_T *GPIOx, uint32_t Pins)
{
	GPIOx->DATA &= ~Pins;
}


//**************************************************//
// GPIO初始化设置函数
// 设置GPIO方向，以及GPIO模式
//**************************************************//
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

//**************************************************//
// GPIO使能ADC，取消使能ADC功能函数
// status 1：ADC   0: GPIO
//**************************************************//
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
