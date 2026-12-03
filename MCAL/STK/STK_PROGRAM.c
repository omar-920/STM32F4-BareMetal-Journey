/*
 * STK_PROGRAM.c
 *
 * Created: 10/11/2026 12:10:08 AM
 *  Author: Omar
 */


/* ==================== Include LIB Files ==================== */
#include "STD_TYPE.h"
#include "BIT_MATH.h"

/* ==================== Include STK Files ==================== */
#include "STK_INTERFACE.h"
#include "STK_PRIVATE.h"
#include "STK_CONFIG.h"

/* ========================================================================== */
/*                          STK IMPLEMENTATION                        */
/* ========================================================================== */

static void (*STK_pvCallback)(void) = 0;
static u8 MCAL_STK_ModeOfInterval = 0;

/* Calculate Tick Frequency based on Config */
#if (STK_CLK_SOURCE == STK_SRC_AHB)
    #define STK_TICK_CLK_HZ     STK_AHB_CLK_HZ 
#elif (STK_CLK_SOURCE == STK_SRC_AHB_8)
    #define STK_TICK_CLK_HZ (STK_AHB_CLK_HZ / 8UL)
#else
    #error "Invalid STK_CLK_SOURCE configuration" 
#endif


Std_ReturnType MCAL_STK_Init(void){
    Std_ReturnType Local_Status = E_NOT_OK;
    if(STK_CLK_SOURCE == STK_SRC_AHB || STK_CLK_SOURCE == STK_SRC_AHB_8)
    {
        /* Set the clock source in the CTRL register */
        if(STK_CLK_SOURCE == STK_SRC_AHB)
        {
            SET_BIT(STK->CTRL, STK_CTRL_CLKSOURCE);
        }
        else
        {
            CLR_BIT(STK->CTRL, STK_CTRL_CLKSOURCE);
        }
        Local_Status = E_OK;
    }
    return Local_Status;
}


Std_ReturnType MCAL_STK_SetBusyWait(u32 Copy_Ticks){
    Std_ReturnType Local_Status = E_NOT_OK;

    if(Copy_Ticks <= STK_MAX_RELOAD_VALUE)
    { 
        STK->LOAD = Copy_Ticks;

        STK->VAL = 0;

        SET_BIT(STK->CTRL, STK_CTRL_ENABLE);

        while(((STK->CTRL >> STK_CTRL_COUNTFLAG) & 1UL) == 0);

        CLR_BIT(STK->CTRL, STK_CTRL_ENABLE);
        STK->LOAD = 0;
        STK->VAL = 0;
        Local_Status = E_OK;
    }

    return Local_Status;
}


Std_ReturnType MCAL_STK_Delay_ms(u32 Copy_Delay_ms){
    Std_ReturnType Local_Status = E_NOT_OK;

    u32 Local_Ticks = STK_TICK_CLK_HZ / 1000UL;

    while(Copy_Delay_ms--){
        MCAL_STK_SetBusyWait(Local_Ticks);
    }
    
    Local_Status = E_OK;

    return MCAL_STK_SetBusyWait(Local_Ticks);
}


Std_ReturnType MCAL_STK_Delay_us(u32 Copy_Delay_us){
    Std_ReturnType Local_Status = E_NOT_OK;

    u32 Local_Ticks = Copy_Delay_us * (STK_TICK_CLK_HZ / 1000000UL);

    MCAL_STK_SetBusyWait(Local_Ticks);

    Local_Status = E_OK;

    return MCAL_STK_SetBusyWait(Local_Ticks);
}

Std_ReturnType MCAL_STK_SetIntervalSingle(u32 Copy_Ticks, void (*Copy_pvCallback)(void)){
    
    Std_ReturnType Local_Status = E_NOT_OK;

    if(Copy_Ticks <= STK_MAX_RELOAD_VALUE && Copy_pvCallback != NULL)
    {
        CLR_BIT(STK->CTRL, STK_CTRL_ENABLE);
        CLR_BIT(STK->CTRL, STK_CTRL_TICKINT);
        STK->LOAD = Copy_Ticks;
        STK->VAL = 0;
        SET_BIT(STK->CTRL, STK_CTRL_TICKINT);
        SET_BIT(STK->CTRL, STK_CTRL_ENABLE);

        /* Store the callback function pointer */
        STK_pvCallback = Copy_pvCallback;
        MCAL_STK_ModeOfInterval = STK_SINGLE_INTERVAL;
        Local_Status = E_OK;
    }

    return Local_Status;
}

Std_ReturnType MCAL_STK_SetIntervalPeriodic(u32 Copy_Ticks, void (*Copy_pvCallback)(void)){

    Std_ReturnType Local_Status = E_NOT_OK;

    if(Copy_Ticks <= STK_MAX_RELOAD_VALUE && Copy_pvCallback != NULL)
    {
        CLR_BIT(STK->CTRL, STK_CTRL_ENABLE);
        CLR_BIT(STK->CTRL, STK_CTRL_TICKINT);
        STK->VAL = 0;
        STK->LOAD = Copy_Ticks;
        SET_BIT(STK->CTRL, STK_CTRL_TICKINT);
        SET_BIT(STK->CTRL, STK_CTRL_ENABLE);

        /* Store the callback function pointer */
        STK_pvCallback = Copy_pvCallback;
        MCAL_STK_ModeOfInterval = STK_PERIODIC_INTERVAL;
        Local_Status = E_OK;
    }

    return Local_Status;
}

Std_ReturnType MCAL_STK_StopInterval(void){
    
    Std_ReturnType Local_Status = E_NOT_OK;

    CLR_BIT(STK->CTRL, STK_CTRL_ENABLE);
    CLR_BIT(STK->CTRL, STK_CTRL_TICKINT);
    STK->LOAD = 0;
    STK->VAL = 0;
    STK_pvCallback = NULL;
    MCAL_STK_ModeOfInterval = 0;

    Local_Status = E_OK;

    return Local_Status;
}

Std_ReturnType MCAL_STK_GetElapsedTime(u32 *Copy_ElapsedTime)
{
    Std_ReturnType Local_Status = E_NOT_OK;

    if (Copy_ElapsedTime != NULL)
    {
        *Copy_ElapsedTime = (STK->LOAD - STK->VAL);
        Local_Status = E_OK;
    }

    return Local_Status;
}

Std_ReturnType MCAL_STK_GetRemainingTime(u32 *Copy_RemainingTime)
{
    Std_ReturnType Local_Status = E_NOT_OK;

    if (Copy_RemainingTime != NULL)
    {
        *Copy_RemainingTime = STK->VAL;
        Local_Status = E_OK;
    }

    return Local_Status;
}

void SysTick_Handler(void)
{
    u8 Local_u8Temp = 0;

    if (MCAL_STK_ModeOfInterval == STK_SINGLE_INTERVAL)
    {
        CLR_BIT(STK->CTRL, STK_CTRL_ENABLE);
        CLR_BIT(STK->CTRL, STK_CTRL_TICKINT);
        STK->LOAD = 0;
        STK->VAL  = 0;
    }

    if (STK_pvCallback != NULL)
    {
        STK_pvCallback();
    }

    /* Clear COUNTFLAG by reading CTRL */
    Local_u8Temp = GET_BIT(STK->CTRL, STK_CTRL_COUNTFLAG);
    (void)Local_u8Temp;
}






