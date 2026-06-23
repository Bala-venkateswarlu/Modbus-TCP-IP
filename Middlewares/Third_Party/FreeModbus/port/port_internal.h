/*
 * =====================================================================
 * FreeModbus Port Internal Header - STM32 Nucleo-F429ZI
 * =====================================================================
 * 
 * Internal configuration header for STM32F4xx microcontroller series.
 * Includes hardware abstraction for UART and Timer configurations.
 * 
 * Target: STM32F429ZI Nucleo Board
 * Features: 168 MHz ARM Cortex-M4F, 256KB RAM, 2MB Flash
 * =====================================================================
 */

#ifndef _PORT_INTERNAL_H
#define _PORT_INTERNAL_H

#include "port.h"

/* ===================================================================
 * STM32 Family Detection and HAL Inclusion
 * Automatically selects appropriate HAL based on device define
 * =================================================================== */
#if defined(STM32F429xx) || defined(STM32F427xx)
  #include "stm32f4xx_hal.h"
  #define STM32F4_DEVICE      1
#elif defined(STM32F3xx)
  #include "stm32f3xx_hal.h"
#elif defined(STM32G4xx) || defined(STM32G431xx)
  #include "stm32g4xx_hal.h"
#elif defined(STM32F1xx)
  #include "stm32f1xx_hal.h"
#elif defined(STM32L4xx)
  #include "stm32l4xx_hal.h"
#else
  #error "No STM32 device family defined! Please define STM32F429xx or similar."
#endif

/* ===================================================================
 * UART IRQ Priority Configuration
 * Range: 0-15 (0 = highest priority, 15 = lowest)
 * Default: Priority 3, Subpriority 1
 * =================================================================== */
#ifndef MB_USART_IRQ_priority
  #define MB_USART_IRQ_priority     3
#endif

#ifndef MB_USART_IRQ_subpriority
  #define MB_USART_IRQ_subpriority  1
#endif

/* ===================================================================
 * Timer (TIM7) IRQ Priority Configuration
 * Range: 0-15 (0 = highest priority, 15 = lowest)
 * Default: Priority 4, Subpriority 1
 * =================================================================== */
#ifndef MB_TIM7_IRQ_priority
  #define MB_TIM7_IRQ_priority     4
#endif

#ifndef MB_TIM7_IRQ_subpriority
  #define MB_TIM7_IRQ_subpriority  1
#endif

/* ===================================================================
 * UART Selection Configuration
 * Default: USART2 (pins PA2=TX, PA3=RX) on Nucleo boards
 * Can be overridden to USART1 or USART3 if needed
 * =================================================================== */
#ifndef MB_USART_NR
//  #define MB_USART_NR   2
#define MB_USART_NR   3
#endif

/* ===================================================================
 * UART Hardware Configuration Macros
 * Dynamically configures GPIO and peripheral clocks based on selection
 * =================================================================== */
#if (MB_USART_NR == 1)
  /* USART1: TX=PA9, RX=PA10 */
  #define MB_USART                        USART1
  #define MB_USART_IRQn                   USART1_IRQn
  #define MB_USART_IRQHandler             USART1_IRQHandler
  #define MB_USART_CLK_ENABLE()           __HAL_RCC_USART1_CLK_ENABLE()
  #define MB_USART_CLK_DISABLE()          __HAL_RCC_USART1_CLK_DISABLE()
  
  #define MB_TX_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOA_CLK_ENABLE()
  #define MB_TX_GPIO_CLK_DISABLE()        __HAL_RCC_GPIOA_CLK_DISABLE()
  #define MB_TX_PORT                      GPIOA
  #define MB_TX_PIN                       GPIO_PIN_9
  #define MB_TX_AF                        GPIO_AF7_USART1
  
  #define MB_RX_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOA_CLK_ENABLE()
  #define MB_RX_GPIO_CLK_DISABLE()        __HAL_RCC_GPIOA_CLK_DISABLE()
  #define MB_RX_PORT                      GPIOA
  #define MB_RX_PIN                       GPIO_PIN_10
  #define MB_RX_AF                        GPIO_AF7_USART1

