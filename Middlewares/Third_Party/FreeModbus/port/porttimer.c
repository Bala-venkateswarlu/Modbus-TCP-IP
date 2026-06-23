/*
 * =====================================================================
 * FreeModbus Timer Port Implementation - STM32 Nucleo-F429ZI
 * =====================================================================
 * 
 * Timer ISR and management for Modbus RTU timing requirements.
 * Uses TIM7 (General Purpose Timer) for 50µs tick generation.
 * 
 * Modbus RTU Timing:
 *  - Character timeout: typically 3.5x bit time at configured baud
 *  - Frame timeout: 3.5 characters
 *  - Response delay: configurable (default 50ms)
 * 
 * Implementation:
 *  - TIM7 generates 50µs interrupts
 *  - Software counter counts 50µs ticks until timeout
 *  - vMBPortTimersDisable stops timer and calls timeout callback
 * 
 * =====================================================================
 */

#include "mb.h"
#include "mbport.h"
#include "port_internal.h"
#include "main.h"  /* Include for GPIO definitions and HAL setup */

/* ===================================================================
 * Timer Handle and Configuration
 * TIM7 is a 16-bit basic timer with no I/O capability (ideal for SW timing)
 * =================================================================== */
static TIM_HandleTypeDef h_tim7;

/* ===================================================================
 * Timer State Variables
 * 
 * timeout: Programmed timeout value (in 50µs units)
 *          Set by xMBPortTimersInit and used by vMBPortTimersEnable
 * 
 * downcounter: Decremented by each 50µs tick
 *              When reaches 0, timer has expired
 * ===================================================================== */
static USHORT timeout     = 0;
static USHORT downcounter = 0;

/* ===================================================================
 * xMBPortTimersInit - Initialize Timer Peripheral
 * 
 * Parameters:
 *  - usTim1Timerout50us: Timeout value in units of 50 microseconds
 *                        Example: 100 = 5 milliseconds (100 * 50µs)
 * 
 * Returns:
 *  - TRUE: Timer initialized successfully
 *  - FALSE: Initialization failed
 * 
 * Configuration:
 *  - Prescaler: Calculated to generate 1µs clock
 *  - Period: 50 (generates 50µs overflow at 1µs clock)
 *  - Frequency: 20 kHz overflow rate
 *  - No external triggering or master/slave mode
 * 
 * Notes:
 *  - Called once during FreeModbus initialization
 *  - Must be called before vMBPortTimersEnable
 *  - Configures NVIC but doesn't enable interrupt
 * ===================================================================== */
