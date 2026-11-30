
/*
 * SCB_program.c
 *
 * Created: 10/11/2026 12:10:08 AM
 *  Author: Omar
 */

// ********************Include LIB Files****************************//
#include "STD_TYPE.h"
#include "BIT_MATH.h"

// ********************Include SCB Files****************************//
#include "SCB_INTERFACE.h"
#include "SCB_PRIVATE.h"
#include "SCB_CONFIG.h"

/*****************************< Function Implementations *****************************/

void SCB_Init(void)
{
    SCB_SetPriorityGrouping(SCB_PRIORITY_GROUPING);
}

void SCB_SetPriorityGrouping(u32 Copy_PriorityGrouping)
{
    u32 Local_PriorityGrouping = (Copy_PriorityGrouping & SCB_AIRCR_PRIGROUP_MASK)
                               >> SCB_AIRCR_PRIGROUP_SHIFT;
    u32 Local_AIRCRValue;

    if (((Copy_PriorityGrouping & SCB_AIRCR_VECTKEY_MASK) == SCB_AIRCR_VECTKEY) &&
        (Local_PriorityGrouping >= 3U) &&
        (Local_PriorityGrouping <= 7U))
    {
        /*
         * Keep the other readable control bits, including ENDIANNESS, while
         * writing zero to command bits to avoid accidental reset/clear actions.
         */
        Local_AIRCRValue = SCB->SCB_AIRCR & 0x0000FFFFU;
        Local_AIRCRValue &= ~(SCB_AIRCR_PRIGROUP_MASK | SCB_AIRCR_COMMAND_MASK);
        Local_AIRCRValue |= SCB_AIRCR_VECTKEY;
        Local_AIRCRValue |= Copy_PriorityGrouping & SCB_AIRCR_PRIGROUP_MASK;
        SCB->SCB_AIRCR = Local_AIRCRValue;
    }
}

u32 SCB_GetPriorityGrouping(void)
{
    return (SCB->SCB_AIRCR & SCB_AIRCR_PRIGROUP_MASK) >> SCB_AIRCR_PRIGROUP_SHIFT;
}

void DisableGlobalInterrupts(void)
{
    __asm volatile ("cpsid i");
}

void EnableGlobalInterrupts(void)
{
    __asm volatile ("cpsie i");
}

void SCB_EnableMemFault(void)
{
    SCB->SCB_SHCSR |= (1U << 16);
}

void SCB_EnableBusFault(void)
{
    SCB->SCB_SHCSR |= (1U << 17);
}

void SCB_EnableUsageFault(void)
{
    SCB->SCB_SHCSR |= (1U << 18);
}

void SCB_ClearMemFault(void)
{
    SCB->SCB_CFSR = SCB_CFSR_MEMFAULT_MASK;
}

void SCB_ClearBusFault(void)
{
    SCB->SCB_CFSR = SCB_CFSR_BUSFAULT_MASK;
}

void SCB_ClearUsageFault(void)
{
    SCB->SCB_CFSR = SCB_CFSR_USAGEFAULT_MASK;
}