#elif (MB_USART_NR == 2)
  /* USART2: TX=PA2, RX=PA3 (Default on Nucleo-F429ZI) */
  #define MB_USART                        USART2
  #define MB_USART_IRQn                   USART2_IRQn
  #define MB_USART_IRQHandler             USART2_IRQHandler
  #define MB_USART_CLK_ENABLE()           __HAL_RCC_USART2_CLK_ENABLE()
  #define MB_USART_CLK_DISABLE()          __HAL_RCC_USART2_CLK_DISABLE()
  
  #define MB_TX_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOA_CLK_ENABLE()
  #define MB_TX_GPIO_CLK_DISABLE()        __HAL_RCC_GPIOA_CLK_DISABLE()
  #define MB_TX_PORT                      GPIOA
  #define MB_TX_PIN                       GPIO_PIN_2
  #define MB_TX_AF                        GPIO_AF7_USART2
  
  #define MB_RX_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOA_CLK_ENABLE()
  #define MB_RX_GPIO_CLK_DISABLE()        __HAL_RCC_GPIOA_CLK_DISABLE()
  #define MB_RX_PORT                      GPIOA
  #define MB_RX_PIN                       GPIO_PIN_3
  #define MB_RX_AF                        GPIO_AF7_USART2

#elif (MB_USART_NR == 3)
  /* USART3: TX=PB10, RX=PB11 */
  #define MB_USART                        USART3
  #define MB_USART_IRQn                   USART3_IRQn
  #define MB_USART_IRQHandler             USART3_IRQHandler
  #define MB_USART_CLK_ENABLE()           __HAL_RCC_USART3_CLK_ENABLE()
  #define MB_USART_CLK_DISABLE()          __HAL_RCC_USART3_CLK_DISABLE()
  
  #define MB_TX_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOB_CLK_ENABLE()
  #define MB_TX_GPIO_CLK_DISABLE()        __HAL_RCC_GPIOB_CLK_DISABLE()
  #define MB_TX_PORT                      GPIOB
  #define MB_TX_PIN                       GPIO_PIN_10
  #define MB_TX_AF                        GPIO_AF7_USART3
  
  #define MB_RX_GPIO_CLK_ENABLE()         __HAL_RCC_GPIOB_CLK_ENABLE()
  #define MB_RX_GPIO_CLK_DISABLE()        __HAL_RCC_GPIOB_CLK_DISABLE()
  #define MB_RX_PORT                      GPIOB
  #define MB_RX_PIN                       GPIO_PIN_11
  #define MB_RX_AF                        GPIO_AF7_USART3

#else
  #error "Unsupported MB_USART configuration. Please define MB_USART_NR as 1, 2, or 3."
#endif

/* ===================================================================
 * Timer Debug Configuration
 * Enable MB_TIMER_DEBUG to toggle LED during timer interrupts
 * Useful for debugging timing-critical operations
 * =================================================================== */
//#define MB_TIMER_DEBUG              1   /**< Set to 1 to enable debug output */
#define MB_TIMER_DEBUG_PORT         GPIOB
#define MB_TIMER_DEBUG_PIN          GPIO_PIN_13  /**< LD3 (Blue LED) on Nucleo-F429ZI */

/* ===================================================================
 * Debug Helper Functions (Inline)
 * Used to toggle debug GPIO pin for timing analysis
 * =================================================================== */
#if MB_TIMER_DEBUG == 1
/**
 * @brief Set debug pin HIGH during timer ISR execution
 */
static inline void vMBTimerDebugSetHigh(void)
{
    HAL_GPIO_WritePin(MB_TIMER_DEBUG_PORT, MB_TIMER_DEBUG_PIN, GPIO_PIN_SET);
}

/**
 * @brief Set debug pin LOW when timer ISR completes
 */
static inline void vMBTimerDebugSetLow(void)
{
    HAL_GPIO_WritePin(MB_TIMER_DEBUG_PORT, MB_TIMER_DEBUG_PIN, GPIO_PIN_RESET);
}
#else
#define vMBTimerDebugSetHigh()      /* NOP when debug disabled */
#define vMBTimerDebugSetLow()       /* NOP when debug disabled */
#endif

/* ===================================================================
 * UART Initialization Function Prototype
 * Called during system initialization
 * =================================================================== */
void MB_Uart_Init(void);

#endif /* _PORT_INTERNAL_H */
