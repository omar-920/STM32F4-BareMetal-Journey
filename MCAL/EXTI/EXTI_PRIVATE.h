/*
 * EXTI_PRIVATE.h
 *
 * Created: 10/11/2026 12:10:08 AM
 *  Author: Omar
 */

#ifndef EXTI_PRIVATE_H_
#define EXTI_PRIVATE_H_

#include "STD_TYPE.h"

/* ========================================================================== */
/*                          EXTI Peripheral Definition                        */
/* ========================================================================== */
#define EXTI_BASE_ADDRESS 0x40013C00U /**< Base address of the EXTI peripheral. */

typedef struct
{
    volatile u32 IMR;    /* Offset: 0x00 - Interrupt mask register */
    volatile u32 EMR;    /* Offset: 0x04 - Event mask register */
    volatile u32 RTSR;   /* Offset: 0x08 - Rising trigger selection register */
    volatile u32 FTSR;   /* Offset: 0x0C - Falling trigger selection register */
    volatile u32 SWIER;  /* Offset: 0x10 - Software interrupt event register */
    volatile u32 PR;     /* Offset: 0x14 - Pending register */
} EXTI_t;

#define EXTI ((EXTI_t *)EXTI_BASE_ADDRESS) /**< Pointer to the EXTI peripheral structure. */

/* ========================================================================== */
/*                   SYSCFG Peripheral Definition (For EXTICR)                */
/* ========================================================================== */
#define SYSCFG_BASE_ADDRESS 0x40013800U /**< Base address of the SYSCFG peripheral. */

typedef struct
{
    volatile u32 MEMRMP;      /* Offset: 0x00 - Memory remap register */
    volatile u32 PMC;         /* Offset: 0x04 - Peripheral mode configuration register */
    volatile u32 EXTICR[4];   /* Offset: 0x08 - 0x14 - External interrupt configuration registers 1..4 */
    volatile u32 RESERVED[2]; /* Offset: 0x18 - 0x1C - Reserved */
    volatile u32 CMPCR;       /* Offset: 0x20 - Compensation cell control register */
} SYSCFG_t;

#define SYSCFG ((SYSCFG_t *)SYSCFG_BASE_ADDRESS) /**< Pointer to the SYSCFG peripheral structure. */

/* ========================================================================== */
/*                              Private Macros                                */
/* ========================================================================== */
#define EXTI_LINES_COUNT        16U /**< Number of GPIO EXTI lines (0 to 15). */
#define EXTI_LINE_ENABLED       1U
#define EXTI_LINE_DISABLED      0U

#endif /* EXTI_PRIVATE_H_ */