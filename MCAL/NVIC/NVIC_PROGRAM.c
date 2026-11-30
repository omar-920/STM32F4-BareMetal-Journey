/*
 * NVIC_program.c
 *
 * Created: 10/11/2026 12:10:08 AM
 *  Author: Omar
 */

// ********************Include LIB Files****************************//
#include "STD_TYPE.h"
#include "BIT_MATH.h"
#include <stddef.h>

// ********************Include NVIC Files****************************//
#include "NVIC_INTERFACE.h"
#include "NVIC_PRIVATE.h"
#include "NVIC_CONFIG.h"

// ********************Include SCB Files****************************//
#include "SCB_INTERFACE.h"



static Std_ReturnType NVIC_IsIRQValid(IRQn_Type Copy_IRQn)
{
    if (Copy_IRQn > NVIC_SPI4_IRQn)
    {
        return E_NOT_OK;
    }

    if ((Copy_IRQn >= 19U && Copy_IRQn <= 22U) ||
        (Copy_IRQn == 39U) ||
        (Copy_IRQn >= 43U && Copy_IRQn <= 46U) ||
        (Copy_IRQn == 48U) ||
        (Copy_IRQn >= 52U && Copy_IRQn <= 55U) ||
        (Copy_IRQn >= 61U && Copy_IRQn <= 66U) ||
        (Copy_IRQn >= 74U && Copy_IRQn <= 80U) ||
        (Copy_IRQn == 82U || Copy_IRQn == 83U))
    {
        return E_NOT_OK;
    }

    return E_OK;
}
static Std_ReturnType NVIC_GetPriorityBitCounts(u8 *Copy_GroupBits, u8 *Copy_SubBits)
{
    u32 Local_PriorityGrouping;

    if ((Copy_GroupBits == NULL) || (Copy_SubBits == NULL))
    {
        return E_NOT_OK;
    }

    Local_PriorityGrouping = SCB_GetPriorityGrouping();

    if (Local_PriorityGrouping <= 3U)
    {
        *Copy_GroupBits = NVIC_PRIORITY_BITS;
    }
    else
    {
        *Copy_GroupBits = (u8)(7U - Local_PriorityGrouping);
    }

    *Copy_SubBits = (u8)(NVIC_PRIORITY_BITS - *Copy_GroupBits);
    return E_OK;
}

Std_ReturnType MCAL_NVIC_EnableIRQ(IRQn_Type Copy_IRQn)
{
    Std_ReturnType Local_ReturnState = E_NOT_OK;

    if (NVIC_IsIRQValid(Copy_IRQn) == E_OK)
    {
        NVIC->NVIC_ISER[Copy_IRQn / 32U] = (1U << (Copy_IRQn % 32U));
        Local_ReturnState = E_OK;
    }

    return Local_ReturnState;
}

Std_ReturnType MCAL_NVIC_DisableIRQ(IRQn_Type Copy_IRQn)
{
    Std_ReturnType Local_ReturnState = E_NOT_OK;

    if (NVIC_IsIRQValid(Copy_IRQn) == E_OK)
    {
        NVIC->NVIC_ICER[Copy_IRQn / 32U] = (1U << (Copy_IRQn % 32U));
        Local_ReturnState = E_OK;
    }

    return Local_ReturnState;
}

Std_ReturnType MCAL_NVIC_SetPendingIRQ(IRQn_Type Copy_IRQn)
{
    Std_ReturnType Local_ReturnState = E_NOT_OK;

    if (NVIC_IsIRQValid(Copy_IRQn) == E_OK)
    {
        NVIC->NVIC_ISPR[Copy_IRQn / 32U] = (1U << (Copy_IRQn % 32U));
        Local_ReturnState = E_OK;
    }

    return Local_ReturnState;
}

Std_ReturnType MCAL_NVIC_ClearPendingIRQ(IRQn_Type Copy_IRQn)
{
    Std_ReturnType Local_ReturnState = E_NOT_OK;

    if (NVIC_IsIRQValid(Copy_IRQn) == E_OK)
    {
        NVIC->NVIC_ICPR[Copy_IRQn / 32U] = (1U << (Copy_IRQn % 32U));
        Local_ReturnState = E_OK;
    }

    return Local_ReturnState;
}

Std_ReturnType MCAL_NVIC_GetPendingIRQ(IRQn_Type Copy_IRQn, u8 *Copy_ReturnPindingFlag)
{
    Std_ReturnType Local_ReturnState = E_NOT_OK;

    if ((NVIC_IsIRQValid(Copy_IRQn) == E_OK) && (Copy_ReturnPindingFlag != NULL))
    {
        *Copy_ReturnPindingFlag =
            (u8)((NVIC->NVIC_ISPR[Copy_IRQn / 32U] >> (Copy_IRQn % 32U)) & 1U);
        Local_ReturnState = E_OK;
    }

    return Local_ReturnState;
}

