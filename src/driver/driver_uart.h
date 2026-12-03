#ifndef DRIVER_UART_H
#define	DRIVER_UART_H

#include "definitions.h"

// send bytes one by one till no. of bytes is zero
void Send_Byte_UART(void);
//receive bytes and create command      
void Recieve_Command_UART(void);
//start address of data to be sent, no. of bytes
void Send_Data_UART(uint8_t * stringAddr, int dataSize);

#endif