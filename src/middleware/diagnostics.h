#ifndef DIAGNOSTICS_H
#define	DIAGNOSTICS_H

#include "definitions.h"

void Fill_Diag_Data(int dataState, float fdVdc, float fdIdc,
        float fdRpm, float fdId, float fdTesc, float fdTmot);
void Send_Diag_Data(void);
void Fill_TU_Data1(float V0, float V1, float V2,
        float V3, float V4, float V5);
void Fill_TU_Data2(float V6, float V7, float V8,
        float V9, float V10, float V11);
void C0_Send_TU_Data_CAN(void);

#endif