#ifndef _ADC_H_
#define _ADC_H_

#include "cw3802.h"

#define SMALL_SIGNAL	0x00
#define LARGE_SIGNAL	0x03

#define SINGAL_MODE		0x00
#define CONTINUE_MODE	0x01

typedef struct _ADC_InitStruct
{
	uint8_t ofs_cfg;
	uint8_t PGA_cfg;
	uint8_t ch;
	uint8_t covert_time;
	uint8_t power_consume;

} ADC_InitStruct;

extern void ADC_StructInit(ADC_InitStruct *Initstruct);
extern void ADC_Convert_Mode_Choose(uint8_t sel);
extern void ADC_Signal_Rang_Choose(uint8_t rang_sel);
extern void ADC_Start_Convert(void);
extern uint8_t ADC_Check_Convert_Done(void);
extern void ADC_Clear_Convert_Done_Flag(void);
extern void ADC_Ofs_Trim_Disable(void);
extern void ADC_Ofs_Trim_Enable(void);
extern void ADC_IOP_Disable(void);
extern void ADC_IOP_Enable(void);
extern void ADC_OOP_Disable(void);
extern void ADC_OOP_Enable(void);
extern void ADC_Reset_Release(void);
extern void ADC_Reset_Hold(void);
extern void ADC_Disable(void);
extern void ADC_Enable(void);
extern void ADC_Current_Source_Disable(void);
extern void ADC_Current_Source_Enable(void);


void ADC_GPIO_Config(void);
#endif
