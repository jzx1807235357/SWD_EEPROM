#ifndef _GPIO_H_
#define _GPIO_H_

#include "stdint.h"
#include "cw3802.h"

enum
{
	GPIO_DIR_OUT=0,
	GPIO_DIR_IN,
	GPIO_MODE_GP,
	GPIO_MODE_SF,
	GPIO_PIN_MISC_NORMAL,
	GPIO_PIN_MISC_PWMOUT,
	
	GPIO_TRIGGER_RISING = 0x10,
	GPIO_TRIGGER_FALLING = 0x20,
	GPIO_TRIGGER_BOTH = 0x30,
};

typedef enum
{
	GPIO_Pin_0_PUP=0x00000001,
	GPIO_Pin_1_PUP=0x00000002,
	GPIO_Pin_2_PUP=0x00000004,
	GPIO_Pin_3_PUP=0x00000008,
	GPIO_Pin_4_PUP=0x00000010,
	GPIO_Pin_5_PUP=0x00000020,
	GPIO_Pin_6_PUP=0x00000040,
	GPIO_Pin_7_PUP=0x00000080,
	GPIO_Pin_8_PUP=0x00000100,
	GPIO_Pin_9_PUP=0x00000200,
	GPIO_Pin_10_PUP=0x00000400,
	GPIO_Pin_11_PUP=0x00000800,
	GPIO_Pin_12_PUP=0x00001000,
	GPIO_Pin_13_PUP=0x00002000,
	GPIO_Pin_14_PUP=0x00004000,
	GPIO_Pin_15_PUP=0x00008000,	
	GPIO_Pin_16_23_PUP=0x00010000,
	GPIO_Pin_24_31_PUP=0x00020000,
	GPIO_Pin_32_39_PUP=0x00040000,
	GPIO_Pin_40_47_PUP=0x00080000,	
	GPIO_Pin_48_55_PUP=0x00100000,
	GPIO_Pin_56_PUP=0x00200000,
}GPIO_Pin_PUP;

#define GPIO_PIN_0			(uint32_t)0x00000001
#define GPIO_PIN_1			(uint32_t)0x00000002
#define GPIO_PIN_2			(uint32_t)0x00000004
#define GPIO_PIN_3			(uint32_t)0x00000008
#define GPIO_PIN_4			(uint32_t)0x00000010
#define GPIO_PIN_5			(uint32_t)0x00000020
#define GPIO_PIN_6			(uint32_t)0x00000040
#define GPIO_PIN_7			(uint32_t)0x00000080
#define GPIO_PIN_8			(uint32_t)0x00000100
#define GPIO_PIN_9			(uint32_t)0x00000200
#define GPIO_PIN_10			(uint32_t)0x00000400
#define GPIO_PIN_11			(uint32_t)0x00000800
#define GPIO_PIN_12			(uint32_t)0x00001000
#define GPIO_PIN_13			(uint32_t)0x00002000
#define GPIO_PIN_14			(uint32_t)0x00004000
#define GPIO_PIN_15			(uint32_t)0x00008000
#define GPIO_PIN_16			(uint32_t)0x00010000
#define GPIO_PIN_17			(uint32_t)0x00020000
#define GPIO_PIN_18			(uint32_t)0x00040000
#define GPIO_PIN_19			(uint32_t)0x00080000
#define GPIO_PIN_20			(uint32_t)0x00100000
#define GPIO_PIN_21			(uint32_t)0x00200000
#define GPIO_PIN_22			(uint32_t)0x00400000
#define GPIO_PIN_23			(uint32_t)0x00800000
#define GPIO_PIN_24			(uint32_t)0x01000000
#define GPIO_PIN_25			(uint32_t)0x02000000
#define GPIO_PIN_26			(uint32_t)0x04000000
#define GPIO_PIN_27			(uint32_t)0x08000000
#define GPIO_PIN_28			(uint32_t)0x10000000
#define GPIO_PIN_29			(uint32_t)0x20000000
#define GPIO_PIN_30			(uint32_t)0x40000000
#define GPIO_PIN_31			(uint32_t)0x80000000

