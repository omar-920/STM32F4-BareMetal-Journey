/*
 * EXTI_PROGRAM.c
 *
 * Created: 10/11/2026 12:10:08 AM
 *  Author: Omar
 */

/* ==================== Include LIB Files ==================== */
#include "STD_TYPE.h"
#include "BIT_MATH.h"

/* ==================== Include EXTI Files ==================== */
#include "EXTI_INTERFACE.h"
#include "EXTI_PRIVATE.h"
#include "EXTI_CONFIG.h"

/* Array of pointers to callback functions for EXTI lines 0..15 */
static void (*EXTI_pvCallbacks[EXTI_LINES_COUNT])(void) = {NULL};

/* Private helper to validate GPIO port mapping */
static u8 EXTI_IsPortValid(EXTI_Port_t Copy_Port)
{
    u8 Local_IsValid = 0U;

    if ((Copy_Port <= EXTI_PORTD) || (Copy_Port == EXTI_PORTH))
    {
        Local_IsValid = 1U;
    }

    return Local_IsValid;
}

/* ==================== Public APIs ==================== */

Std_ReturnType MCAL_EXTI_Init(EXTI_Line_t Copy_Line, EXTI_Port_t Copy_Port, EXTI_Trigger_t Copy_Trigger)
{
    Std_ReturnType Local_Status = E_NOT_OK;

    if ((Copy_Line < EXTI_LINES_COUNT) && (EXTI_IsPortValid(Copy_Port) == 1U))
    {
        /* 1. Map GPIO Port to EXTI Line using SYSCFG_EXTICR */
        u8 Local_RegIndex = Copy_Line / 4U;
        u8 Local_BitPos   = (Copy_Line % 4U) * 4U;

        SYSCFG->EXTICR[Local_RegIndex] &= ~(0x0FU << Local_BitPos);
        SYSCFG->EXTICR[Local_RegIndex] |=  ((u32)Copy_Port << Local_BitPos);

        /* 2. Configure Trigger Edge, Clear Pending Flag & Enable Line */
        if (MCAL_EXTI_SetTrigger(Copy_Line, Copy_Trigger) == E_OK)
        {
            MCAL_EXTI_ClearPendingFlag(Copy_Line);
            MCAL_EXTI_EnableLine(Copy_Line);
            Local_Status = E_OK;
        }
    }

    return Local_Status;
}

Std_ReturnType MCAL_EXTI_EnableLine(EXTI_Line_t Copy_Line)
{
    Std_ReturnType Local_Status = E_NOT_OK;

    if (Copy_Line < EXTI_LINES_COUNT)
    {
        SET_BIT(EXTI->IMR, Copy_Line);
        Local_Status = E_OK;
    }

    return Local_Status;
}

Std_ReturnType MCAL_EXTI_DisableLine(EXTI_Line_t Copy_Line)
{
    Std_ReturnType Local_Status = E_NOT_OK;

    if (Copy_Line < EXTI_LINES_COUNT)
    {
        CLR_BIT(EXTI->IMR, Copy_Line);
        Local_Status = E_OK;
    }

    return Local_Status;
}

Std_ReturnType MCAL_EXTI_SetTrigger(EXTI_Line_t Copy_Line, EXTI_Trigger_t Copy_Trigger)
{
    Std_ReturnType Local_Status = E_NOT_OK;

    if (Copy_Line < EXTI_LINES_COUNT)
    {
        switch (Copy_Trigger)
        {
            case EXTI_RISING_EDGE:
                SET_BIT(EXTI->RTSR, Copy_Line);
                CLR_BIT(EXTI->FTSR, Copy_Line);
                Local_Status = E_OK;
                break;

            case EXTI_FALLING_EDGE:
                CLR_BIT(EXTI->RTSR, Copy_Line);
                SET_BIT(EXTI->FTSR, Copy_Line);
                Local_Status = E_OK;
                break;

            case EXTI_ON_CHANGE:
                SET_BIT(EXTI->RTSR, Copy_Line);
                SET_BIT(EXTI->FTSR, Copy_Line);
                Local_Status = E_OK;
                break;

            default:
                Local_Status = E_NOT_OK;
                break;
        }
    }

    return Local_Status;
}

