/*
 * =====================================================================
 * FreeModbus Serial Port Implementation - STM32 Nucleo-F429ZI
 * =====================================================================
 * 
 * UART driver for Modbus RTU communication on STM32F429xx.
 * Features:
 *  - Direct register access for interrupt handling (no HAL blocking)
 *  - Support for 7/8 data bits and various parity configurations
 *  - Dynamic UART selection (USART1/2/3)
 *  - Configurable baud rates (9600 to 115200 typical)
 * 
 * Important Note on UART Configuration:
 * ST's HAL uses 9-bit word length for parity (8 data + 1 parity bit)
 * Standard Modbus specification requires 8E1 or 7E1 configuration
 * 
 * =====================================================================
 */

#include "port.h"
#include "mb.h"
#include "mbport.h"
#include "main.h"
#include "port_internal.h"
#include "stm32f4xx_it.h"
//#include "usart.h"        /* extern UART_HandleTypeDef huart2; */


/* ===================================================================
 * UART Handle Structure
 * Contains all configuration parameters for the UART peripheral
 * =================================================================== */
UART_HandleTypeDef uart_mb;
/* ===================================================================
 * xMBPortSerialInit - Initialize UART for Modbus Communication
 * 
 * Parameters:
 *  - ucPORT: UART port number (currently unused, configured via MB_USART_NR)
 *  - ulBaudRate: Baud rate in bits per second (e.g., 9600, 19200)
 *  - ucDataBits: Number of data bits (7 or 8)
 *  - eParity: Parity type (MB_PAR_NONE, MB_PAR_ODD, MB_PAR_EVEN)
 * 
 * Returns:
 *  - TRUE: UART initialized successfully
 *  - FALSE: Initialization failed (invalid configuration)
 * 
 * Notes:
 *  - Always uses 1 stop bit and no hardware flow control
 *  - Disables interrupts initially (enabled by vMBPortSerialEnable)
 *  - Supports both 7-bit and 8-bit data with optional parity
 * ===================================================================== */
BOOL xMBPortSerialInit(UCHAR ucPORT, ULONG ulBaudRate, UCHAR ucDataBits, eMBParity eParity, UCHAR ucStopBits)
{
    UNUSED(ucPORT);

    /* ---------------------------------------------------------------
     * Configure UART for Modbus communication
     * Common parameters: 1 stop bit, no flow control
     * --------------------------------------------------------------- */
    uart_mb.Instance          = MB_USART;
    uart_mb.Init.BaudRate     = ulBaudRate;
    uart_mb.Init.StopBits     = UART_STOPBITS_1;  /* Always use 1 stop bit */
    uart_mb.Init.Mode         = UART_MODE_TX_RX;
    uart_mb.Init.HwFlowCtl    = UART_HWCONTROL_NONE;
    uart_mb.Init.OverSampling = UART_OVERSAMPLING_16;

    /* ---------------------------------------------------------------
     * Configure word length and parity based on parameters
     * 
     * ST Hardware Quirk:
     * - For 8-bit with parity: use UART_WORDLENGTH_9B (8 data + 1 parity)
     * - For 7-bit with parity: use UART_WORDLENGTH_8B (7 data + 1 parity)
     * --------------------------------------------------------------- */
    if (ucDataBits == 8)
    {
        if (eParity == MB_PAR_NONE)
        {
            /* 8 data bits, no parity */
            uart_mb.Init.WordLength = UART_WORDLENGTH_8B;
            uart_mb.Init.Parity     = UART_PARITY_NONE;
        }
        else
        {
            /* 8 data bits + 1 parity bit = 9 bits total */
            uart_mb.Init.WordLength = UART_WORDLENGTH_9B;
            uart_mb.Init.Parity     = (eParity == MB_PAR_ODD) ? 
                                      UART_PARITY_ODD : UART_PARITY_EVEN;
        }
    }
    else if (ucDataBits == 7)
    {
        if (eParity == MB_PAR_NONE)
        {
            /* 7 data bits, no parity */
            uart_mb.Init.WordLength = UART_WORDLENGTH_8B;
            uart_mb.Init.Parity     = UART_PARITY_NONE;
        }
        else
        {
            /* 7 data bits + 1 parity bit = 8 bits total */
            uart_mb.Init.WordLength = UART_WORDLENGTH_8B;
            uart_mb.Init.Parity     = (eParity == MB_PAR_ODD) ? 
                                      UART_PARITY_ODD : UART_PARITY_EVEN;
        }
    }
    else
    {
        return FALSE;  /* Unsupported data bits configuration */
    }

    /* ---------------------------------------------------------------
     * Initialize UART peripheral with HAL
     * --------------------------------------------------------------- */
    if (HAL_UART_Init(&uart_mb) != HAL_OK)
    {
        return FALSE;  /* UART initialization failed */
    }

    /* ---------------------------------------------------------------
     * Disable all interrupts initially
     * Will be enabled by vMBPortSerialEnable() when needed
     * --------------------------------------------------------------- */
    __HAL_UART_DISABLE_IT(&uart_mb, UART_IT_RXNE);  /* Disable RX interrupt */
    __HAL_UART_DISABLE_IT(&uart_mb, UART_IT_TXE);   /* Disable TX interrupt */

    return TRUE;
}

