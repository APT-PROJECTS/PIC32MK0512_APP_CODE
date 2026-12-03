#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "definitions.h"
#include "driver.h"
#include "middleware.h"
#include "software.h"

int main(void) {
    SYS_Initialize(NULL);

    GREEN_LED_Set();
    
    Flash_EEPROM_Init();

    __builtin_memset(eepromBuffer, 0, sizeof (eepromBuffer));
    Flash_EEPROM_Read_Page(eepromBuffer, sizeof (eepromBuffer));
    
    Metadata_Init();
    Tuner_Init();

    TMR2_Start();

    while (1) {

    }
}