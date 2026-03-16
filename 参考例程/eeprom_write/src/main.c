#include "cw3802.h"



//////////////////////////////////////////////////////////
/**********************************************/
//  2021.4.26修正
//  本样例主要对eeprom 0x10000开始的地址进行字节编程及校验，
/**********************************************/

//////////////////////////////////////////////////////////

int SaveEEP1dada(vu32 EEPaddr, vu32 Udata)
{
	int errc;
	uint32_t r_data;

	errc = 0;

		*(vu32*)(EEPaddr) = Udata; //Delay_ms(10); 		//write mtp, cpu hold		

		r_data = *(vu32*)(EEPaddr); 		//read eeprom
		if(r_data!=Udata) 
		{
				return errc;
		}

	return errc;
}

int SaveEEP2dada(vu32 EEPaddr, vu32 Udata)
{
	int errc;
	errc = SaveEEP1dada(EEPaddr,Udata);
	return errc;
}



int main(void)
{	
		// wirte e2prom

		*(vu32*)(0x10000150ul) &= ~BIT10; 	//Enalbe mtp write voltag		
		
		*(vu32*)(0x04000040ul) = 0xA; 	//enalbe write EEPROM
									
		SaveEEP2dada(0x10000,0xaa55aa55);
									
		*(vu32*)(0x04000040ul) = 0x00; 	//disalbe write EEPROM
		*(vu32*)(0x10000150ul) |= BIT10; 	//disalbe mtp write voltag	
			
	while(1)
	{
			;
	}	
}
