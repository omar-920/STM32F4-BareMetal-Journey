
/*
 * NVIC_PRIVATE.h
 *
 * Created: 10/11/2026 12:10:08 AM
 *  Author: Omar
 */

#ifndef NVIC_PRIVATE_H_
#define NVIC_PRIVATE_H_

#include "STD_TYPE.h"

typedef struct
{
    volatile u32 NVIC_ISER[8];    /**< Interrupt Set-Enable Registers (ISER), offset 0x000 */
    u32 Reserved1[24];            /**< Reserved, offset 0x020 - 0x07C */
    volatile u32 NVIC_ICER[8];    /**< Interrupt Clear-Enable Registers (ICER), offset 0x080 */
    u32 Reserved2[24];            /**< Reserved, offset 0x0A0 - 0x0FC */
    volatile u32 NVIC_ISPR[8];    /**< Interrupt Set-Pending Registers (ISPR), offset 0x100 */
    u32 Reserved3[24];            /**< Reserved, offset 0x120 - 0x17C */
    volatile u32 NVIC_ICPR[8];    /**< Interrupt Clear-Pending Registers (ICPR), offset 0x180 */
    u32 Reserved4[24];            /**< Reserved, offset 0x1A0 - 0x1FC */
    volatile u32 NVIC_IABR[8];    /**< Interrupt Active Bit Registers (IABR), offset 0x200 */
    u32 Reserved5[56];            /**< Reserved, offset 0x220 - 0x2FC */
    volatile u8 NVIC_IPR[240];    /**< Interrupt Priority Registers (IPR), offset 0x300 - 0x3EF */
    u32 Reserved6[644];           /**< Reserved, offset 0x3F0 - 0xDFF */
    volatile u32 NVIC_STIR;       /**< Software Trigger Interrupt Register, offset 0xE00 */
} NVIC_RegDef_t;

#define NVIC_BASE_ADDRESS 0xE000E100U /**< Base address of the NVIC peripheral. */
#define NVIC ((NVIC_RegDef_t *)NVIC_BASE_ADDRESS) /**< Pointer to the NVIC peripheral structure. */

#define NVIC_PRIORITY_BITS 4U
#define NVIC_PRIORITY_SHIFT 4U

#endif /* NVIC_PRIVATE_H_ */
