#include "timer_misc.h"


uint8_t change_status;

void Timer0_Int_Usr_Handler(void)
{
	//printf("Timer0\r\n");
	

	
}

void Timer1_Int_Usr_Handler(void)
{
	//printf("Timer1\r\n");
}

void Timer_Init(void)
{
	TIMER_InitStruct TIMER_Init={0};

	
	CLK_Disable(CLK_TIM);
	Timer_Disable(TIMER0);
	Timer_DisableInt(TIMER0);


	TIMER_Init.load_counter = 1048632;   // 500ms

	
	TIMER_Init.run_mode = TIMER_MODE_DOWNCOUNT;
	Timer_StructInit(TIMER0,&TIMER_Init);
	
	Timer_Enable(TIMER0);
	Timer_EnableInt(TIMER0);
	CLK_Enable(CLK_TIM);
}