#define GPIO_PIN_32			(uint32_t)0x00000001
#define GPIO_PIN_33			(uint32_t)0x00000002
#define GPIO_PIN_34			(uint32_t)0x00000004
#define GPIO_PIN_35			(uint32_t)0x00000008
#define GPIO_PIN_36			(uint32_t)0x00000010
#define GPIO_PIN_37			(uint32_t)0x00000020
#define GPIO_PIN_38			(uint32_t)0x00000040
#define GPIO_PIN_39			(uint32_t)0x00000080
#define GPIO_PIN_40			(uint32_t)0x00000100
#define GPIO_PIN_41			(uint32_t)0x00000200
#define GPIO_PIN_42			(uint32_t)0x00000400
#define GPIO_PIN_43			(uint32_t)0x00000800
#define GPIO_PIN_44			(uint32_t)0x00001000
#define GPIO_PIN_45			(uint32_t)0x00002000
#define GPIO_PIN_46			(uint32_t)0x00004000
#define GPIO_PIN_47			(uint32_t)0x00008000
#define GPIO_PIN_48			(uint32_t)0x00010000
#define GPIO_PIN_49			(uint32_t)0x00020000
#define GPIO_PIN_50			(uint32_t)0x00040000
#define GPIO_PIN_51			(uint32_t)0x00080000
#define GPIO_PIN_52			(uint32_t)0x00100000
#define GPIO_PIN_53			(uint32_t)0x00200000
#define GPIO_PIN_54			(uint32_t)0x00400000
#define GPIO_PIN_55			(uint32_t)0x00800000
#define GPIO_PIN_56			(uint32_t)0x01000000



#define GPIO_PIN_ALL		(uint32_t)0xffffffff
#define GPIO_PIN_0_7		(uint32_t)0x000000ff
#define GPIO_PIN_8_15		(uint32_t)0x0000ff00
#define GPIO_PIN_16_23		(uint32_t)0x00ff0000
#define GPIO_PIN_24_31		(uint32_t)0xff000000

#define SWD_CLK_PIN			GPIO_PIN_3
#define SWD_DAT_PIN			GPIO_PIN_4

#define SPI_MOSI_PIN		GPIO_PIN_5
#define SPI_CLK_PIN			GPIO_PIN_6
#define SPI_MISO_PIN		GPIO_PIN_7
#define SPI_CS_PIN			GPIO_PIN_8

#define UART_TX_PIN			GPIO_PIN_9
#define UART_RX_PIN			GPIO_PIN_10

#define I2C_SCL_PIN			GPIO_PIN_11
#define I2C_SDA_PIN			GPIO_PIN_12

#define PWM1_OUT_PIN		GPIO_PIN_13
#define PWM2_OUT_PIN		GPIO_PIN_14
#define PWM3_OUT_PIN		GPIO_PIN_22
#define PWM4_OUT_PIN		GPIO_PIN_23

#define AUDIO_OUT1_PIN		GPIO_PIN_15
#define AUDIO_OUT2_PIN		GPIO_PIN_16

#define LCD_COM0_PIN		GPIO_PIN_17
#define LCD_COM1_PIN		GPIO_PIN_18
#define LCD_COM2_PIN		GPIO_PIN_19
#define LCD_COM3_PIN		GPIO_PIN_20
#define LCD_COM4_PIN		GPIO_PIN_21
#define LCD_COM5_PIN		GPIO_PIN_22
#define LCD_COM6_PIN		GPIO_PIN_23
#define LCD_COM7_PIN		GPIO_PIN_24

