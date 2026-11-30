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

The library is being developed incrementally. The current MCAL drivers are **RCC**, **GPIO**, **SCB**, **NVIC**, **EXTI**, and **SYSTICK** (in progress); higher layers (`HAL/` and `APP/`) are reserved for upcoming work.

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

Each milestone is an opportunity to understand the hardware more deeply while improving the structure and quality of the driver library.

## Upcoming Milestones

- [ ] **SysTick Driver** — system timer configuration, busy-wait delays, and periodic tick interrupts.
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
