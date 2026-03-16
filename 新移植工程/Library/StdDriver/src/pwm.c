#include "pwm.h"

/*-------------------------------------------------*/
// PWM_Freq 40MHz/4 = 10MHz 默认
// 16MHz / 1024 / 8 = 1.22kHz 默认

void PWM_Enable(uint8_t pwm_select)
{
	uint32_t reg_val;
	
	reg_val = PWM->CR;
	reg_val |=pwm_select;
	PWM->CR = reg_val;
}

void PWM_Disable(uint8_t pwm_select)
{
	uint32_t reg_val;
	
	reg_val = PWM->CR;
	reg_val &=~pwm_select;
	PWM->CR = reg_val;
}

void PWM_DeadZone_Enable(uint8_t pwm_select)
{
	if(pwm_select & PWM_1_SELECT || pwm_select & PWM_2_SELECT)
	{
		PWM->CR |=PWM_CR_DEAD_ZONE1_EN_Msk;
	}
	
	if(pwm_select & PWM_3_SELECT || pwm_select & PWM_4_SELECT)
	{
		PWM->CR |=PWM_CR_DEAD_ZONE2_EN_Msk;
	}
}

void PWM_DeadZone_Disable(uint8_t pwm_select)
{
	if(pwm_select & PWM_1_SELECT || pwm_select & PWM_2_SELECT)
	{
		PWM->CR &=~PWM_CR_DEAD_ZONE1_EN_Msk;
	}
	
	if(pwm_select & PWM_3_SELECT || pwm_select & PWM_4_SELECT)
	{
		PWM->CR &=~PWM_CR_DEAD_ZONE2_EN_Msk;
	}
}

//占空比0~100
void PWM_SetFreqDuty(uint8_t pwm_select, uint32_t pwm_freq, uint32_t duty)
{
	uint32_t reg_val;
	
	if(pwm_select & PWM_1_SELECT)
	{
		CLK_Get_Fsys();//16MHZ
		
		*(vu16*)(0x10000002)=(16000000/5/pwm_freq);   //=16MHZ/1023/pwm_freq
		
		PWM->MC1 =5;							    //CLK_Get_PWM_Freq() / pwm_freq;		
		//PWM->MC1 = CLK_Get_PWM_Freq() / pwm_freq;
		reg_val = PWM->MC1;
		PWM->DC1 = (reg_val * (100 - duty)) / 100;
	}
	if(pwm_select & PWM_2_SELECT)
	{
		CLK_Get_Fsys();//16MHZ
		
		*(vu16*)(0x10000002)=(16000*1000/1024/pwm_freq);   //=16MHZ/1023/pwm_freq
		
		PWM->MC2 =1023;							//CLK_Get_PWM_Freq() / pwm_freq;	
		reg_val = PWM->MC2;
		PWM->DC2 = (reg_val * (100 - duty)) / 100;		
	}
	if(pwm_select & PWM_3_SELECT)
	{
		CLK_Get_Fsys();//16MHZ
		
		*(vu16*)(0x10000002)=(16000*1000/1024/pwm_freq);   //=16MHZ/1023/pwm_freq
		
		PWM->MC3 =1023;							//CLK_Get_PWM_Freq() / pwm_freq;
		//PWM->MC3 = CLK_Get_PWM_Freq() / pwm_freq;
		reg_val = PWM->MC3;
		PWM->DC3 = (reg_val * (100 - duty)) / 100;		
	}
	if(pwm_select & PWM_4_SELECT)
	{
		CLK_Get_Fsys();//16MHZ
		
		*(vu16*)(0x10000002)=(16000*1000/1024/pwm_freq);   //=16MHZ/1023/pwm_freq
		
		PWM->MC4 =1023;							//CLK_Get_PWM_Freq() / pwm_freq;
		//PWM->MC4 = CLK_Get_PWM_Freq() / pwm_freq;
		reg_val = PWM->MC4;
		PWM->DC4 = (reg_val * (100 - duty)) / 100;		
	}
}

void PWM_SetDeadZone(uint8_t pwm_select, uint16_t deadzone_count)
{
    uint32_t reg_val;
	  uint32_t temp;

    reg_val = PWM->CR;

    if(pwm_select & PWM_1_SELECT)
    {
		temp = deadzone_count;
		temp <<=8;
		reg_val |=temp;
    }

    if(pwm_select & PWM_2_SELECT)
    {
		temp = deadzone_count;
		temp <<=8;
		reg_val |=temp;
    }

    if(pwm_select & PWM_3_SELECT)
    {
		temp = deadzone_count;
		temp <<=12;
		reg_val |=temp;		
    }

    if(pwm_select & PWM_4_SELECT)
    {
		temp = deadzone_count;
		temp <<=12;
		reg_val |=temp;
    }

    PWM->CR = reg_val;	
}

void PWM_StructInit(PWM_InitStrcut *Initstruct)
{
	PWM_SetFreqDuty(Initstruct->pwm_select, Initstruct->freq, Initstruct->duty);
	PWM_SetDeadZone(Initstruct->pwm_select, Initstruct->deadzone_count);
}
