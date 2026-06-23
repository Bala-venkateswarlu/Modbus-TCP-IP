#include "FreeRTOS.h"
#include "task.h"
#include "mb.h"
#include "mbport.h"
 
static void prvRtuTask( void *arg )
{
    ( void )arg;
    eMBInit( MB_RTU, 0x01, 0, 9600, MB_PAR_NONE,1 );
    eMBEnable();
    for( ;; ) ( void )eMBPoll();    /* blocks inside event group */
}
 
void vModbusRtuStart( void )
{
    xTaskCreate( prvRtuTask, "MB_RTU", 512, NULL, tskIDLE_PRIORITY + 2, NULL );
}
