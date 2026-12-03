#include "definitions.h"
#include "driver.h"
#include "middleware.h"

static int byteCount = 0;
static uint8_t* byteAddr;

void Send_Data_UART(uint8_t * stringAddr, int dataSize) {
    byteAddr = stringAddr;
    byteCount = dataSize;
}

void Recieve_Command_UART(void) {
    static uint8_t rxByte;
    static int cmdByteNum = 0;
    static int uTime = 0;
    //20 is the maximum command size (20 required for tune command)
    static uint8_t uartCmd[20] = {0U};

    //clear the command array
    if (cmdByteNum == 0) memset(&uartCmd[0], 0x00, 20);

    if (U1STAbits.URXDA) {
        Nop();
        rxByte = U1RXREG;
        Nop();

        if ((cmdByteNum < 20) & (cmdByteNum >= 0)) {
            switch (cmdByteNum) {
                case 0: //byte0 decides command type
                    switch (rxByte) {
                        case 0xFF: //Tuning Command
                            uartCmd[0] = rxByte;
                            cmdByteNum = cmdByteNum + 1;
                            break;

                        case 0x10: //Software Reset Command
                            uartCmd[0] = rxByte;
                            cmdByteNum = cmdByteNum + 1;
                            break;

                        case 0x20: //PICID Command
                            uartCmd[0] = rxByte;
                            cmdByteNum = cmdByteNum + 1;
                            break;

                        case 0x30: //Metadata Command
                            uartCmd[0] = rxByte;
                            cmdByteNum = cmdByteNum + 1;
                            break;

                        case 0x80: //Diagnostic Command
                            uartCmd[0] = rxByte;
                            cmdByteNum = cmdByteNum + 1;
                            break;

                        default:
                            //Unrecognized Command
                            cmdByteNum = 0;
                            break;
                    }
                    break;

                case 2:
                    uartCmd[cmdByteNum] = rxByte;
                    cmdByteNum = cmdByteNum + 1;

                    Nop();
                    if (uartCmd[0] == 0x10) {
                        if (uartCmd[2] == 0x1F) {
                            UART_Tuner_Software_Reset();
                            Nop();
                            Nop();
                        }
                        cmdByteNum = 0; //await next command
                    } else if (uartCmd[0] == 0x20) {
                        if (uartCmd[2] == 0x2F) {
                            UART_Tuner_Send_PIC_ID();
                            Nop();
                            Nop();
                        }
                        cmdByteNum = 0; //await next command
                    } else if (uartCmd[0] == 0x30) {
                        if (uartCmd[2] == 0x3F) {
                            UART_Tuner_Send_Metadata();
                            Nop();
                            Nop();
                        }
                        cmdByteNum = 0; //await next command
                    } else if (uartCmd[0] == 0x80) {
                        if (uartCmd[2] == 0x8F) {
                            Send_Diag_Data();
                            Nop();
                            Nop();
                        }
                        cmdByteNum = 0; //await next command
                    }

                    break;

                case 19: //byte 19 received = complete tuning command received
                    uartCmd[cmdByteNum] = rxByte;
                    UART_Tuner_Command(&uartCmd[0]); //call tuning module     
                    cmdByteNum = 0; //await next command

                    break;

                default: //keep on adding bytes to command
                    uartCmd[cmdByteNum] = rxByte;
                    cmdByteNum = cmdByteNum + 1;
                    break;
            }
        } else cmdByteNum = 0;
    }

    if (cmdByteNum > 0) {
        uTime++;
        //timeout for any command must send all command bytes within this time
        if (uTime > 400) {
            if (cmdByteNum >= 2) {
                UART_Tuner_Command(&uartCmd[0]);
            }
            cmdByteNum = 0;
            uTime = 0;
        }
    } else uTime = 0;
}

void Send_Byte_UART(void) {
    if (byteCount > 0) {
        if (!(U1STA & _U1STA_UTXBF_MASK)) {
            U1TXREG = *byteAddr;
            byteAddr = byteAddr + 1;
            byteCount = byteCount - 1;
        }
    }
}