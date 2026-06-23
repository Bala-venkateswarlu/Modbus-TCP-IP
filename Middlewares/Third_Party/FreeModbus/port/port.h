/*
 * =====================================================================
 * FreeModbus Port for STM32 Nucleo-F429ZI
 * =====================================================================
 * 
 * This header file contains the platform-specific type definitions and 
 * macros for the STM32F429xx microcontroller.
 * 
 * Target: STM32L476RG, STM32F429ZI (Nucleo boards)
 * Compiler: GCC/ARM Compiler
 * =====================================================================
 */

#ifndef _PORT_H
#define _PORT_H

#include <assert.h>
#include <stdint.h>
#include <stdbool.h>

/* Include CMSIS core header for ARM Cortex-M intrinsics */
#include "cmsis_compiler.h"
#include "cmsis_gcc.h"

/* ===================================================================
 * Inline and External C Declarations
 * =================================================================== */
#define INLINE                      inline
#define PR_BEGIN_EXTERN_C           extern "C" {
#define PR_END_EXTERN_C             }

/* ===================================================================
 * Critical Section Management (IRQ Control)
 * Disable/Enable interrupts for thread-safe operations
 * =================================================================== */
#define ENTER_CRITICAL_SECTION()    __disable_irq()
#define EXIT_CRITICAL_SECTION()     __enable_irq()

/* ===================================================================
 * Platform-Specific Type Definitions
 * Ensures compatibility across different compiler toolchains
 * =================================================================== */
typedef uint8_t         BOOL;       /**< Boolean type (1 byte) */
typedef unsigned char   UCHAR;      /**< Unsigned 8-bit character */
typedef char            CHAR;       /**< Signed 8-bit character */
typedef uint16_t        USHORT;     /**< Unsigned 16-bit integer */
typedef int16_t         SHORT;      /**< Signed 16-bit integer */
typedef uint32_t        ULONG;      /**< Unsigned 32-bit integer */
typedef int32_t         LONG;       /**< Signed 32-bit integer */

/* ===================================================================
 * Boolean Constants
 * =================================================================== */
#ifndef TRUE
#define TRUE            1           /**< Logical TRUE (non-zero) */
#endif

#ifndef FALSE
#define FALSE           0           /**< Logical FALSE (zero) */
#endif

/* ===================================================================
 * FreeModbus Core Interface Functions
 * =================================================================== */
void                    modbusInit(void);     /**< Initialize Modbus stack */
void                    modbusPoll(void);     /**< Poll Modbus state machine */

#endif /* _PORT_H */
