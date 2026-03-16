#ifndef __UART_H__
#define __UART_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include "cw3802.h"

/*---------------------------------------------------------------------------------------------------------*/
/* UA_LCR constants definitions                                                                            */
/*---------------------------------------------------------------------------------------------------------*/
enum
{
	UART_FRAMESIZE_5=0,
	UART_FRAMESIZE_6,
	UART_FRAMESIZE_7,
	UART_FRAMESIZE_8,
	UART_PARITY_NONE,
	UART_PARITY_ODD,
	UART_PARITY_EVEN,
	UART_STOP_BIT_1,
	UART_STOP_BIT_1_5,
	UART_STOP_BIT_2,
};

#define UART_IIR_IID_THRE	(0x2 << UART_IIR_IID_Pos)
#define UART_IIR_IID_RDA	(0x4 << UART_IIR_IID_Pos)

#define UART_IER_ERBFI		0x01
#define UART_IER_ETBEI		0x02

typedef struct
{
	uint8_t  parity;
	uint8_t  stopbit;
	uint8_t  framesize;
	uint32_t baundrate;
	
}UART_InitStruct;

uint32_t UART_GetIntFlag(void);
void UART_DisableInt(uint32_t u32InterruptFlag );
void UART_EnableInt(uint32_t u32InterruptFlag );
void UART_StructInit(UART_InitStruct *InitStruct);
uint32_t UART_Read(uint8_t *pu8RxBuf, uint32_t u32ReadBytes);
uint32_t UART_Write(uint8_t *pu8TxBuf, uint32_t u32WriteBytes);

#ifdef __cplusplus
}
#endif

#endif //__UART_H__
