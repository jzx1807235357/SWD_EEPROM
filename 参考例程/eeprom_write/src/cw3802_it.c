#include "cw3802.h"
#include "timer_misc.h"
//#include "usb.h"


//void Reset_Handler(void);
//void NMI_Handler(void);
//void HardFault_Handler(void);
//void SVC_Handler(void);
//void PendSV_Handler(void);
//void SysTick_Handler(void);
//void WDT_Int_Handler(void);
void Timer0_Int_Handler(void);
//void Timer1_Int_Handler(void);
//void GPIO_Int_Handler(void);
//void GPIO_WakeUp_Int_Handler(void);
//void Sound_Int_Handler(void);
//void USB_Int_Handler(void);
//void Uart_Int_Handler(void);
//void Lcd_PowerDownReady_Handler(void);
//void Lcd_WakeUpDone_Handler(void);
//void Lcd_FrameCount_Handler(void);
//void Low_Voltage_Int_Handler(void);
//void SPI_Int_Handler(void);
//void I2C_Int_Handler(void);
//void Handler14(void);
//void RTC_Int_Handler(void);
//void ADC_Int_Handler(void);
//void ADC_Fall_Int_Handler(void);
//void ADC_Rise_Int_Handler(void);
//////////////////////////////////////////////
void Timer0_Int_Handler(void)
{
	if (Timer_GetIntFlag(TIMER0))
	{
		Timer_ClearIntFlag(TIMER0);
		Timer0_Int_Usr_Handler();
	}
}



