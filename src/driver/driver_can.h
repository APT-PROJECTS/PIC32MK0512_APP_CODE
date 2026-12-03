#ifndef _DRIVER_CAN_H
#define _DRIVER_CAN_H

#include "definitions.h"

#define CAN_FRAME_DATA_SIZE     4U

void CANbus_Init(void);
void CANbus_Write(uint32_t addr, uint8_t * data, uint8_t len);
void CANbus_Read(void);

#endif