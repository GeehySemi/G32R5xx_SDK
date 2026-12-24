//###########################################################################
//
// FILE:    board.h
//
// TITLE:   Board header file
//
// VERSION: 1.0.0
//
// DATE:    2026-06-30
//
//###########################################################################
// $Copyright:
// Copyright (C) 2026 Geehy Semiconductor - http://www.geehy.com/
// Copyright (C) 2023 Texas Instruments Incorporated - http://www.ti.com/
//
// Redistribution and use in source and binary forms, with or without 
// modification, are permitted provided that the following conditions 
// are met:
// 
//   Redistributions of source code must retain the above copyright 
//   notice, this list of conditions and the following disclaimer.
// 
//   Redistributions in binary form must reproduce the above copyright
//   notice, this list of conditions and the following disclaimer in the 
//   documentation and/or other materials provided with the   
//   distribution.
// 
//   Neither the name of Texas Instruments Incorporated nor the names of
//   its contributors may be used to endorse or promote products derived
//   from this software without specific prior written permission.
// 
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS 
// "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT 
// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
// A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT 
// OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, 
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT 
// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
// THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT 
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE 
// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
// $
//
// Modifications:
// - 2026-06-30:
// 1. Partial comments, macro definitions, function names.
// 2. myADC0 maps to ADCC; SOC0 on ADCIN12 (internal temp sensor).
// 3. PWM1 SOCA trigger; INTERRUPT_init registers ADCC1 ISR.
// - 2026-11-17:
// 1. ADC_EX3_TS_BOARD: 0=EVAL default (INTERNAL), 1=32pin RHB lab (EXTERNAL).
//
//###########################################################################
#ifndef BOARD_H
#define BOARD_H

//
// Temperature-sensor board select (example only).
// 0 = EVAL board (SDK default): INTERNAL ~3.3 V, vref 3.3f
// 1 = 32-pin RHB lab check: EXTERNAL = VDDA (EXT3V3), vref 3.3f
//     (VREFHI/VREFLO bonded to VDDA/VSSA on RHB)
//
#ifndef ADC_EX3_TS_BOARD
#define ADC_EX3_TS_BOARD  0
#endif

//*****************************************************************************
//
// If building with a C++ compiler, make all of the definitions in this header
// have a C binding.
//
//*****************************************************************************
#ifdef __cplusplus
extern "C"
{
#endif

//
// Included Files
//
#include "driverlib.h"
#include "device.h"

//*****************************************************************************
//
// ADC Configurations (ADCC / internal temp sensor on ADCIN12)
//
//*****************************************************************************
#define myADC0_BASE ADCC_BASE
#define myADC0_RESULT_BASE ADCCRESULT_BASE
#define myADC0_SOC0 ADC_SOC_NUMBER0
#define myADC0_FORCE_SOC0 ADC_FORCE_SOC0
#define myADC0_TRIGGER_SOURCE_SOC0 ADC_TRIGGER_PWM1_SOCA
#define myADC0_CHANNEL_SOC0 ADC_CH_ADCIN12

//*****************************************************************************
//
// INTERRUPT Configurations
//
//*****************************************************************************
#define INT_myADC0_1 INT_ADCC1
extern void INT_ADCC1_IRQHandler(void);

//*****************************************************************************
//
// Board Configurations
//
//*****************************************************************************
void    Board_init();
void    ADC_init();
void    myADC0_init();
void    AS_init();
void    INTERRUPT_init();
void    PinMux_init();

//*****************************************************************************
//
// Mark the end of the C bindings section for C++ compilers.
//
//*****************************************************************************
#ifdef __cplusplus
}
#endif

#endif  // end of BOARD_H definition
