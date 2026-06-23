/*
 * =====================================================================
 * FreeModbus Event Port Implementation - STM32 Nucleo-F429ZI
 * =====================================================================
 * 
 * Event queue for communication between ISRs and main Modbus state machine.
 * Simple single-event queue (sufficient for Modbus RTU):
 *  - UART ISR posts RX/TX events
 *  - Timer ISR posts timeout events
 *  - Main loop polls for events and calls state machine
 * 
 * Event Types:
 *  - EV_READY: Stack ready for operation
 *  - EV_FRAME_RECEIVED: Complete Modbus frame received
 *  - EV_EXECUTE: Execute received command
 *  - EV_FRAME_SENT: Response transmission complete
 * 
 * =====================================================================
 */

#include "mb.h"
#include "mbport.h"
#include "port_internal.h"

/* ===================================================================
 * Event Queue State Variables
 * 
 * Simple single-event queue design:
 *  - Only one event can be queued at a time (sufficient for RTU)
 *  - New event overwrites pending event (safe in Modbus context)
 *  - Atomic operations via interrupt disable
 * 
 * eQueuedEvent: Currently queued event type
 * xEventInQueue: TRUE if event is pending, FALSE if consumed
 * ===================================================================== */
static eMBEventType eQueuedEvent;
static BOOL xEventInQueue;

/* ===================================================================
 * xMBPortEventInit - Initialize Event Queue
 * 
 * Called once during FreeModbus initialization.
 * Sets event queue to empty state.
 * 
 * Returns:
 *  - TRUE: Always (successful initialization)
 * 
 * Notes:
 *  - No dynamic allocation required (static array in this implementation)
 *  - Event queue is lock-free (no mutex needed)
 * ===================================================================== */
BOOL xMBPortEventInit(void)
{
    xEventInQueue = FALSE;  /* Event queue is empty */
    return TRUE;
}

/* ===================================================================
 * xMBPortEventPost - Post Event from ISR to Main Loop
 * 
 * Parameters:
 *  - eEvent: Event type to queue
 *             (EV_FRAME_RECEIVED, EV_FRAME_SENT, etc.)
 * 
 * Returns:
 *  - TRUE: Event posted successfully
 *  - FALSE: Never (always succeeds in this implementation)
 * 
 * Called From:
 *  - UART ISR (pxMBFrameCBByteReceived, pxMBFrameCBTransmitterEmpty)
 *  - Timer ISR (pxMBPortCBTimerExpired)
 * 
 * Notes:
 *  - Called from ISR context (interrupt disabled by ISR)
 *  - If event already queued, new event overwrites it
 *  - Safe due to single event design and ISR disabling
 *  - No critical section needed here (ISR already has IRQ disabled)
 * ===================================================================== */
BOOL xMBPortEventPost(eMBEventType eEvent)
{
    /* ---------------------------------------------------------------
     * Post new event to queue
     * Overwrites any previous pending event
     * Safe because only one ISR source posts at a time
     * --------------------------------------------------------------- */
    xEventInQueue = TRUE;
    eQueuedEvent = eEvent;

    return TRUE;
}

/* ===================================================================
 * xMBPortEventGet - Retrieve and Clear Queued Event
 * 
 * Parameters:
 *  - eEvent: Pointer to event variable (output parameter)
 * 
 * Returns:
 *  - TRUE: Event was queued, copied to eEvent, and queue cleared
 *  - FALSE: No event in queue, eEvent unchanged
 * 
 * Called From:
 *  - Main loop (modbusPoll) in critical section protected by
 *    ENTER_CRITICAL_SECTION/EXIT_CRITICAL_SECTION
 * 
 * Usage Pattern:
 *  ENTER_CRITICAL_SECTION();
 *  if (xMBPortEventGet(&event))
 *  {
 *      // Process event from ISR
 *  }
 *  EXIT_CRITICAL_SECTION();
 * 
 * Notes:
 *  - Caller must handle critical section protection
 *  - Clears queue after reading (xEventInQueue = FALSE)
 *  - Prevents event from being processed twice
 *  - Fast operation (few CPU cycles)
 * ===================================================================== */
BOOL xMBPortEventGet(eMBEventType *eEvent)
{
    BOOL xEventHappened = FALSE;

    /* ---------------------------------------------------------------
     * Check if event is pending in queue
     * --------------------------------------------------------------- */
    if (xEventInQueue)
    {
        /* ---------------------------------------------------------------
         * Copy queued event to output parameter
         * --------------------------------------------------------------- */
        *eEvent = eQueuedEvent;

        /* ---------------------------------------------------------------
         * Clear queue flag
         * This marks event as consumed and allows next event to queue
         * --------------------------------------------------------------- */
        xEventInQueue = FALSE;

        /* ---------------------------------------------------------------
         * Indicate to caller that an event was retrieved
         * --------------------------------------------------------------- */
        xEventHappened = TRUE;
    }

    return xEventHappened;
}

/* ===================================================================
 * End of portevent.c
 * ===================================================================== */
