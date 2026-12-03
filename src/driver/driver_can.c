#include "definitions.h"
#include "driver.h"
#include "middleware.h"

#define CANSTB_PIN LATCbits.LATC15

void CANbus_Init(void) {
    CANSTB_PIN = 0; //Enable CABbus transreciever
}

void CANbus_Write(uint32_t addr, uint8_t * data, uint8_t len) {
    bool stat = 0;
    stat = CAN1_MessageTransmit(addr, len, data, 1, 0, 0);
    stat = stat;
}

void CANbus_Read(void) {
    uint8_t rxBuf[8];
    bool stat = 0;
    uint8_t len = 0;
    uint32_t id = 0;
    uint32_t timestamp = 0;
    CANFD_MSG_RX_ATTRIBUTE atri = 0;

    stat = CAN1_MessageReceive(&id, &len, &rxBuf[0], &timestamp, 2, &atri);

    if (stat) {
        stat = 0;

        switch (id) {

            case 0xC0:
            {
                C0_Send_TU_Data_CAN();
                break;
            }

            case TUNER_CAN_ID_SOFTWARE:
            {
                CAN_Tuner_Handler(id, rxBuf);
                break;
            }

            case BOOT_CAN_ID_HOST:
            {
                Run_Boot_Handler(id, rxBuf);
                break;
            }

            default:
                break;
        }
    }
    Nop();
}