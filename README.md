# STM32F401RCT6 Bare-Metal MCAL Drivers

A learning project for building a register-level driver layer for the
**STM32F401RCT6** microcontroller and its **ARM Cortex-M4** core. The drivers
use direct memory-mapped register access and do not use STM32Cube HAL.

> **Project status:** Work in progress. This repository currently contains
> library and MCAL source files, but no `APP/main.c`, HAL implementation, build
> project, startup/vector-table files, or Proteus schematic.

## Architecture

```text
.
├── .gitignore
├── README.md
├── LIB/
│   ├── BIT_MATH.h
│   └── STD_TYPE.h
└── MCAL/
    ├── EXTI/
    │   ├── EXTI_CONFIG.h
    │   ├── EXTI_INTERFACE.h
    │   ├── EXTI_PRIVATE.h
    │   └── EXTI_PROGRAM.c
    ├── GPIO/
    │   ├── GPIO_CONFIG.h
    │   ├── GPIO_INTERFACE.h
    │   ├── GPIO_PRIVATE.h
    │   └── GPIO_PROGRAM.c
    ├── NVIC/
    │   ├── NVIC_CONFIG.h
    │   ├── NVIC_INTERFACE.h
    │   ├── NVIC_PRIVATE.h
    │   └── NVIC_PROGRAM.c
    ├── RCC/
    │   ├── RCC_config.h
    │   ├── RCC_interface.h
    │   ├── RCC_private.h
    │   └── RCC_program.c
    ├── SCB/
    │   ├── SCB_CONFIG.h
    │   ├── SCB_INTERFACE.h
    │   ├── SCB_PRIVATE.h
    │   └── SCB_PROGRAM.c
    └── SYSTICK/
        ├── SYSTICK_INTERFACE.h
        ├── SYSTICK_PRIVATE.h
        └── SYSTICK_PROGRAM.c
```

- **`LIB/`** contains common type aliases and bit-manipulation macros.
- **`MCAL/`** contains low-level drivers that configure the MCU peripherals and
  core registers.
- **`HAL/` and `APP/` are not present in the current workspace.** They are
  possible future layers, not implemented project folders at this time.

### File naming

Most MCAL modules separate declarations and implementation into:

- `*_INTERFACE.h` — public types, constants, and function declarations.
- `*_PRIVATE.h` — register maps and module-internal definitions.
- `*_CONFIG.h` — compile-time configuration.
- `*_PROGRAM.c` — function implementations.

The RCC module uses lowercase suffixes (`_config`, `_interface`, `_private`,
`_program`). Some configuration/source files are currently empty; see module
status below.

## Implemented MCAL Modules

“Implemented” here means that source code and/or public APIs exist in the
workspace. It does not imply that every configuration path has been validated
on hardware.

### RCC — Reset and Clock Control

Files: `MCAL/RCC/RCC_{config,interface,private,program}.*`

The driver defines RCC register access, compile-time clock-source options, and
peripheral clock enable/disable operations.

Public APIs:

- `MCAL_RCC_InitSysClock()`
- `MCAL_RCC_EnablePeripheral()`
- `MCAL_RCC_DisablePeripheral()`

Peripheral clock operations select AHB1, AHB2, APB1, or APB2 and accept a
peripheral bit number. The current configuration selects HSE. The PLL
configuration path is incomplete: its factor values are not programmed by the
implementation, and the readiness loops have no timeout. The configured
peripheral prescalers are also not applied by the current initialization
function.

### GPIO — General-Purpose I/O

Files: `MCAL/GPIO/GPIO_{CONFIG,INTERFACE,PRIVATE,PROGRAM}.*`

The interface exposes ports A, B, and C; pins 0–15; input, output,
alternate-function, and analog modes; output type, speed, and pull
configuration.

Public APIs:

- `MCAL_GPIO_Init()`
- `MCAL_GPIO_SetPinValue()`
- `MCAL_GPIO_GetPinValue()`
- `MCAL_GPIO_TogglePin()`

The application must enable the relevant GPIO clock through RCC before using
the driver. Alternate-function mode is selectable, but the current public
configuration does not provide an alternate-function number and the
initialization code does not program the AFR registers. The GPIO configuration
header is empty.

### SCB — System Control Block

Files: `MCAL/SCB/SCB_{CONFIG,INTERFACE,PRIVATE,PROGRAM}.*`

The driver maps SCB registers, configures priority grouping, provides global
interrupt wrappers, enables configurable fault handlers, and clears their
CFSR status bits.

Public APIs:

