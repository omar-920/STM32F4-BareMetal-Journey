/*
 * STK_PRIVATE.h
 *
 * Created: 10/11/2026 12:10:08 AM
 *  Author: Omar
 */

#ifndef STK_PRIVATE_H_
#define STK_PRIVATE_H_

#include "STD_TYPE.h"

/* ========================================================================== */
/*                          STK Peripheral Definition                        */
/* ========================================================================== */

#define STK_BASE_ADDRESS 0xE000E010U /**< Base address of the STK peripheral. */

typedef struct
{
    volatile u32 CTRL;   /* Offset: 0x00 - Control and status register */
    volatile u32 LOAD;   /* Offset: 0x04 - Reload value register */
    volatile u32 VAL;    /* Offset: 0x08 - Current value register */
    volatile u32 CALIB;  /* Offset: 0x0C - Calibration value register */
} STK_t;

#define STK ((STK_t *)STK_BASE_ADDRESS) /**< Pointer to the STK peripheral structure. */

/* CTRL Register Bits */
#define STK_CTRL_ENABLE          0 /**< Enable the SysTick counter. */
#define STK_CTRL_TICKINT         1 /**< Enable SysTick exception request. */
#define STK_CTRL_CLKSOURCE       2 /**< Clock source selection. */
#define STK_CTRL_COUNTFLAG       16 /**< Count flag. */

/* Clock Source Options */
#define STK_SRC_AHB       1U /**< AHB clock source. */
#define STK_SRC_AHB_8  0U /**< AHB clock divided by 8 source. */


#define STK_MAX_RELOAD_VALUE    0xFFFFFFU /**< Maximum reload value for the SysTick timer. */

// Interval Modes
#define STK_SINGLE_INTERVAL         0U /**< Single-shot mode for the SysTick timer. */
#define STK_PERIODIC_INTERVAL           1U /**< Periodic mode for the SysTick timer. */





#endif /* STK_PRIVATE_H_ */
