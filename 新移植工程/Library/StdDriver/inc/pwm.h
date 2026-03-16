#ifndef _PWM_H_
#define _PWM_H_

#include "cw3802.h"

typedef struct _PWM_InitStrcut
{
    uint16_t freq;
	uint8_t  duty;
	uint8_t  deadzone_count;
    uint8_t pwm_select;
} PWM_InitStrcut;

#define PWM_1_SELECT	0x01
#define PWM_2_SELECT	0x02
#define PWM_3_SELECT	0x04
#define PWM_4_SELECT	0x08

extern void PWM_DeadZone_Enable(uint8_t pwm_select);
extern void PWM_DeadZone_Disable(uint8_t pwm_select);
extern void PWM_SetFreqDuty(uint8_t pwm_select, uint32_t pwm_freq, uint32_t duty);
extern void PWM_SetDeadZone(uint8_t pwm_select, uint16_t deadzone_count);
extern void PWM_Enable(uint8_t pwm_select);
extern void PWM_Disable(uint8_t pwm_select);
extern void PWM_StructInit(PWM_InitStrcut *Initstruct);
#endif

