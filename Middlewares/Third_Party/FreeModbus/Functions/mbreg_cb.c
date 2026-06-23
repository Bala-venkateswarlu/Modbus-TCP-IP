#include "mb.h"
#include "mbport.h"
#include <string.h>
#include "main.h"
 
#define REG_INPUT_START   100
#define REG_INPUT_NREGS     4

#define COIL_START 1
#define COIL_NCOILS 1

#define DISC_START 1
#define DISC_NDISCS 1

#define REG_HOLDING_START   1
#define REG_HOLDING_NREGS   10

static USHORT usRegHoldingBuf[REG_HOLDING_NREGS] = {
    100, 200, 300, 400, 500,
    600, 700, 800, 900, 1000
};

static UCHAR ucCoilBuf[1] = {0};  // 1 coil

static USHORT usRegInputBuf[ REG_INPUT_NREGS ] = { 0x1212, 0x3434, 0x5656, 0x7878 };
 
eMBErrorCode
eMBRegInputCB( UCHAR * pucRegBuffer, USHORT usAddress, USHORT usNRegs )
{
    if( ( usAddress >= REG_INPUT_START )
        && ( ( usAddress + usNRegs ) <= ( REG_INPUT_START + REG_INPUT_NREGS ) ) )
    {
        int idx = usAddress - REG_INPUT_START;
        while( usNRegs > 0 )
        {
            *pucRegBuffer++ = ( UCHAR )( usRegInputBuf[ idx ] >> 8 );
            *pucRegBuffer++ = ( UCHAR )( usRegInputBuf[ idx ] & 0xFF );
            idx++; usNRegs--;
        }
        return MB_ENOERR;
    }
    return MB_ENOREG;
}

eMBErrorCode
eMBRegHoldingCB(UCHAR *pucRegBuffer,
                USHORT usAddress,
                USHORT usNRegs,
                eMBRegisterMode eMode)
{
    if ((usAddress >= REG_HOLDING_START) &&
        ((usAddress + usNRegs) <= (REG_HOLDING_START + REG_HOLDING_NREGS)))
    {
        USHORT index = usAddress - REG_HOLDING_START;

        if (eMode == MB_REG_READ)
        {
            while (usNRegs > 0)
            {
                *pucRegBuffer++ = (UCHAR)(usRegHoldingBuf[index] >> 8);
                *pucRegBuffer++ = (UCHAR)(usRegHoldingBuf[index] & 0xFF);

                index++;
                usNRegs--;
            }
        }
        else if (eMode == MB_REG_WRITE)
        {
            while (usNRegs > 0)
            {
                usRegHoldingBuf[index] = (*pucRegBuffer << 8);
                pucRegBuffer++;
                usRegHoldingBuf[index] |= *pucRegBuffer;
                pucRegBuffer++;

                index++;
                usNRegs--;
            }
        }
        return MB_ENOERR;
    }
    return MB_ENOREG;
}

eMBErrorCode eMBRegCoilsCB(UCHAR * pucRegBuffer,
                           USHORT usAddress,
                           USHORT usNCoils,
                           eMBRegisterMode eMode)
{
    if ((usAddress >= COIL_START) &&
        (usAddress + usNCoils <= COIL_START + COIL_NCOILS))
    {

        if (eMode == MB_REG_READ)
        {
        	if (HAL_GPIO_ReadPin(LD3_GPIO_Port, LD3_Pin) == GPIO_PIN_SET){
//            *pucRegBuffer = ucCoilBuf[0];
        		*pucRegBuffer = 0x01;
        	}
        	else
        	{
        		 *pucRegBuffer = 0x00;
        	}
        }
        else
        {
        	UCHAR index = usAddress - COIL_START;
        	ucCoilBuf[index] = *pucRegBuffer;

            if (*pucRegBuffer != 0)
            	HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_SET);
            else
				HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_RESET);
			printf("  → Write Coil %d = %d ✅\r\n", usAddress, *pucRegBuffer);
        }
        return MB_ENOERR;
    }
    return MB_ENOREG;
}

eMBErrorCode eMBRegDiscreteCB(UCHAR * pucRegBuffer,
                              USHORT usAddress,
                              USHORT usNDiscrete)
{
    if ((usAddress >= DISC_START) &&
        (usAddress + usNDiscrete <= DISC_START + DISC_NDISCS))
    {
        // Read button
        uint8_t button = HAL_GPIO_ReadPin(USER_BTN_Port, BTN_PIN);

        if (button == GPIO_PIN_RESET)
            *pucRegBuffer = 0x01;
        else
            *pucRegBuffer = 0x00;
        return MB_ENOERR;
    }
    return MB_ENOREG;
}
