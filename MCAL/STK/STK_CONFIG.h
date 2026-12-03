/*
 * STK_CONFIG.h
 *
 * Created: 10/11/2026 12:10:08 AM
 *  Author: Omar
 */

#ifndef STK_CONFIG_H_
#define STK_CONFIG_H_

#include "STD_TYPE.h"

/* ========================================================================== */
/*                          STK Configuration                        */
/* ========================================================================== */


/* Options:
 * STK_SRC_AHB
 * STK_SRC_AHB_8
 */

#define STK_CLK_SOURCE STK_SRC_AHB 


/**< Define the frequency of the clock source in Hz. Adjust this value based on your system clock configuration. */

#define STK_AHB_CLK_HZ 16000000UL
#endif /* STK_CONFIG_H_ */
