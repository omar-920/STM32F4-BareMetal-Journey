# STM32F4 Bare-Metal Journey

> **From AVR to ARM Cortex-M4, one register at a time.**
>
> A hands-on learning journey building a modular, bare-metal driver library for the **STM32F401RCT6**—from scratch, without STM32 HAL or vendor standard libraries. This repository is both a practical embedded-systems project and a growing portfolio focused on clear interfaces, maintainable architecture, and professional coding practices.

![Platform](https://img.shields.io/badge/Platform-STM32F401RCT6-blue)
![Core](https://img.shields.io/badge/Core-ARM%20Cortex--M4-informational)
![Language](https://img.shields.io/badge/Language-C-lightgrey)
![Approach](https://img.shields.io/badge/Approach-Bare%20Metal-success)
![Status](https://img.shields.io/badge/Status-In%20Progress-orange)

## Repository Architecture

The project follows a layered structure to keep hardware access, reusable utilities, and application code clearly separated:

| Folder | Responsibility |
| --- | --- |
| `LIB/` | Shared low-level utilities and common definitions, such as standard types (`STD_TYPE.h`) and bit-manipulation macros (`BIT_MATH.h`). |
| `MCAL/` | Microcontroller abstraction drivers that configure and control STM32 peripherals and Cortex-M4 core registers directly. |
| `HAL/` | *(Planned)* Higher-level drivers that build on the MCAL and provide convenient interfaces for external hardware. |
| `APP/` | *(Planned)* Application code that brings the drivers together into demonstrations and firmware behavior. |

The library is being developed incrementally. The current MCAL drivers are **RCC**, **GPIO**, **SCB**, **NVIC**, **EXTI**, and **STK (SysTick)**; higher layers (`HAL/` and `APP/`) are reserved for upcoming work.

### File Naming Convention

Each MCAL peripheral module separates declarations, register maps, configuration, and implementation into four files:

- `*_INTERFACE.h` — Public types, constants, and function declarations.
- `*_PRIVATE.h` — Memory-mapped register structures and module-internal definitions.
- `*_CONFIG.h` — Pre-build compile-time configuration options.
- `*_PROGRAM.c` — Driver implementation following a MISRA-C-inspired single-exit-point pattern (`Std_ReturnType`).

## Learning Journey

### Milestones

- [x] **Milestone 1: RCC (Reset and Clock Control) Driver**
  - Mapped RCC hardware registers with C structures, using `volatile` members and precisely sized reserved fields to preserve register offsets.
  - Used bit masking to modify individual register fields while preserving unrelated settings.
  - Added pre-build configuration options for HSI, HSE, PLL, and AHB/APB bus prescalers.
  - Documented the driver API and configuration with Doxygen-style tags such as `@brief` and `@details`.
  - Established an initial MCAL interface for system clock initialization and peripheral clock enable/disable operations.
- [x] **Milestone 2: GPIO (General-Purpose I/O) Driver**
  - Added register definitions and pin configuration for GPIO ports A, B, and C.
  - Supports input, output, alternate-function, and analog modes; push-pull/open-drain output types; four speed settings; and pull-up/pull-down configuration.
  - Added APIs to initialize a pin, set or read its value, and toggle its output.
  - GPIO port clocks must be enabled through the RCC driver before using the GPIO APIs.
- [x] **Milestone 3: Core & External Interrupt System (`SCB`, `NVIC`, and `EXTI` Drivers)**
  - **SCB (System Control Block):** Implemented priority grouping configuration (`AIRCR` via `VECTKEY`), global interrupt enable/disable wrappers (`PRIMASK`), and configurable fault handlers (`MemManage`, `BusFault`, `UsageFault`) with CFSR status clearing.
  - **NVIC (Nested Vectored Interrupt Controller):** Implemented external IRQ enable/disable, pending and active state management, software interrupt triggering, and raw as well as split group/subpriority configuration.
  - **EXTI (External Interrupt/Event Controller):** Implemented GPIO-to-EXTI line mapping (`0–15`) via `SYSCFG_EXTICR`, rising/falling/both edge trigger selection, direct write-one-to-clear (`W1C`) pending flag handling, and decoupled ISR execution via function-pointer callbacks.
- [x] **Milestone 4: SysTick (`STK`) Driver**
  - Added direct register access for the Cortex-M4 SysTick peripheral and configurable AHB or AHB/8 clock selection.
  - Implemented blocking delays in ticks, milliseconds, and microseconds.
  - Added single and periodic interrupt intervals with callback functions, plus an API to stop an interval.
  - Added APIs to read the elapsed and remaining counter values.

Each milestone is an opportunity to understand the hardware more deeply while improving the structure and quality of the driver library.

## Upcoming Milestones

- [ ] **UART Driver** — asynchronous serial communication, baud-rate configuration, and interrupt-driven TX/RX.
- [ ] **SPI / I2C Drivers** — synchronous serial bus interfaces for external sensors and peripherals.
- [ ] **HAL & APP Layers** — reusable external hardware drivers and complete application demos.

More drivers and application examples will be added as the journey progresses.

## Current Driver APIs

| Driver | API | Description |
| --- | --- | --- |
| RCC | `MCAL_RCC_InitSysClock()` | Initializes the system clock using the compile-time settings in `MCAL/RCC/RCC_config.h`. |
| RCC | `MCAL_RCC_EnablePeripheral()` / `MCAL_RCC_DisablePeripheral()` | Enables or disables a peripheral clock on AHB1, AHB2, APB1, or APB2. |
| GPIO | `MCAL_GPIO_Init()` | Configures a pin using `GPIO_PinConfig_t`. |
| GPIO | `MCAL_GPIO_SetPinValue()` / `MCAL_GPIO_GetPinValue()` | Writes or reads a pin value. |
| GPIO | `MCAL_GPIO_TogglePin()` | Toggles a pin's output state. |
| SCB | `SCB_Init()` / `SCB_SetPriorityGrouping()` / `SCB_GetPriorityGrouping()` | Configures or reads the NVIC priority grouping in `SCB->AIRCR`. |

| SCB | `EnableGlobalInterrupts()` / `DisableGlobalInterrupts()` | Enables or disables global maskable interrupts via `PRIMASK`. |
| SCB | `SCB_EnableMemFault()` / `SCB_EnableBusFault()` / `SCB_EnableUsageFault()` | Enables configurable system fault exceptions (with matching `SCB_Clear*Fault()` APIs). |
| NVIC | `MCAL_NVIC_EnableIRQ()` / `MCAL_NVIC_DisableIRQ()` | Enables or disables an external IRQ channel in the NVIC. |
| NVIC | `MCAL_NVIC_SetPendingIRQ()` / `MCAL_NVIC_ClearPendingIRQ()` | Sets or clears an IRQ pending flag. |
| NVIC | `MCAL_NVIC_GetPendingIRQ()` / `MCAL_NVIC_GetActiveIRQ()` | Reads the pending or active execution state of an IRQ. |
| NVIC | `MCAL_NVIC_TriggerSoftwareIRQ()` | Triggers an external interrupt via software. |
| NVIC | `MCAL_NVIC_SetPriority()` / `MCAL_NVIC_GetPriority()` | Configures or reads the raw priority value for an IRQ. |
| NVIC | `MCAL_NVIC_SetPriorityGroup()` / `MCAL_NVIC_GetPriorityGroup()` | Configures or reads split group and subpriority levels for an IRQ. |
| EXTI | `MCAL_EXTI_Init()` | Maps a GPIO port to an EXTI line via `SYSCFG`, configures the trigger edge, clears pending state, and enables the line. |
| EXTI | `MCAL_EXTI_EnableLine()` / `MCAL_EXTI_DisableLine()` | Masks or unmasks an EXTI line. |
| EXTI | `MCAL_EXTI_SetTrigger()` | Selects rising, falling, or on-change edge detection. |
| EXTI | `MCAL_EXTI_ClearPendingFlag()` / `MCAL_EXTI_GetPendingFlag()` | Clears (via direct W1C mask) or reads an EXTI line pending flag. |
| EXTI | `MCAL_EXTI_SetCallback()` | Registers an application callback function to run inside the EXTI ISR. |
| STK | `MCAL_STK_Init()` | Selects the SysTick clock source configured in `MCAL/STK/STK_CONFIG.h` (AHB or AHB/8). |
| STK | `MCAL_STK_SetBusyWait()` / `MCAL_STK_Delay_ms()` / `MCAL_STK_Delay_us()` | Provides blocking delays using SysTick ticks, milliseconds, or microseconds. |
| STK | `MCAL_STK_SetIntervalSingle()` / `MCAL_STK_SetIntervalPeriodic()` | Starts a single or periodic SysTick interrupt interval and registers its callback. |
| STK | `MCAL_STK_StopInterval()` | Stops the active SysTick interval and clears its callback. |
| STK | `MCAL_STK_GetElapsedTime()` / `MCAL_STK_GetRemainingTime()` | Reads the elapsed or remaining SysTick counter value. |

The GPIO driver exposes ports A, B, and C (`GPIO_PORT_A` through `GPIO_PORT_C`) and pins 0–15, while the EXTI driver covers lines 0–15 (`EXTI_LINE0` through `EXTI_LINE15`) across ports A–D and H. The STK clock source and AHB frequency are configured in `MCAL/STK/STK_CONFIG.h`.

## Getting Started

Clone the repository to explore the source:

```bash
git clone [https://github.com/omar-920/STM32F4-BareMetal-Journey.git](https://github.com/omar-920/STM32F4-BareMetal-Journey.git)
cd STM32F4-BareMetal-Journey