- `SCB_Init()`
- `SCB_SetPriorityGrouping()` / `SCB_GetPriorityGrouping()`
- `DisableGlobalInterrupts()` / `EnableGlobalInterrupts()`
- `SCB_EnableMemFault()`, `SCB_EnableBusFault()`,
  `SCB_EnableUsageFault()`
- `SCB_ClearMemFault()`, `SCB_ClearBusFault()`,
  `SCB_ClearUsageFault()`

`SCB_Init()` applies the grouping selected in `SCB_CONFIG.h`. The available
priority grouping values are declared in the public interface.

### NVIC — Nested Vectored Interrupt Controller

Files: `MCAL/NVIC/NVIC_{CONFIG,INTERFACE,PRIVATE,PROGRAM}.*`

The driver handles the STM32F401 external IRQs, including IRQ enable/disable,
pending and active state, software triggering, and priority access. The
priority APIs support raw priority values and group/subpriority values based
on the SCB priority grouping.

Public APIs:

- `MCAL_NVIC_EnableIRQ()` / `MCAL_NVIC_DisableIRQ()`
- `MCAL_NVIC_SetPendingIRQ()` / `MCAL_NVIC_ClearPendingIRQ()`
- `MCAL_NVIC_GetPendingIRQ()` / `MCAL_NVIC_GetActiveIRQ()`
- `MCAL_NVIC_TriggerSoftwareIRQ()`
- `MCAL_NVIC_SetPriority()` / `MCAL_NVIC_GetPriority()`
- `MCAL_NVIC_SetPriorityGroup()` / `MCAL_NVIC_GetPriorityGroup()`

The IRQ validation rejects reserved indices for the target device. The
`NVIC_IRQ_COUNT` comment in the configuration header is stale: the interface
includes SPI4 at IRQ 84, so the valid IRQs are sparse rather than a continuous
range ending at 81.

### EXTI — External Interrupt/Event Controller

Files: `MCAL/EXTI/EXTI_{CONFIG,INTERFACE,PRIVATE,PROGRAM}.*`

The current driver covers GPIO EXTI lines 0–15. It maps a line to a port via
SYSCFG, selects rising, falling, or both edges, masks/unmasks the line, reads
or clears pending state, and dispatches registered callbacks from the line
handlers. The interface currently provides port mappings for A–D and H.

Public APIs:

- `MCAL_EXTI_Init()`
- `MCAL_EXTI_EnableLine()` / `MCAL_EXTI_DisableLine()`
- `MCAL_EXTI_SetTrigger()`
- `MCAL_EXTI_ClearPendingFlag()` / `MCAL_EXTI_GetPendingFlag()`
- `MCAL_EXTI_SetCallback()`

`MCAL_EXTI_ClearPendingFlag()` clears EXTI pending state using a direct
write-one-to-clear (W1C) mask. The caller must configure the GPIO input and
enable the GPIO and SYSCFG clocks through RCC. EXTI initialization does not
enable the corresponding NVIC IRQ; the application must do that separately.
The current port validation omits GPIOE.

## Shared Types and Coding Practices

- `LIB/STD_TYPE.h` defines project aliases such as `u8`, `u16`, `u32`, and
  `Std_ReturnType`, plus `E_OK` and `E_NOT_OK`. Many MCAL functions use a local
  status variable and a single final return, which is **MISRA-C-inspired**;
  this project does not claim full MISRA-C compliance.
- The project uses compile-time `#define` configuration in modules such as RCC,
  SCB, and NVIC. Not every module has a populated configuration file.
- Register structures use `volatile` members and reserved fields to represent
  hardware layouts. EXTI's W1C pending register is cleared by writing only the
  target bit mask, avoiding a read-modify-write.
- `MCAL_EXTI_SetCallback()` stores application callbacks so the EXTI handlers
  can dispatch line-specific behavior without embedding application logic in
  the driver.

The type aliases are not all guaranteed to have their names' implied widths on
every compiler: `u64` and `s64` are based on `long`, whose width is
implementation-defined. Treat them as project aliases rather than portable
fixed-width types until they are defined using a guaranteed-width type.

## Application and Build Status

There is no `APP/main.c` in the current workspace and no application demo to
describe. In particular, an EXTI-driven LED toggle on PC13 using a PA0
push-button is **not present** in the repository.

No Keil uVision project, startup/vector-table source, linker/scatter file,
build scripts, or Proteus schematic is present either. As a result, there are
no repository-verified Keil build or Proteus simulation steps yet. Those
project and board-specific files must be added before an application can be
built or simulated.
