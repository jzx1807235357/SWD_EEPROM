#include "audio.h"

void Sound_ClearInt(void)
{
    SOUND->EOFI = 1;
}

uint8_t Sound_GetInt(void)
{
    return (SOUND->SR & BIT3);
}

uint8_t Sound_GetFifoPointer(void)
{
    return (SOUND->SR & BIT1);
}

void Sound_EnableInt(void)
{
    NVIC_EnableIRQ(SOUND_IRQn);
}

void Sound_DisableInt(void)
{
    NVIC_DisableIRQ(SOUND_IRQn);
}

void Sound_Set_First_Value(uint32_t value)
{
	SOUND->PSV = value;
}

//设置采样率 AUDIO_REG2 bit13~0
//10MHz/x = Fs ==> x=10MHz / Fs  eg. Fs=8000Hz x=1250
void Sound_StructInit(Sound_InitStruct *Initstruct)
{
    uint32_t reg_val = 0;

    reg_val = Initstruct->sample_rate;

    if(Initstruct->unsigne_en)
    {
        reg_val |= SOUND_CR_USIGH_EN_Msk;
    }
    else
    {
        reg_val &= ~SOUND_CR_USIGH_EN_Msk;
    }
    if(Initstruct->sound_format == SOUND_FORMAT_ADPCM)
    {
        //adpcm下en_unsign必须为1
        reg_val |= SOUND_CR_ADPCM_EN_Msk;
        reg_val |= SOUND_CR_USIGH_EN_Msk;
    }
    else
    {
        reg_val &= ~SOUND_CR_ADPCM_EN_Msk;
    }

    SOUND->CR = reg_val;
    SOUND->PSV = Initstruct->pcm_frist_value;
}