Std_ReturnType MCAL_EXTI_ClearPendingFlag(EXTI_Line_t Copy_Line)
{
    Std_ReturnType Local_Status = E_NOT_OK;

    if (Copy_Line < EXTI_LINES_COUNT)
    {
        /* W1C (Write 1 to Clear): Direct assignment avoids clearing other pending flags */
        EXTI->PR = (1U << Copy_Line);
        Local_Status = E_OK;
    }

    return Local_Status;
}

Std_ReturnType MCAL_EXTI_GetPendingFlag(EXTI_Line_t Copy_Line, u8 *Copy_Flag)
{
    Std_ReturnType Local_Status = E_NOT_OK;

    if ((Copy_Line < EXTI_LINES_COUNT) && (Copy_Flag != NULL))
    {
        *Copy_Flag = GET_BIT(EXTI->PR, Copy_Line);
        Local_Status = E_OK;
    }

    return Local_Status;
}

Std_ReturnType MCAL_EXTI_SetCallback(EXTI_Line_t Copy_Line, void (*Copy_pvCallback)(void))
{
    Std_ReturnType Local_Status = E_NOT_OK;

    if ((Copy_Line < EXTI_LINES_COUNT) && (Copy_pvCallback != NULL))
    {
        EXTI_pvCallbacks[Copy_Line] = Copy_pvCallback;
        Local_Status = E_OK;
    }

    return Local_Status;
}

/* ==================== Interrupt Service Routines (ISRs) ==================== */

void EXTI0_IRQHandler(void)
{
    MCAL_EXTI_ClearPendingFlag(EXTI_LINE0);
    if (EXTI_pvCallbacks[EXTI_LINE0] != NULL)
    {
        EXTI_pvCallbacks[EXTI_LINE0]();
    }
}

void EXTI1_IRQHandler(void)
{
    MCAL_EXTI_ClearPendingFlag(EXTI_LINE1);
    if (EXTI_pvCallbacks[EXTI_LINE1] != NULL)
    {
        EXTI_pvCallbacks[EXTI_LINE1]();
    }
}

void EXTI2_IRQHandler(void)
{
    MCAL_EXTI_ClearPendingFlag(EXTI_LINE2);
    if (EXTI_pvCallbacks[EXTI_LINE2] != NULL)
    {
        EXTI_pvCallbacks[EXTI_LINE2]();
    }
}

void EXTI3_IRQHandler(void)
{
    MCAL_EXTI_ClearPendingFlag(EXTI_LINE3);
    if (EXTI_pvCallbacks[EXTI_LINE3] != NULL)
    {
        EXTI_pvCallbacks[EXTI_LINE3]();
    }
}

void EXTI4_IRQHandler(void)
{
    MCAL_EXTI_ClearPendingFlag(EXTI_LINE4);
    if (EXTI_pvCallbacks[EXTI_LINE4] != NULL)
    {
        EXTI_pvCallbacks[EXTI_LINE4]();
    }
}

void EXTI9_5_IRQHandler(void)
{
    for (EXTI_Line_t Local_Line = EXTI_LINE5; Local_Line <= EXTI_LINE9; Local_Line++)
    {
        if (GET_BIT(EXTI->PR, Local_Line) == 1U)
        {
            MCAL_EXTI_ClearPendingFlag(Local_Line);
            if (EXTI_pvCallbacks[Local_Line] != NULL)
            {
                EXTI_pvCallbacks[Local_Line]();
            }
        }
    }
}

void EXTI15_10_IRQHandler(void)
{
    for (EXTI_Line_t Local_Line = EXTI_LINE10; Local_Line <= EXTI_LINE15; Local_Line++)
    {
        if (GET_BIT(EXTI->PR, Local_Line) == 1U)
        {
            MCAL_EXTI_ClearPendingFlag(Local_Line);
            if (EXTI_pvCallbacks[Local_Line] != NULL)
            {
                EXTI_pvCallbacks[Local_Line]();
            }
        }
    }
}