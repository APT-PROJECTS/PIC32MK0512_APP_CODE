#include "definitions.h"
#include "driver.h"
#include "middleware.h"
#include "software.h"

//--------------------------------------------------
// STATIC STATE VARIABLE
//--------------------------------------------------
static STATE_ENGINE_STATES currentState = STATE_INIT;

//--------------------------------------------------
// STATE ENGINE TASKS
//--------------------------------------------------

void State_Engine_Tasks(void) {
    static int ctr = 0, v2 = 0;
    static float v1 = 0.0;

    switch (currentState) {
        case STATE_INIT:
        {
            currentState = STATE_RUN;
            break;
        }

        case STATE_RUN:
        {
            Recieve_Command_UART();
            Send_Byte_UART();
            CANbus_Read();
            CAN_Tuner_Send_Status();

            ctr++;
            if (ctr >= 10000) {
                UART_Tuner_Send_Zero_Angle(v1, 0.0, 0.0, v2);
                CAN_Tuner_Send_Zero_Angle(v1, 0.0, 0.0, v2);
                ctr = 0;
                v1 = (v1 < 360.0) ? (v1 + 12.0) : 0.0;
                v2 = (v2 == 0) ? 1 : 0;
            }
            break;
        }

        default:
            break;
    }
}