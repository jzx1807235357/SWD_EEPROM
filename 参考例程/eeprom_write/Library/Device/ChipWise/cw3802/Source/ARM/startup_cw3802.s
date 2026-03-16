;/******************************************************************************
; * @file     startup_Nano1X2Series.s
; * @version  V1.00
; * $Revision: 3 $
; * $Date: 13/10/28 2:30p $ 
; * @brief    CMSIS ARM Cortex-M0 Core Device Startup File
; *
; * @note
; * Copyright (C) 2013 Nuvoton Technology Corp. All rights reserved.
;*****************************************************************************/  

; <h> Stack Configuration
;   <o> Stack Size (in Bytes) <0x0-0xFFFFFFFF:8>
; </h>

Stack_Size      EQU     0x00000800

                AREA    STACK, NOINIT, READWRITE, ALIGN=3
Stack_Mem       SPACE   Stack_Size
__initial_sp


; <h> Heap Configuration
;   <o>  Heap Size (in Bytes) <0x0-0xFFFFFFFF:8>
; </h>

Heap_Size       EQU     0x00000200

                AREA    HEAP, NOINIT, READWRITE, ALIGN=3
__heap_base
Heap_Mem        SPACE   Heap_Size
__heap_limit


                PRESERVE8
                THUMB


; Vector Table Mapped to Address 0 at Reset

                AREA    RESET, DATA, READONLY
                EXPORT  __Vectors

__Vectors       DCD     __initial_sp              ; Top of Stack
                DCD     Reset_Handler             ; Reset Handler
                DCD     NMI_Handler               ; NMI Handler
                DCD     HardFault_Handler         ; Hard Fault Handler
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     SVC_Handler               ; SVCall Handler
                DCD     0                         ; Reserved
                DCD     0                         ; Reserved
                DCD     PendSV_Handler            ; PendSV Handler
                DCD     SysTick_Handler           ; SysTick Handler

                ; External Interrupts
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 
                DCD     0                           ; Reserved 					
				AREA    |.text|, CODE, READONLY	

; Reset Handler

Reset_Handler   PROC
                EXPORT  Reset_Handler             [WEAK]
                IMPORT  __main				
					
				LDR R0, =0x00000200
WaitPLL	
				SUBS R0,R0,#1
				BNE WaitPLL

				NOP
				NOP
				NOP

				;;iomode
				;LDR R0,=0x10000120
				;LDR R1,=0x00
				;STRB R1,[R0]
				
				;;iodir
				;LDR R0,=0x10000110
				;LDR R1,=0x00
				;STRB R1,[R0]

				;;iodata
				;LDR R0,=0x10000100
				;LDR R1,=0x00
				;STRB R1,[R0]

				;LDR R4, =0x00200000
				;LDR R0,=0x10000100
;Wait	
				;LDR R1,=0x00
				;STRB R1,[R0]
				
				;LDR R1,=0xFF
				;STRB R1,[R0]

				;SUBS R4,R4,#1
				
				;BNE Wait		
				

				;###enable lcd clock
				LDR R0,=0x10000000
				LDR R1,=0x00004014
				STRH R1,[R0]
				;iomode0~7
				LDR R0,=0x10000120
				LDR R1,=0xff
				STRB R1,[R0]
				;iomode8~15
				LDR R0,=0x10000121
				LDR R1,=0xff
				STRB R1,[R0]
				;iomode16~23
				LDR R0,=0x10000122
				LDR R1,=0xff
				STRB R1,[R0]
				;iomode24~31
				LDR R0,=0x10000123
				LDR R1,=0xff
				STRB R1,[R0]
				;iomode32~39
				LDR R0,=0x10000124
				LDR R1,=0xff
				STRB R1,[R0]
				;iomode40~47
				LDR R0,=0x10000125
				LDR R1,=0xff
				STRB R1,[R0]
				;iomode48~55
				LDR R0,=0x10000126
				LDR R1,=0xff
				STRB R1,[R0]
				;lcd fcr
				;####lcd_fcr[9:4]:max frame counter
				;####lcd_fcr[3:2]:frame counter prescale
				;####lcd_fcr[0]:frame counter enable
				LDR R0,=0x02000030
				LDR R1,=0x00000001
				STR R1,[R0]
				;lcd dispctl
				;####lcd_dispctl[15]:all segment on 
				;####lcd_dispctl[14]:all segment off
				;####lcd_dispctl[2:1]:"00":static "01":1/2 bias "10":1/3 bias "11":1/4 bias
				LDR R0,=0x02000004   
				LDR R1,=0x00008006
				STR R1,[R0]	
				;lcd display_mem0
				;####address 0x02000008
				LDR R0,=0x02000008 
				LDR R1,=0x01010101
				STR R1,[R0]
				;lcd display_mem1
				;####address 0x0200000c
				LDR R0,=0x0200000c 
				LDR R1,=0x00000101
				STR R1,[R0]
				;lcd display_mem2
				;####address 0x02000010
				LDR R0,=0x02000010 
				LDR R1,=0x00000101
				STR R1,[R0]
				;lcd display_mem3
				;####address 0x02000014
				LDR R0,=0x02000014 
				LDR R1,=0x00000101
				STR R1,[R0]
				;lcd display_mem4
				;####address 0x02000018
				LDR R0,=0x02000018 
				LDR R1,=0x00000101
				STR R1,[R0]
				;lcd display_mem5
				;####address 0x0200001c
				LDR R0,=0x0200001c 
				LDR R1,=0x00000101
				STR R1,[R0]
				;lcd display_mem6
				;####address 0x02000020
				LDR R0,=0x02000020 
				LDR R1,=0xc00001c1
				STR R1,[R0]
				;lcd display_mem7
				;####address 0x02000024
				LDR R0,=0x02000024 
				LDR R1,=0xf0f0f1f1
				STR R1,[R0]
				;lcd ctl 
				;####lcd_ctl[2:0] "000": static,  "001": 1/2 duty, "010": 1/3 duty,  "011": 1/4 duty, "100": 1/5 duty,
				;####              "101": 1/6 duty "110": 1/7 duty, "111": 1/8 duty
				LDR R0,=0x02000000   
				LDR R1,=0x80000003
				STR R1,[R0]
				
				B 	.
				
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

;/*** (C) COPYRIGHT 2013 Nuvoton Technology Corp. ***/