/* ===================================================================
 * MB_Uart_Init - Prepare UART Peripheral and Interrupts
 * 
 * Called during system initialization before xMBPortSerialInit()
 * Enables peripheral clocks and configures NVIC interrupt controller
 * 
 * This function is separate from xMBPortSerialInit to allow:
 *  - Proper clock domain setup
 *  - HAL initialization sequences
 *  - Early system configuration
 * ===================================================================== */
void MB_Uart_Init(void)
{
    /* ---------------------------------------------------------------
     * Enable UART peripheral clock
     * Required before any peripheral register access
     * --------------------------------------------------------------- */
    MB_USART_CLK_ENABLE();

    /* ---------------------------------------------------------------
     * Enable GPIO clocks for TX and RX pins
     * May be the same GPIO port (e.g., GPIOA for USART1/2)
     * --------------------------------------------------------------- */
    MB_TX_GPIO_CLK_ENABLE();
    MB_RX_GPIO_CLK_ENABLE();

    /* ---------------------------------------------------------------
     * Configure NVIC for UART interrupt
     * Sets priority level but keeps interrupt disabled
     * Interrupt is enabled/disabled dynamically via vMBPortSerialEnable
     * --------------------------------------------------------------- */
    HAL_NVIC_SetPriority(MB_USART_IRQn, MB_USART_IRQ_priority, 
                        MB_USART_IRQ_subpriority);
    HAL_NVIC_DisableIRQ(MB_USART_IRQn);  /* Initially disabled */
}

/* ===================================================================
 * vMBPortSerialEnable - Enable/Disable UART RX and TX Interrupts
 * 
 * Parameters:
 *  - rxEnable: Non-zero to enable RX interrupt, zero to disable
 *  - txEnable: Non-zero to enable TX interrupt, zero to disable
 * 
 * Notes:
 *  - Directly manipulates UART control registers for efficiency
 *  - Does not use HAL functions to avoid overhead in ISR context
 *  - UART interrupt is enabled only if at least one direction is active
 *  - This is called frequently during Modbus state machine operation
 * ===================================================================== */
void vMBPortSerialEnable(BOOL rxEnable, BOOL txEnable)
{
    /* ---------------------------------------------------------------
     * Disable UART interrupt during configuration
     * Prevents race conditions
     * --------------------------------------------------------------- */
    HAL_NVIC_DisableIRQ(MB_USART_IRQn);
    
    /* ---------------------------------------------------------------
     * Configure receive interrupt
     * RXNEIE: RX Not Empty Interrupt Enable
     * --------------------------------------------------------------- */
    if (rxEnable)
        MB_USART->CR1 |= USART_CR1_RXNEIE;   /* Enable RX interrupt */
    else
        MB_USART->CR1 &= ~USART_CR1_RXNEIE;  /* Disable RX interrupt */

    /* ---------------------------------------------------------------
     * Configure transmit interrupt
     * TXE: TX Empty Interrupt Enable
     * --------------------------------------------------------------- */
    if (txEnable)
        MB_USART->CR1 |= USART_CR1_TXEIE;    /* Enable TX interrupt */
    else
        MB_USART->CR1 &= ~USART_CR1_TXEIE;   /* Disable TX interrupt */

    /* ---------------------------------------------------------------
     * Re-enable UART interrupt in NVIC if at least one direction active
     * Saves power by disabling interrupt when not needed
     * --------------------------------------------------------------- */
    if (rxEnable || txEnable)
        HAL_NVIC_EnableIRQ(MB_USART_IRQn);
}

/* ===================================================================
 * xMBPortSerialPutByte - Transmit Single Byte
 * 
 * Parameters:
 *  - byte: Character/byte to transmit
 * 
 * Returns:
 *  - TRUE: Byte written to TDR register
 *  - FALSE: Never (for compatibility)
 * 
 * Notes:
 *  - Directly writes to TDR (Transmit Data Register)
 *  - TX interrupt must be enabled to actually transmit
 *  - Called from ISR context when TX buffer is empty
 * ===================================================================== */
