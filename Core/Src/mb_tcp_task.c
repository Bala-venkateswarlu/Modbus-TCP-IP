#include "FreeRTOS.h"
#include "task.h"
#include "mb.h"
#include "mbport.h"
#include "main.h"
 
extern void vMBTCPPortTask( void *arg );    /* in porttcp.c */

 
 void prvTcpPollTask( void *arg )
{

	if (eMBTCPInit(502) != MB_ENOERR)
	{
	    printf("Modbus TCP Init FAILED\r\n");
	}

	if (eMBEnable() != MB_ENOERR)
	{
	    printf("Modbus Enable FAILED\r\n");
	}

    for( ;; ) ( void )eMBPoll();
}
 
void vModbusTcpStart( void )
{
    BaseType_t ret1, ret2;

    ret1 = xTaskCreate(vMBTCPPortTask, "MB_TCP_NET", 2048, NULL,
                       tskIDLE_PRIORITY + 3, NULL);

    ret2 = xTaskCreate(prvTcpPollTask, "MB_TCP_PRT", 2048, NULL,
                       tskIDLE_PRIORITY + 3, NULL);

//    printf("Task1: %d, Task2: %d\r\n", ret1, ret2);
}