BOOL xMBPortTimersInit(USHORT usTim1Timerout50us)
{
    /* ---------------------------------------------------------------
     * Enable TIM7 peripheral clock
     * Must be done before any peripheral access
     * --------------------------------------------------------------- */
    __HAL_RCC_TIM7_CLK_ENABLE();

    TIM_MasterConfigTypeDef sMasterConfig;

    /* ---------------------------------------------------------------
     * Initialize Timer 7 Structure
     * --------------------------------------------------------------- */
    h_tim7.Instance = TIM7;

    /* ---------------------------------------------------------------
     * Calculate prescaler for 1µs clock
     * Formula: PSC = (Clock Frequency / 1,000,000) - 1
     * 
     * STM32F429: APB1 runs at 42 MHz (before prescaler)
     * Result: (42,000,000 / 1,000,000) - 1 = 41
     * 
     * HAL_RCC_GetPCLK1Freq() returns actual clock after prescalers
     * --------------------------------------------------------------- */
    h_tim7.Init.Prescaler = (HAL_RCC_GetPCLK1Freq() / 1000000) - 1;

    /* ---------------------------------------------------------------
     * Counter Mode: Upcounting
     * Timer counts from 0 to Period, then wraps (generates overflow)
     * --------------------------------------------------------------- */
    h_tim7.Init.CounterMode = TIM_COUNTERMODE_UP;

    /* ---------------------------------------------------------------
     * Period: 50 counts
     * At 1µs per count, generates overflow every 50µs
     * ARR (Auto Reload Register) = Period - 1 (hardware behavior)
     * --------------------------------------------------------------- */
    h_tim7.Init.Period = 50 - 1;  /* 50µs period at 1µs clock */

    /* ---------------------------------------------------------------
     * Store programmed timeout for use by vMBPortTimersEnable
     * --------------------------------------------------------------- */
    timeout = usTim1Timerout50us;

    /* ---------------------------------------------------------------
     * Initialize timer base
     * Configures prescaler, period, and counter mode in hardware
     * --------------------------------------------------------------- */
    if (HAL_TIM_Base_Init(&h_tim7) != HAL_OK)
    {
        return FALSE;  /* Initialization failed */
    }

    /* ---------------------------------------------------------------
     * Configure Master/Slave synchronization
     * Not used in this application but required by HAL
     * --------------------------------------------------------------- */
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&h_tim7, &sMasterConfig) != HAL_OK)
    {
        return FALSE;  /* Configuration failed */
    }

    /* ---------------------------------------------------------------
     * Configure NVIC (Nested Vectored Interrupt Controller)
     * Sets priority level but leaves interrupt disabled
     * --------------------------------------------------------------- */
    HAL_NVIC_SetPriority(TIM7_IRQn, MB_TIM7_IRQ_priority, 
                        MB_TIM7_IRQ_subpriority);

    /* ---------------------------------------------------------------
     * Optional: Configure debug output pin for oscilloscope/analyzer
     * Allows timing verification via GPIO toggle during ISR
     * --------------------------------------------------------------- */
#if MB_TIMER_DEBUG == 1
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    /* Enable GPIO clock for debug port */
    if (MB_TIMER_DEBUG_PORT == GPIOA)
        __HAL_RCC_GPIOA_CLK_ENABLE();
    else if (MB_TIMER_DEBUG_PORT == GPIOB)
        __HAL_RCC_GPIOB_CLK_ENABLE();
    else if (MB_TIMER_DEBUG_PORT == GPIOC)
        __HAL_RCC_GPIOC_CLK_ENABLE();

    /* Configure GPIO as output */
    GPIO_InitStruct.Pin = MB_TIMER_DEBUG_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;     /* Push-pull output */
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(MB_TIMER_DEBUG_PORT, &GPIO_InitStruct);

    /* Initialize to low (not active) */
    vMBTimerDebugSetLow();
#endif

    return TRUE;
}

/* ===================================================================
 * vMBPortTimersEnable - Start Timer with Programmed Timeout
 * 
 * Activates the timer with the timeout value set in xMBPortTimersInit.
 * Restarts the countdown every time this is called.
 * 
 * Called by FreeModbus state machine to set inter-character timeout,
 * character timeout, and other timing-dependent operations.
 * 
 * Notes:
 *  - Resets downcounter to full timeout value
 *  - Enables both timer and interrupt in NVIC
 *  - Timer will keep running until vMBPortTimersDisable is called
 *  - Does not modify timeout value (set in xMBPortTimersInit)
 * ===================================================================== */
void vMBPortTimersEnable(void)
{
    /* ---------------------------------------------------------------
     * Reset countdown counter to programmed timeout value
     * Timer ISR will decrement this on each 50µs tick
     * --------------------------------------------------------------- */
    downcounter = timeout;

    /* ---------------------------------------------------------------
     * Debug: Set output pin HIGH when timer starts
     * Used to analyze timing with oscilloscope
     * --------------------------------------------------------------- */
    vMBTimerDebugSetHigh();

    /* ---------------------------------------------------------------
     * Start TIM7 with interrupts enabled
     * HAL_TIM_Base_Start_IT:
     *  - Clears timer counter
     *  - Enables update interrupt
     *  - Starts counting
     * --------------------------------------------------------------- */
    HAL_TIM_Base_Start_IT(&h_tim7);

    /* ---------------------------------------------------------------
     * Enable interrupt in NVIC
     * Allows TIM7_IRQHandler to be called on updates
     * --------------------------------------------------------------- */
    HAL_NVIC_EnableIRQ(TIM7_IRQn);
}

