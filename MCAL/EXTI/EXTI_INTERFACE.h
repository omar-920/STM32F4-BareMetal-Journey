/*
 * EXTI_INTERFACE.h
 *
 * Created: 10/11/2026 12:10:08 AM
 *  Author: Omar
 */

#ifndef EXTI_INTERFACE_H_
#define EXTI_INTERFACE_H_

#include "STD_TYPE.h"

/* ========================================================================== */
/*                              Type Definitions                              */
/* ========================================================================== */
typedef u8 EXTI_Line_t;
typedef u8 EXTI_Port_t;
typedef u8 EXTI_Trigger_t;

/* ========================================================================== */
/*                        EXTI GPIO Lines (0 to 15)                           */
/* ========================================================================== */
#define EXTI_LINE0              0U
#define EXTI_LINE1              1U
#define EXTI_LINE2              2U
#define EXTI_LINE3              3U
#define EXTI_LINE4              4U
#define EXTI_LINE5              5U
#define EXTI_LINE6              6U
#define EXTI_LINE7              7U
#define EXTI_LINE8              8U
#define EXTI_LINE9              9U
#define EXTI_LINE10             10U
#define EXTI_LINE11             11U
#define EXTI_LINE12             12U
#define EXTI_LINE13             13U
#define EXTI_LINE14             14U
#define EXTI_LINE15             15U

/* ========================================================================== */
/*                   Port Mapping Values for SYSCFG_EXTICR                    */
/* ========================================================================== */
#define EXTI_PORTA              0U
#define EXTI_PORTB              1U
#define EXTI_PORTC              2U
#define EXTI_PORTD              3U
#define EXTI_PORTH              7U

/* ========================================================================== */
/*                            Trigger Edge Modes                              */
/* ========================================================================== */
#define EXTI_RISING_EDGE        0U
#define EXTI_FALLING_EDGE       1U
#define EXTI_ON_CHANGE          2U

/* ========================================================================== */
/*                            Function Prototypes                             */
/* ========================================================================== */
Std_ReturnType MCAL_EXTI_Init(EXTI_Line_t Copy_Line, EXTI_Port_t Copy_Port, EXTI_Trigger_t Copy_Trigger);
Std_ReturnType MCAL_EXTI_EnableLine(EXTI_Line_t Copy_Line);
Std_ReturnType MCAL_EXTI_DisableLine(EXTI_Line_t Copy_Line);
Std_ReturnType MCAL_EXTI_SetTrigger(EXTI_Line_t Copy_Line, EXTI_Trigger_t Copy_Trigger);
Std_ReturnType MCAL_EXTI_ClearPendingFlag(EXTI_Line_t Copy_Line);
Std_ReturnType MCAL_EXTI_GetPendingFlag(EXTI_Line_t Copy_Line, u8 *Copy_Flag);
Std_ReturnType MCAL_EXTI_SetCallback(EXTI_Line_t Copy_Line, void (*Copy_pvCallback)(void));

#endif /* EXTI_INTERFACE_H_ */