

/*
 * SCB_INTERFACE.h
 *  Author: Omar
 */

#ifndef _SCB_INTERFACE_H
#define _SCB_INTERFACE_H

#include "STD_TYPE.h"


#define SCB_16GROUP_0SUBGROUP 0x05FA0300U /**< Configuration value for 16 groups and 0 subgroups. */
#define SCB_8GROUP_2SUBGROUP 0x05FA0400U /**< Configuration value for 8 groups and 2 subgroups. */
#define SCB_4GROUP_4SUBGROUP 0x05FA0500U /**< Configuration value for 4 groups and 4 subgroups. */
#define SCB_2GROUP_8SUBGROUP 0x05FA0600U /**< Configuration value for 2 groups and 8 subgroups. */
#define SCB_0GROUP_16SUBGROUP 0x05FA0700U /**< Configuration value for 0 groups and 16 subgroups. */


/*****************************< Function to enable/disable global interrupts *****************************/

/**
 * @brief Initialize the System Control Block (SCB) with the configured priority grouping.
 * @return None
 */
void SCB_Init(void);


/**
 * @brief Set the Priority Grouping in the System Control Block (SCB).
 *
 * @param[in] Copy_PriorityGrouping One of the predefined SCB priority grouping values.
 * @return None. Invalid values are ignored.
 */
void SCB_SetPriorityGrouping(u32 Copy_PriorityGrouping);

/**
 * @brief Read the PRIGROUP field from AIRCR.
 * @return The three-bit PRIGROUP field value.
 */
u32 SCB_GetPriorityGrouping(void);

/**
 * @brief Disable global interrupts by setting the PRIMASK bit.
 * @return None
 */
void DisableGlobalInterrupts(void);

/**
 * @brief Enable global interrupts by clearing the PRIMASK bit.
 * @return None
 */
void EnableGlobalInterrupts(void);

/*****************************< Function to enable/disable specific faults *****************************/
/**
 * @brief Enable the Memory Management Fault in the System Control Block (SCB).
 * @return None
 */
void SCB_EnableMemFault(void);

/**
 * @brief Enable the Bus Fault in the System Control Block (SCB).
 * @return None
 */
void SCB_EnableBusFault(void);

/**
 * @brief Enable the Usage Fault in the System Control Block (SCB).
 * @return None
 */
void SCB_EnableUsageFault(void);

/**
 * @brief Clear the Memory Management Fault status bits in CFSR.
 * @return None
 */
void SCB_ClearMemFault(void);

/**
 * @brief Clear the Bus Fault status bits in CFSR.
 * @return None
 */
void SCB_ClearBusFault(void);

/**
 * @brief Clear the Usage Fault status bits in CFSR.
 * @return None
 */
void SCB_ClearUsageFault(void);

#endif /* _SCB_INTERFACE_H */

