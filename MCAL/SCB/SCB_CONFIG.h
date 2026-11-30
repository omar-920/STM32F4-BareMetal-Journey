
/*
 * SCB_CONFIG.h
 *  Author: Omar
 */

#ifndef _SCB_CONFIG_H
#define _SCB_CONFIG_H

/**
 * @brief Priority Grouping Configuration for System Control Block (SCB)
 *
 * Select one of the priority grouping values defined in SCB_PRIVATE.h.
 * The STM32F401 implements four priority bits, so the resulting group and
 * subgroup field widths are limited to those four implemented bits.
 */
#define SCB_PRIORITY_GROUPING SCB_4GROUP_4SUBGROUP /**< Set the priority grouping configuration for the SCB. */

#endif /* _SCB_CONFIG_H */
