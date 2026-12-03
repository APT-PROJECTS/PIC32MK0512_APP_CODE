#include "definitions.h"
#include "driver.h"
#include "middleware.h"

static uint8_t diagData[26] = {0x80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x8F};

static uint8_t c1Data[8] = {0U};
static uint8_t c2Data[8] = {0U};
static uint8_t c3Data[8] = {0U};
static uint8_t c4Data[8] = {0U};
static uint8_t c5Data[8] = {0U};
static uint8_t c6Data[8] = {0U};

void Fill_Diag_Data(int dataState, float fdVdc, float fdIdc,
        float fdRpm, float fdId, float fdTesc, float fdTmot) {
    float tempF;

    tempF = fdVdc;
    __builtin_memcpy((uint8_t *) (diagData + 1), &tempF, 4);

    tempF = fdIdc;
    __builtin_memcpy((uint8_t *) (diagData + 5), &tempF, 4);

    tempF = fdRpm;
    __builtin_memcpy((uint8_t *) (diagData + 9), &tempF, 4);

    tempF = fdId;
    __builtin_memcpy((uint8_t *) (diagData + 13), &tempF, 4);

    tempF = fdTesc;
    __builtin_memcpy((uint8_t *) (diagData + 17), &tempF, 4);

    tempF = fdTmot;
    __builtin_memcpy((uint8_t *) (diagData + 21), &tempF, 4);
}

void Send_Diag_Data(void) {
    Send_Data_UART(diagData, 26);
}

void Fill_TU_Data1(float V0, float V1, float V2,
        float V3, float V4, float V5) {
    __builtin_memcpy((uint32_t *) (c1Data + 0), (uint32_t *) & V0, 4);
    __builtin_memcpy((uint32_t *) (c1Data + 4), (uint32_t *) & V1, 4);

    __builtin_memcpy((uint32_t *) (c2Data + 0), (uint32_t *) & V2, 4);
    __builtin_memcpy((uint32_t *) (c2Data + 4), (uint32_t *) & V3, 4);

    __builtin_memcpy((uint32_t *) (c3Data + 0), (uint32_t *) & V4, 4);
    __builtin_memcpy((uint32_t *) (c3Data + 4), (uint32_t *) & V5, 4);
}

void Fill_TU_Data2(float V6, float V7, float V8,
        float V9, float V10, float V11) {
    __builtin_memcpy((uint32_t *) (c4Data + 0), (uint32_t *) & V6, 4);
    __builtin_memcpy((uint32_t *) (c4Data + 4), (uint32_t *) & V7, 4);

    __builtin_memcpy((uint32_t *) (c5Data + 0), (uint32_t *) & V8, 4);
    __builtin_memcpy((uint32_t *) (c5Data + 4), (uint32_t *) & V9, 4);

    __builtin_memcpy((uint32_t *) (c6Data + 0), (uint32_t *) & V10, 4);
    __builtin_memcpy((uint32_t *) (c6Data + 4), (uint32_t *) & V11, 4);
}

void C0_Send_TU_Data_CAN(void) {
    CANbus_Write(0xC1, c1Data, 8);
    CANbus_Write(0xC2, c2Data, 8);
    CANbus_Write(0xC3, c3Data, 8);
    CANbus_Write(0xC4, c4Data, 8);
    CANbus_Write(0xC5, c5Data, 8);
    CANbus_Write(0xC6, c6Data, 8);
}