; *------- <<< Use Configuration Wizard in Context Menu >>> ------------------


; <h> Stack Configuration
;   <o> Stack Size (in Bytes) <0x0-0xFFFFFFFF:8>
; </h>

Stack_Size      EQU     0x00000600

                AREA    STACK, NOINIT, READWRITE, ALIGN=3
Stack_Mem       SPACE   Stack_Size
__initial_sp


; <h> Heap Configuration
;   <o>  Heap Size (in Bytes) <0x0-0xFFFFFFFF:8>
; </h>

Heap_Size       EQU     0x00000600

                AREA    HEAP, NOINIT, READWRITE, ALIGN=3
__heap_base
Heap_Mem        SPACE   Heap_Size
__heap_limit


                PRESERVE8
                THUMB


; Vector Table Mapped to Address 0 at Reset

                AREA    RESET, DATA, READONLY
                EXPORT  __Vectors

__Vectors       DCD     __initial_sp              ; Top of Stack				0x00
                DCD     Reset_Handler             ; Reset Handler				0x04
                DCD     NMI_Handler               ; NMI Handler					0x08
                DCD     HardFault_Handler         ; Hard Fault Handler			0x0c
                DCD     0                         ; Reserved					0x10
                DCD     0                         ; Reserved					0x14
                DCD     0                         ; Reserved					0x18
                DCD     0                         ; Reserved					0x1c
                DCD     0                         ; Reserved					0x20
                DCD     0                         ; Reserved					0x24
                DCD     0                         ; Reserved					0x28
                DCD     SVC_Handler               ; SVCall Handler				0x2c
                DCD     0                         ; Reserved					0x30
                DCD     0                         ; Reserved					0x34
                DCD     PendSV_Handler            ; PendSV Handler				0x38
                DCD     SysTick_Handler           ; SysTick Handler				0x3c

                ; External Interrupts

				DCD     WDT_Int_Handler								;WDT					0x40
				DCD     Timer0_Int_Handler							;Timer0					0x44
				DCD     Timer1_Int_Handler							;Timer1					0x48
				DCD     GPIO_Int_Handler							;GPIO					0x4c
				DCD     GPIO_WakeUp_Int_Handler						;GPIO Wakeup			0x50
				DCD     Sound_Int_Handler							;Sound					0x54
				DCD     USB_Int_Handler								;USB					0x58
				DCD     Uart_Int_Handler							;UART					0x5c
				DCD     Lcd_PowerDownReady_Handler					;LCD POWERDOWN READER	0x60
				DCD     Lcd_WakeUpDone_Handler						;LCD WAKEUP DONE		0x64
				DCD     Lcd_FrameCount_Handler						;LCD FRAME COUNT		0x68
				DCD     Low_Voltage_Int_Handler						;LOW VOLTAGE			0x6c
				DCD		SPI_Int_Handler								;SPI					0x70
				DCD		I2C_Int_Handler								;I2C					0x74
				DCD		0											;Reserved				0x78
				DCD		RTC_Int_Handler								;RTC					0x7c
				DCD		ADC_Int_Handler								;ADC					0x80
				DCD		ADC_Fall_Int_Handler						;ADC_int_fail			0x84
				DCD		ADC_Rise_Int_Handler						;ADC_int_raise			0x88
                AREA    |.text|, CODE, READONLY


; Reset Handler
Reset_Handler   PROC
                EXPORT  Reset_Handler             [WEAK]
             
                IMPORT  __main

				LDR R0, =0x00000400
WaitPLL	
				NOP
				NOP
				NOP	
				SUBS R0,R0,#1
				BNE WaitPLL


				
				LDR     R0, =__main
				BX      R0
				
				ENDP


; Dummy Exception Handlers (infinite loops which can be modified)                

NMI_Handler     PROC
                EXPORT  NMI_Handler               [WEAK]
                B       .
                ENDP
HardFault_Handler\
                PROC
                EXPORT  HardFault_Handler         [WEAK]

                B       .
                ENDP
SVC_Handler     PROC
                EXPORT  SVC_Handler               [WEAK]
                B       .
                ENDP
PendSV_Handler  PROC
                EXPORT  PendSV_Handler            [WEAK]
                B       .
                ENDP
SysTick_Handler PROC
                EXPORT  SysTick_Handler           [WEAK]
                B       .
                ENDP

Default_Handler PROC
				EXPORT  WDT_Int_Handler             	  	[WEAK]
				EXPORT  Timer0_Int_Handler             	  	[WEAK]
				EXPORT  Timer1_Int_Handler             	  	[WEAK]
				EXPORT  GPIO_Int_Handler             	  	[WEAK]
				EXPORT  GPIO_WakeUp_Int_Handler           	[WEAK]	
				EXPORT  Sound_Int_Handler             		[WEAK]
				EXPORT  USB_Int_Handler						[WEAK]
				EXPORT  Uart_Int_Handler					[WEAK]
				EXPORT  Lcd_PowerDownReady_Handler          [WEAK]
				EXPORT  Lcd_WakeUpDone_Handler              [WEAK]
				EXPORT  Lcd_FrameCount_Handler              [WEAK]
				EXPORT  Low_Voltage_Int_Handler             [WEAK]
				EXPORT  SPI_Int_Handler             	  	[WEAK]
				EXPORT  I2C_Int_Handler             	  	[WEAK]
				EXPORT  Handler14             	  			[WEAK]
				EXPORT  RTC_Int_Handler             	  	[WEAK]
				EXPORT  ADC_Int_Handler             	  	[WEAK]
				EXPORT  ADC_Fall_Int_Handler             	[WEAK]
				EXPORT  ADC_Rise_Int_Handler             	[WEAK]
WDT_Int_Handler
Timer0_Int_Handler
Timer1_Int_Handler
GPIO_Int_Handler
GPIO_WakeUp_Int_Handler
Sound_Int_Handler					
USB_Int_Handler
Uart_Int_Handler
Lcd_PowerDownReady_Handler
Lcd_WakeUpDone_Handler
Lcd_FrameCount_Handler
Low_Voltage_Int_Handler
SPI_Int_Handler
I2C_Int_Handler
Handler14
RTC_Int_Handler
ADC_Int_Handler
ADC_Fall_Int_Handler
ADC_Rise_Int_Handler
                B       .

                ENDP


                ALIGN


; User Initial Stack & Heap

                IF      :DEF:__MICROLIB
                
                EXPORT  __initial_sp
                EXPORT  __heap_base
                EXPORT  __heap_limit
                
                ELSE
                
                IMPORT  __use_two_region_memory
                EXPORT  __user_initial_stackheap
__user_initial_stackheap

                LDR     R0, =  Heap_Mem
                LDR     R1, =(Stack_Mem + Stack_Size)
                LDR     R2, = (Heap_Mem +  Heap_Size)
                LDR     R3, = Stack_Mem
                BX      LR

                ALIGN

                ENDIF



                END
