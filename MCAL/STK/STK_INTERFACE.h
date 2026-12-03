/*
 * STK_INTERFACE.h
 *
 * Created: 10/11/2026 12:10:08 AM
 *  Author: Omar
 */

#ifndef STK_INTERFACE_H_
#define STK_INTERFACE_H_

#include "STD_TYPE.h"

/* ========================================================================== */
/*                          STK INTERFACE                        */
/* ========================================================================== */

//initiallization
Std_ReturnType MCAL_STK_Init(void);


/* Synchronous (Blocking) Delay */
Std_ReturnType MCAL_STK_SetBusyWait(u32 Copy_Ticks);
Std_ReturnType MCAL_STK_Delay_ms(u32 Copy_Delay_ms);
Std_ReturnType MCAL_STK_Delay_us(u32 Copy_Delay_us);


/* Asynchronous (Non-Blocking / Interrupt) */
Std_ReturnType MCAL_STK_SetIntervalSingle(u32 Copy_Ticks, void (*Copy_pvCallback)(void));
Std_ReturnType MCAL_STK_SetIntervalPeriodic(u32 Copy_Ticks, void (*Copy_pvCallback)(void));
Std_ReturnType MCAL_STK_StopInterval(void);


/* Status & Time Measurement */
Std_ReturnType MCAL_STK_GetElapsedTime(u32 *Copy_ElapsedTime);
Std_ReturnType MCAL_STK_GetRemainingTime(u32 *Copy_RemainingTime);

#endif /* STK_INTERFACE_H_ */