/* ===================================================================
 * vMBPortTimersDisable - Stop Timer
 * 
 * Stops timer and disables interrupts.
 * Called when timeout is no longer needed (e.g., after receiving response).
 * 
 * Notes:
 *  - Stops timer immediately
 *  - Disables NVIC interrupt
 *  - Does not clear downcounter (not used when disabled)
 *  - Can be called from ISR context
 * ===================================================================== */
void vMBPortTimersDisable(void)
{
    /* ---------------------------------------------------------------
     * Stop timer and disable its interrupt
     * HAL_TIM_Base_Stop_IT:
     *  - Stops the timer counter
     *  - Disables the update interrupt
     * --------------------------------------------------------------- */
    HAL_TIM_Base_Stop_IT(&h_tim7);

    /* ---------------------------------------------------------------
     * Disable interrupt in NVIC
     * Prevents TIM7_IRQHandler from being called
     * --------------------------------------------------------------- */
    HAL_NVIC_DisableIRQ(TIM7_IRQn);

    /* ---------------------------------------------------------------
     * Debug: Set output pin LOW when timer stops
     * Oscilloscope shows active low pulse while timer is running
     * --------------------------------------------------------------- */
    vMBTimerDebugSetLow();
}

/* ===================================================================
 * TIM7_IRQHandler - Timer Interrupt Service Routine
 * 
 * Called every 50 microseconds while timer is enabled.
 * 
 * Flow:
 *  1. Check if this is a TIM7 update interrupt
 *  2. Clear the update interrupt flag
 *  3. Decrement countdown counter
 *  4. If counter reaches 0:
 *     a. Call pxMBPortCBTimerExpired() callback
 *     b. Callback will decide to stop or continue timer
 *  5. Call HAL interrupt handler (minimal overhead)
 * 
 * Notes:
 *  - Must complete within ~50µs (Modbus timing critical)
 *  - Directly accesses registers for minimum latency
 *  - pxMBPortCBTimerExpired() is FreeModbus callback
 * ===================================================================== */
void TIM7_IRQHandler(void)
{
    /* ---------------------------------------------------------------
     * Check if this is a TIM7 update interrupt
     * Verifies both interrupt flag and interrupt enable status
     * --------------------------------------------------------------- */
    if (__HAL_TIM_GET_FLAG(&h_tim7, TIM_FLAG_UPDATE) != RESET && 
        __HAL_TIM_GET_IT_SOURCE(&h_tim7, TIM_IT_UPDATE) != RESET)
    {
        /* ---------------------------------------------------------------
         * Clear the update interrupt flag
         * Required before exiting ISR to prevent re-triggering
         * --------------------------------------------------------------- */
        __HAL_TIM_CLEAR_IT(&h_tim7, TIM_IT_UPDATE);

        /* ---------------------------------------------------------------
         * Decrement countdown and check for timeout expiration
         * Happens every 50µs while timer is enabled
         * --------------------------------------------------------------- */
        if (--downcounter == 0)
        {
            /* ---------------------------------------------------------------
             * Debug: Set pin LOW to show ISR execution time
             * --------------------------------------------------------------- */
            vMBTimerDebugSetLow();

            /* ---------------------------------------------------------------
             * Call FreeModbus timeout callback
             * FreeModbus state machine decides next action:
             *  - May stop timer (vMBPortTimersDisable)
             *  - May restart timer (vMBPortTimersEnable)
             *  - May ignore for certain state transitions
             * --------------------------------------------------------------- */
            pxMBPortCBTimerExpired();
        }
    }

    /* ---------------------------------------------------------------
     * Call HAL timer IRQ handler
     * Handles any other TIM7 interrupts and cleans up HAL state
     * Minimal overhead when only update interrupt is enabled
     * --------------------------------------------------------------- */
    HAL_TIM_IRQHandler(&h_tim7);
}

/* ===================================================================
 * End of porttimer.c
 * ===================================================================== */
