/* Middlewares/Third_Party/FreeModbus/port/porttcp.c
 * lwIP NETCONN backend for Modbus TCP slave.
 * Mirrors demo/LINUXTCP/port/porttcp.c with NETCONN replacing BSD sockets.
 */
#include <string.h>
#include "port.h"
#include "mb.h"
#include "mbport.h"
 
#include "FreeRTOS.h"
#include "task.h"
#include "lwip/api.h"
#include "lwip/sys.h"
 
/* MBAP layout — identical to upstream */
#define MB_TCP_UID          6
#define MB_TCP_LEN          4
#define MB_TCP_FUNC         7
 
#define MB_TCP_DEFAULT_PORT 502
#define MB_TCP_BUF_SIZE     ( 256 + 7 )   /* MBAP + max PDU */
 
static struct netconn *xListener;
static struct netconn *xClient;
 
static UCHAR  aucTCPBuf[ MB_TCP_BUF_SIZE ];
static USHORT usTCPBufPos;
static USHORT usTCPFrameBytesLeft;
static USHORT usTransactionID;
static USHORT ucUnitID;
 
/* ------------------------------------------------------------------------ */
BOOL
xMBTCPPortInit( USHORT usTCPPort )
{
    USHORT usPort = ( usTCPPort == 0 ) ? MB_TCP_DEFAULT_PORT : usTCPPort;
 
    xListener = netconn_new( NETCONN_TCP );
    if( xListener == NULL ) return FALSE;
    if( netconn_bind( xListener, NULL, usPort ) != ERR_OK )
    {
        netconn_delete( xListener );
        xListener = NULL;
        return FALSE;
    }
    netconn_listen( xListener );
    return TRUE;
}
 
void
vMBTCPPortClose( void )
{
    if( xClient != NULL )
    {
        netconn_close( xClient );
        netconn_delete( xClient );
        xClient = NULL;
    }
    if( xListener != NULL )
    {
        netconn_close( xListener );
        netconn_delete( xListener );
        xListener = NULL;
    }
}
 
void
vMBTCPPortDisable( void )
{
    if( xClient != NULL )
    {
        netconn_close( xClient );
        netconn_delete( xClient );
        xClient = NULL;
    }
}
 
/* ------------------------------------------------------------------------
 * Called by the MB stack from inside eMBPoll() when EV_FRAME_RECEIVED was
 * posted.  We hand it the full frame and reset the buffer.
 */
BOOL xMBTCPPortGetRequest( UCHAR ** ppucMBTCPFrame, USHORT * usTCPLength )
{

	 // Pass full  received data
    *ppucMBTCPFrame =aucTCPBuf;
    // Remove MBAP (6 bytes)
    *usTCPLength    = usTCPBufPos;
 
//    usTCPBufPos         = 0;
//    usTCPFrameBytesLeft = MB_TCP_FUNC;
//    printf("Frame extracted: %d bytes starting at offset 6\r\n", *usTCPLength);
    return TRUE;
}
 
/* ------------------------------------------------------------------------ */
BOOL
xMBTCPPortSendResponse( const UCHAR * pucMBTCPFrame, USHORT usTCPLength )
{
	if( xClient == NULL )
	    return FALSE;

	err_t err;

	err = netconn_write( xClient,
	                     pucMBTCPFrame,
	                     usTCPLength,
	                     NETCONN_COPY );

	usTCPBufPos = 0;

	/* Optional but recommended */
	memset( aucTCPBuf, 0, sizeof( aucTCPBuf ) );

	return ( err == ERR_OK ) ? TRUE : FALSE;

}
 
/* ------------------------------------------------------------------------
 * Server task — accept-then-recv loop.  Spawn this task once after
 * tcpip_init() has completed.  It feeds bytes into aucTCPBuf and posts
 * EV_FRAME_RECEIVED whenever a complete MBAP frame has arrived.
 *
 * NB: this is a single-client implementation, like upstream LINUXTCP.
 */
void
vMBTCPPortTask( void *arg )
{
    ( void )arg;
    err_t err;
    struct netbuf *nb;
    void  *data;
    u16_t  len;
    USHORT usFullLen;

    for( ;; )
    {
        if( xListener == NULL ) {
        	vTaskDelay( pdMS_TO_TICKS( 100 ) );
        	continue;
        }
        printf("Waiting for client connection on port 502...\r\n");
        if( netconn_accept( xListener, &xClient ) != ERR_OK ){
        	continue;
        }
        memset(aucTCPBuf, 0, sizeof(aucTCPBuf));
        printf("✅ CLIENT CONNECTED!\r\n");
        usTCPBufPos         = 0;
        usTCPFrameBytesLeft = MB_TCP_FUNC;
 
        for( ;; )
        {
            err = netconn_recv( xClient, &nb );
            if( err != ERR_OK ){
            	printf("❌ Connection error or closed (err=%d)\r\n", err);
            	break;
            }
            do
            {
                netbuf_data( nb, &data, &len );
 
                /* drop oversized payloads — upstream does the same */
                if( ( usTCPBufPos + len ) > MB_TCP_BUF_SIZE )
                {
                    netbuf_delete( nb );
                    goto drop_client;
                }

                if( usTCPBufPos == 0 )
                {
                    memset( aucTCPBuf, 0, sizeof( aucTCPBuf ) );
                }

                memcpy( &aucTCPBuf[ usTCPBufPos ], data, len );
                usTCPBufPos += len;
 
                /* MBAP header complete? */
                if( usTCPBufPos >= MB_TCP_FUNC )
                {
                    usFullLen  = ( aucTCPBuf[ MB_TCP_LEN ] << 8 ) |
                                   aucTCPBuf[ MB_TCP_LEN + 1 ];
                    usFullLen += MB_TCP_UID;            /* incl. unit id */
 
                    if( usTCPBufPos >= usFullLen )
                    {
                        ( void )xMBPortEventPost( EV_FRAME_RECEIVED );
                        /* GetRequest() will reset usTCPBufPos */
                    }
                }
            } while( netbuf_next( nb ) >= 0 );
 
            netbuf_delete( nb );
        }
 
drop_client:
		printf("Closing client connection\r\n");
        if( xClient != NULL )
        {
            netconn_close( xClient );
            netconn_delete( xClient );
            xClient = NULL;
        }
    }
}
