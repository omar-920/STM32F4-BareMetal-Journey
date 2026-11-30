/*
 * GPIO_PRIVATE.h
 *
 * Created: 10/24/2026
 *  Author: Omar
 */ 

#ifndef SYSTICK_PRIVATE_H_
#define SYSTICK_PRIVATE_H_

typedef struct SYSTICK_RegDef_t
{
    volatile u32 CTRL;          /* Offset: 0x00 */
    volatile u32 LOAD;          /* Offset: 0x04 */
    volatile u32 VAL;           /* Offset: 0x08 */
    volatile u32 CALIB;         /* Offset: 0x0C */
} SYSTICK_RegDef_t;

/* =====================================================================
 * CTRL REGISTER BITS
 * ===================================================================== */

#define SYSTICK_CTRL_ENABLE_Pos     0U
#define SYSTICK_CTRL_TICKINT_Pos    1U
#define SYSTICK_CTRL_CLKSOURCE_Pos  2U
#define SYSTICK_CTRL_COUNTFLAG_Pos  16U

#define SYSTICK_CTRL_ENABLE_Msk     (1UL << SYSTICK_CTRL_ENABLE_Pos)
#define SYSTICK_CTRL_TICKINT_Msk    (1UL << SYSTICK_CTRL_TICKINT_Pos)
#define SYSTICK_CTRL_CLKSOURCE_Msk  (1UL << SYSTICK_CTRL_CLKSOURCE_Pos)
#define SYSTICK_CTRL_COUNTFLAG_Msk  (1UL << SYSTICK_CTRL_COUNTFLAG_Pos)

/* =====================================================================
 * LOAD REGISTER
 * ===================================================================== */

/* LOAD register is only 24 bits wide */
#define SYSTICK_LOAD_RELOAD_Msk     0x00FFFFFFUL
#define SYSTICK_MAX_RELOAD          0x00FFFFFFUL



#endif/*SYSTICK_PRIVATE_H_*/