Std_ReturnType MCAL_NVIC_GetActiveIRQ(IRQn_Type Copy_IRQn, u8 *Copy_ReturnActiveFlag)
{
    Std_ReturnType Local_ReturnState = E_NOT_OK;

    if ((NVIC_IsIRQValid(Copy_IRQn) == E_OK) && (Copy_ReturnActiveFlag != NULL))
    {
        *Copy_ReturnActiveFlag =
            (u8)((NVIC->NVIC_IABR[Copy_IRQn / 32U] >> (Copy_IRQn % 32U)) & 1U);
        Local_ReturnState = E_OK;
    }

    return Local_ReturnState;
}

Std_ReturnType MCAL_NVIC_TriggerSoftwareIRQ(IRQn_Type Copy_IRQn)
{
    Std_ReturnType Local_ReturnState = E_NOT_OK;

    if (NVIC_IsIRQValid(Copy_IRQn) == E_OK)
    {
        NVIC->NVIC_STIR = (u32)Copy_IRQn & 0x1FFU;
        Local_ReturnState = E_OK;
    }

    return Local_ReturnState;
}

Std_ReturnType MCAL_NVIC_GetPriority(IRQn_Type Copy_IRQn, u8 *Copy_Priority)
{
    Std_ReturnType Local_ReturnState = E_NOT_OK;

    if ((NVIC_IsIRQValid(Copy_IRQn) == E_OK) && (Copy_Priority != NULL))
    {
        *Copy_Priority = (u8)(NVIC->NVIC_IPR[Copy_IRQn] >> NVIC_PRIORITY_SHIFT);
        Local_ReturnState = E_OK;
    }

    return Local_ReturnState;
}

Std_ReturnType MCAL_NVIC_SetPriority(IRQn_Type Copy_IRQn, u8 Copy_Priority)
{
    Std_ReturnType Local_ReturnState = E_NOT_OK;

    if ((NVIC_IsIRQValid(Copy_IRQn) == E_OK) && (Copy_Priority < (1U << NVIC_PRIORITY_BITS)))
    {
        /* Byte access changes only this interrupt; the lower four bits are unimplemented. */
        NVIC->NVIC_IPR[Copy_IRQn] = (u8)(Copy_Priority << NVIC_PRIORITY_SHIFT);
        Local_ReturnState = E_OK;
    }

    return Local_ReturnState;
}

Std_ReturnType MCAL_NVIC_SetPriorityGroup(IRQn_Type Copy_IRQn,
                                         u8 Copy_GroupPriority,
                                         u8 Copy_SubPriority)
{
    Std_ReturnType Local_ReturnState = E_NOT_OK;
    u8 Local_GroupBits;
    u8 Local_SubBits;
    u8 Local_MaxGroupPriority;
    u8 Local_MaxSubPriority;
    u8 Local_Priority;

    if ((NVIC_IsIRQValid(Copy_IRQn) == E_OK) &&
        (NVIC_GetPriorityBitCounts(&Local_GroupBits, &Local_SubBits) == E_OK))
    {
        Local_MaxGroupPriority = (u8)((1U << Local_GroupBits) - 1U);
        Local_MaxSubPriority = (u8)((1U << Local_SubBits) - 1U);

        if ((Copy_GroupPriority <= Local_MaxGroupPriority) &&
            (Copy_SubPriority <= Local_MaxSubPriority))
        {
            Local_Priority = (u8)((Copy_GroupPriority << Local_SubBits) | Copy_SubPriority);
            NVIC->NVIC_IPR[Copy_IRQn] = (u8)(Local_Priority << NVIC_PRIORITY_SHIFT);
            Local_ReturnState = E_OK;
        }
    }

    return Local_ReturnState;
}

Std_ReturnType MCAL_NVIC_GetPriorityGroup(IRQn_Type Copy_IRQn,u8 *Copy_GroupPriority,u8 *Copy_SubPriority)
{
    Std_ReturnType Local_ReturnState = E_NOT_OK;
    u8 Local_GroupBits;
    u8 Local_SubBits;
    u8 Local_Priority;
    u8 Local_SubPriorityMask;

    if ((NVIC_IsIRQValid(Copy_IRQn) == E_OK) &&
        (Copy_GroupPriority != NULL) &&
        (Copy_SubPriority != NULL) &&
        (NVIC_GetPriorityBitCounts(&Local_GroupBits, &Local_SubBits) == E_OK))
    {
        Local_Priority = (u8)(NVIC->NVIC_IPR[Copy_IRQn] >> NVIC_PRIORITY_SHIFT);
        Local_SubPriorityMask = (Local_SubBits == 0U)
                              ? 0U : (u8)((1U << Local_SubBits) - 1U);
        *Copy_GroupPriority = (u8)(Local_Priority >> Local_SubBits);
        *Copy_SubPriority = (u8)(Local_Priority & Local_SubPriorityMask);
        Local_ReturnState = E_OK;
    }

    return Local_ReturnState;
}