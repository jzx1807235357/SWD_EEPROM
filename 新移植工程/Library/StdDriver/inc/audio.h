#ifndef _AUDIO_H_
#define _AUDIO_H_

#include "cw3802.h"

#define SOUND_FORMAT_PCM		0
#define SOUND_FORMAT_ADPCM		1

#define SOUND_SAMPLE_RATE_8K	(CLK_Get_SOUND_Freq()/8000UL)
#define SOUND_SAMPLE_RATE_16K	(1000UL)
#define SOUND_SAMPLE_RATE_44K	(CLK_Get_SOUND_Freq()/441000UL)

typedef struct _Sound_InitStruct
{
    uint8_t unsigne_en;
    uint8_t sound_format;
    uint16_t sample_rate;
    uint32_t pcm_frist_value;

} Sound_InitStruct;

__INLINE void Sound_Fill_FIFO0(uint32_t dat)
{
    SOUND->FIFO0 = dat;
}

__INLINE void Sound_Fill_FIFO1(uint32_t dat)
{
    SOUND->FIFO1 = dat;
}

extern void Sound_ClearInt(void);
extern uint8_t Sound_GetInt(void);
extern uint8_t Sound_GetFifoPointer(void);
extern void Sound_EnableInt(void);
extern void Sound_DisableInt(void);
extern void Sound_StructInit(Sound_InitStruct *Initstruct);
extern void Sound_Enable(void);
extern void Sound_Disable(void);
extern void Sound_Set_First_Value(uint32_t value);
#endif