BOOL xMBPortSerialPutByte(CHAR byte)
{
    MB_USART->DR = (uint8_t)byte;  /* Write to transmit data register */
    return TRUE;
}

/* ===================================================================
 * xMBPortSerialGetByte - Receive Single Byte
 * 
 * Parameters:
 *  - byte: Pointer to store received byte
 * 
 * Returns:
 *  - TRUE: Byte read from RDR register
 *  - FALSE: Never (for compatibility)
 * 
 * Notes:
 *  - Directly reads from RDR (Receive Data Register)
 *  - Called from ISR context when RX data available
 *  - Reading RDR clears the RXNE flag
 * ===================================================================== */
BOOL xMBPortSerialGetByte(CHAR *byte)
{
    *byte = (char)(MB_USART->DR & 0xFF);  /* Read from receive data register */
    return TRUE;
}

/* ===================================================================
 * MB_USART_IRQHandler - UART Interrupt Service Routine
 * 
 * Handles both RX and TX interrupts for the configured UART.
 * Uses direct register access for minimal latency and maximum efficiency.
 * 
 * ISR Flow:
 *  1. Read ISR status register
 *  2. Check RX interrupt: call pxMBFrameCBByteReceived()
 *  3. Check TX interrupt: call pxMBFrameCBTransmitterEmpty()
 *  4. Clear error flags (parity, framing, noise, overrun)
 * 
 * Notes:
 *  - Does NOT call HAL_UART_IRQHandler to avoid overhead
 *  - Directly manipulates registers for maximum performance
 *  - Error handling clears but doesn't notify application
 *  - Called very frequently during active communication
 * ===================================================================== */
void MB_USART_IRQHandler(void)
{
    /* ---------------------------------------------------------------
     * Read current interrupt status and control registers
     * Volatile reads to ensure fresh values
     * --------------------------------------------------------------- */
    uint32_t isr = MB_USART->SR;  /* Interrupt Status Register */
    uint32_t cr1 = MB_USART->CR1;  /* Control Register 1 */

    /* ---------------------------------------------------------------
     * Check for RX Not Empty interrupt
     * RXNE: Receive Data Register Not Empty
     * CR1.RXNEIE: RX Not Empty Interrupt Enable
     * --------------------------------------------------------------- */
    if ((isr & USART_SR_RXNE) && (cr1 & USART_CR1_RXNEIE))
    {
        vMBTimerDebugSetLow();           /* Debug: mark RX ISR entry */
        pxMBFrameCBByteReceived();       /* Call FreeModbus RX handler */
    }

    /* ---------------------------------------------------------------
     * Check for TX Empty interrupt
     * TXE: Transmit Data Register Empty
     * CR1.TXEIE: TX Empty Interrupt Enable
     * --------------------------------------------------------------- */
    if ((isr & USART_SR_TXE) && (cr1 & USART_CR1_TXEIE))
    {
        pxMBFrameCBTransmitterEmpty();   /* Call FreeModbus TX handler */
    }

    /* ---------------------------------------------------------------
     * Clear error and status flags
     * Writing 1 to these bits in ICR (Interrupt Clear Register) clears them
     * 
     * Flags cleared:
     *  - PECF: Parity Error Clear Flag
     *  - FECF: Framing Error Clear Flag
     *  - NECF: Noise Error Clear Flag
     *  - ORECF: Overrun Error Clear Flag
     *  - IDLECF: Idle Line Detected Clear Flag
     * --------------------------------------------------------------- */
//    MB_USART->ICR = (USART_ICR_PECF | USART_ICR_FECF | USART_ICR_NECF |
//                     USART_ICR_ORECF | USART_ICR_IDLECF);
                     

    if (isr & (USART_SR_PE | USART_SR_FE | USART_SR_NE | USART_SR_ORE))
        {
            /* Read DR to clear error flags */
            volatile uint32_t temp = MB_USART->DR;
            (void)temp;  /* Avoid unused variable warning */
        }
    /* ---------------------------------------------------------------
     * Note: Do NOT call HAL_UART_IRQHandler here
     * It would:
     *  - Re-read registers (unnecessary)
     *  - Call registered callbacks (not used)
     *  - Add unnecessary overhead
     * Direct register access is more efficient for real-time systems
     * --------------------------------------------------------------- */

    //  HAL_UART_IRQHandler( &huart2 );
}

/* ===================================================================
 * End of portserial.c
 * ===================================================================== */
