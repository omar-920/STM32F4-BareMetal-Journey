
/*
 * SCB_PRIVATE.h
 *  Author: Omar
 */

#ifndef _SCB_PRIVATE_H
#define _SCB_PRIVATE_H

#include "STD_TYPE.h"

typedef struct
{
    volatile u32 SCB_CPUID;       /**< CPUID Base Register, offset 0x00 */
    volatile u32 SCB_ICSR;        /**< Interrupt Control and State Register, offset 0x04 */
    volatile u32 SCB_VTOR;        /**< Vector Table Offset Register, offset 0x08 */
    volatile u32 SCB_AIRCR;       /**< Application Interrupt and Reset Control Register, offset 0x0C */
    volatile u32 SCB_SCR;         /**< System Control Register, offset 0x10 */
    volatile u32 SCB_CCR;         /**< Configuration and Control Register, offset 0x14 */
    volatile u8 SCB_SHPR[12];     /**< System Handler Priority Registers, offsets 0x18 - 0x23 */
    volatile u32 SCB_SHCSR;       /**< System Handler Control and State Register, offset 0x24 */
    volatile u32 SCB_CFSR;        /**< Configurable Fault Status Register, offset 0x28 */
    volatile u32 SCB_HFSR;        /**< HardFault Status Register, offset 0x2C */
    volatile u32 SCB_DFSR;        /**< Debug Fault Status Register, offset 0x30 */
    volatile u32 SCB_MMFAR;       /**< MemManage Fault Address Register, offset 0x34 */
    volatile u32 SCB_BFAR;        /**< BusFault Address Register, offset 0x38 */
    volatile u32 SCB_AFSR;        /**< Auxiliary Fault Status Register, offset 0x3C */
    volatile u32 SCB_PFR[2];      /**< Processor Feature Registers, offsets 0x40 - 0x44 */
    volatile u32 SCB_DFR;         /**< Debug Feature Register, offset 0x48 */
    volatile u32 SCB_ADR;         /**< Auxiliary Feature Register, offset 0x4C */
    volatile u32 SCB_MMFR[4];     /**< Memory Model Feature Registers, offsets 0x50 - 0x5C */
    volatile u32 SCB_ISAR[5];     /**< Instruction Set Attribute Registers, offsets 0x60 - 0x70 */
    u32 Reserved1[5];             /**< Reserved, offsets 0x74 - 0x84 */
    volatile u32 SCB_CPACR;        /**< Coprocessor Access Control Register, offset 0x88 */
} SCB_RegDef_t;

#define SCB_BASE_ADDRESS 0xE000ED00U /**< Base address of the SCB peripheral. */
#define SCB ((SCB_RegDef_t *)SCB_BASE_ADDRESS) /**< Pointer to the SCB peripheral structure. */

#define SCB_AIRCR_VECTKEY             0x05FA0000U
#define SCB_AIRCR_VECTKEY_MASK        0xFFFF0000U
#define SCB_AIRCR_PRIGROUP_MASK       0x00000700U
#define SCB_AIRCR_PRIGROUP_SHIFT      8U
#define SCB_AIRCR_COMMAND_MASK        0x00000007U


#define SCB_CFSR_MEMFAULT_MASK        0x000000FFU
#define SCB_CFSR_BUSFAULT_MASK        0x0000FF00U
#define SCB_CFSR_USAGEFAULT_MASK      0xFFFF0000U

#endif /* _SCB_PRIVATE_H */
