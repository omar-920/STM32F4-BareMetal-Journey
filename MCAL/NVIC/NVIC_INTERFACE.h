
/*
 * NVIC_INTERFACE.h
 *
 * Created: 10/11/2026 12:10:08 AM
 *  Author: Omar
 */

#ifndef NVIC_INTERFACE_H_
#define NVIC_INTERFACE_H_

#include "STD_TYPE.h"


typedef u8 IRQn_Type;

/* ========================================================================== */
/*               External Interrupts - NVIC_xxx_IRQn Definitions              */
/* ========================================================================== */
#define NVIC_WWDG_IRQn                    0
#define NVIC_EXTI16_PVD_IRQn              1
#define NVIC_EXTI21_TAMP_STAMP_IRQn       2
#define NVIC_EXTI22_RTC_WKUP_IRQn         3
#define NVIC_FLASH_IRQn                   4
#define NVIC_RCC_IRQn                     5
#define NVIC_EXTI0_IRQn                   6
#define NVIC_EXTI1_IRQn                   7
#define NVIC_EXTI2_IRQn                   8
#define NVIC_EXTI3_IRQn                   9
#define NVIC_EXTI4_IRQn                   10
#define NVIC_DMA1_Stream0_IRQn            11
#define NVIC_DMA1_Stream1_IRQn            12
#define NVIC_DMA1_Stream2_IRQn            13
#define NVIC_DMA1_Stream3_IRQn            14
#define NVIC_DMA1_Stream4_IRQn            15
#define NVIC_DMA1_Stream5_IRQn            16
#define NVIC_DMA1_Stream6_IRQn            17
#define NVIC_ADC_IRQn                     18
#define NVIC_EXTI9_5_IRQn                 23
#define NVIC_TIM1_BRK_TIM9_IRQn           24
#define NVIC_TIM1_UP_TIM10_IRQn           25
#define NVIC_TIM1_TRG_COM_TIM11_IRQn      26
#define NVIC_TIM1_CC_IRQn                 27
#define NVIC_TIM2_IRQn                    28
#define NVIC_TIM3_IRQn                    29
#define NVIC_TIM4_IRQn                    30
#define NVIC_I2C1_EV_IRQn                 31
#define NVIC_I2C1_ER_IRQn                 32
#define NVIC_I2C2_EV_IRQn                 33
#define NVIC_I2C2_ER_IRQn                 34
#define NVIC_SPI1_IRQn                    35
#define NVIC_SPI2_IRQn                    36
#define NVIC_USART1_IRQn                  37
#define NVIC_USART2_IRQn                  38
#define NVIC_EXTI15_10_IRQn               40
#define NVIC_EXTI17_RTC_Alarm_IRQn        41
#define NVIC_EXTI18_OTG_FS_WKUP_IRQn      42
#define NVIC_DMA1_Stream7_IRQn            47
#define NVIC_SDIO_IRQn                    49
#define NVIC_TIM5_IRQn                    50
#define NVIC_SPI3_IRQn                    51
#define NVIC_DMA2_Stream0_IRQn            56
#define NVIC_DMA2_Stream1_IRQn            57
#define NVIC_DMA2_Stream2_IRQn            58
#define NVIC_DMA2_Stream3_IRQn            59
#define NVIC_DMA2_Stream4_IRQn            60
#define NVIC_OTG_FS_IRQn                  67
#define NVIC_DMA2_Stream5_IRQn            68
#define NVIC_DMA2_Stream6_IRQn            69
#define NVIC_DMA2_Stream7_IRQn            70
#define NVIC_USART6_IRQn                  71
#define NVIC_I2C3_EV_IRQn                 72
#define NVIC_I2C3_ER_IRQn                 73
#define NVIC_FPU_IRQn                     81
#define NVIC_SPI4_IRQn                    84

/* ========================================================================== */

Std_ReturnType MCAL_NVIC_EnableIRQ(IRQn_Type Copy_IRQn);
Std_ReturnType MCAL_NVIC_DisableIRQ(IRQn_Type Copy_IRQn);
Std_ReturnType MCAL_NVIC_SetPendingIRQ(IRQn_Type Copy_IRQn);
Std_ReturnType MCAL_NVIC_ClearPendingIRQ(IRQn_Type Copy_IRQn);
Std_ReturnType MCAL_NVIC_GetPendingIRQ(IRQn_Type Copy_IRQn, u8 *Copy_ReturnPindingFlag);
Std_ReturnType MCAL_NVIC_GetPriority(IRQn_Type Copy_IRQn, u8 *Copy_Priority);
Std_ReturnType MCAL_NVIC_SetPriority(IRQn_Type Copy_IRQn, u8 Copy_Priority);

Std_ReturnType MCAL_NVIC_GetActiveIRQ(IRQn_Type Copy_IRQn, u8 *Copy_ReturnActiveFlag);
Std_ReturnType MCAL_NVIC_TriggerSoftwareIRQ(IRQn_Type Copy_IRQn);
Std_ReturnType MCAL_NVIC_SetPriorityGroup(IRQn_Type Copy_IRQn,
                                         u8 Copy_GroupPriority,
                                         u8 Copy_SubPriority);
Std_ReturnType MCAL_NVIC_GetPriorityGroup(IRQn_Type Copy_IRQn,
                                         u8 *Copy_GroupPriority,
                                         u8 *Copy_SubPriority);

#endif /* NVIC_INTERFACE_H_ */
