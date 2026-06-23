BOOL xMBTCPPortInit       ( USHORT usTCPPort );
void vMBTCPPortClose      ( void );
void vMBTCPPortDisable    ( void );
BOOL xMBTCPPortGetRequest ( UCHAR **ppucMBTCPFrame, USHORT *usTCPLength );
BOOL xMBTCPPortSendResponse( const UCHAR *pucMBTCPFrame, USHORT usTCPLength );