#define LCD_SEG0_PIN		GPIO_PIN_24
#define LCD_SEG1_PIN		GPIO_PIN_25
#define LCD_SEG2_PIN		GPIO_PIN_26
#define LCD_SEG3_PIN		GPIO_PIN_27
#define LCD_SEG4_PIN		GPIO_PIN_28
#define LCD_SEG5_PIN		GPIO_PIN_29
#define LCD_SEG6_PIN		GPIO_PIN_30
#define LCD_SEG7_PIN		GPIO_PIN_31
#define LCD_SEG8_PIN		GPIO_PIN_0
#define LCD_SEG9_PIN		GPIO_PIN_1
#define LCD_SEG10_PIN		GPIO_PIN_2
#define LCD_SEG11_PIN		GPIO_PIN_3
#define LCD_SEG12_PIN		GPIO_PIN_4
#define LCD_SEG13_PIN		GPIO_PIN_5
#define LCD_SEG14_PIN		GPIO_PIN_6
#define LCD_SEG15_PIN		GPIO_PIN_7
#define LCD_SEG16_PIN		GPIO_PIN_8
#define LCD_SEG17_PIN		GPIO_PIN_9
#define LCD_SEG18_PIN		GPIO_PIN_10
#define LCD_SEG19_PIN		GPIO_PIN_11
#define LCD_SEG20_PIN		GPIO_PIN_12
#define LCD_SEG21_PIN		GPIO_PIN_13
#define LCD_SEG22_PIN		GPIO_PIN_14
#define LCD_SEG23_PIN		GPIO_PIN_15
#define LCD_SEG24_PIN		GPIO_PIN_16
#define LCD_SEG25_PIN		GPIO_PIN_17
#define LCD_SEG26_PIN		GPIO_PIN_18
#define LCD_SEG27_PIN		GPIO_PIN_19
#define LCD_SEG28_PIN		GPIO_PIN_20
#define LCD_SEG29_PIN		GPIO_PIN_21
#define LCD_SEG30_PIN		GPIO_PIN_22
#define LCD_SEG31_PIN		GPIO_PIN_23

#define LCD_SEG8_31_PINS		(uint32_t)0x00ffffff

typedef struct _GOIO_InitStruct
{
    uint32_t GPIO_Pin;
    uint8_t GPIO_Mode;
    uint8_t GPIO_Dir;
} GPIO_InitStruct;

extern uint32_t GPIO_GetIntStatus(void);
extern void GPIO_ClearIntStatus(void);
extern void GPIO_PUP_Disable(GPIO_Pin_PUP Pin);
extern void GPIO_PUP_Enable(GPIO_Pin_PUP Pin);
extern void GPIO_IntMask(uint32_t Pin);
extern void GPIO_IntUnMask(uint32_t Pin);
extern void GPIO_EnableTriggleInt(void);
extern void GPIO_DisableTriggleInt(void);
extern void GPIO_EnableWakeUpInt(void);
extern void GPIO_DisableWakeUpInt(void);
extern void GPIO_SetTriggerEdge(uint32_t Pin, uint8_t edge);
extern void GPIO_ClrTriggerEdge(uint32_t Pin, uint8_t edge);
extern void GPIO_EnableWakeup(uint32_t Pin);
extern void GPIO_DisableWakeup(uint32_t Pin);
extern void GPIO_EnableDebounce(uint32_t Pin);
extern void GPIO_DisableDebounce(uint32_t Pin);
extern void GPIO_Pin54_Misc(uint32_t mode);
extern void GPIO_Pin55_Misc(uint32_t mode);
extern void GPIO_Pin_ADC_Enable(uint32_t Pin);
extern void GPIO_Pin_ADC_Disable(uint32_t Pin);
extern uint8_t GPIO_Pin_Read(GPIO_T *GPIOx, uint32_t Pin);
extern void GPIO_Pins_Set(GPIO_T *GPIOx, uint32_t Pins);
extern void GPIO_Pins_Reset(GPIO_T *GPIOx, uint32_t Pins);
extern void GPIO_StructInit(GPIO_T *GPIOx, GPIO_InitStruct *Initstruct);

void GPIO_Set_ADCIO(GPIO_T *GPIOx, uint32_t Pins,uint8_t status);
#endif
