#ifndef AX12A_H
#define AX12A_H

#include <stdint.h>
#include <stddef.h>

/*
#include <stdio.h>
#include "freertos/FreeRTOS.h"

Michał -> Po co nam w AX12A.h freertos? 
To jest tylko nagłówek, nie powinno się tu umieszczać kodu specyficznego dla FreeRTOS.
*/

typedef enum {
    // adresy EEPROM
    MODEL_NUMBER        = 0x00,
    FIRMWARE_VERSION    = 0x02,
    ID                  = 0x03,
    BAUD_RATE           = 0x04,
    RETURN_DELAY_TIME   = 0x05,
    CW_ANGLE_LIMIT      = 0x06,
    CCW_ANGLE_LIMIT     = 0x08,
    TEMPERATURE_LIMIT   = 0x0B,
    MIN_VOLTAGE_LIMIT   = 0x0C,
    MAX_VOLTAGE_LIMIT   = 0x0D,
    MAX_TORQUE          = 0x0E,
    STATUS_RETURN_LEVEL = 0x10,
    ALARM_LED           = 0x11,
    SHUTDOWN            = 0x12
} ax12a_eeprom_addr;

typedef enum {
    // adresy RAM
    TORQUE_ENABLE           = 0x18,
    LED_STATUS              = 0x19,
    CW_COMPLIANCE_MARGIN    = 0x1A,
    CCW_COMPLIANCE_MARGIN   = 0x1B,
    CW_COMPLIANCE_SLOPE     = 0x1C,
    CCW_COMPLIANCE_SLOPE    = 0x1D,
    GOAL_POSITION           = 0x1E,
    MOVING_SPEED            = 0x20,
    TORQUE_LIMIT            = 0x22,
    PRESENT_POSITION        = 0x24,
    PRESENT_SPEED           = 0x26,
    PRESENT_LOAD            = 0x28,
    PRESENT_VOLTAGE         = 0x2A,
    PRESENT_TEMPERATURE     = 0x2B,
    REGISTERED              = 0x2C,
    MOVING                  = 0x2E,
    LOCK                    = 0x2F,
    PUNCH                   = 0x30
} ax12a_ram_addr;

typedef enum {
    // instrukcje
    PING          = 0x01,
    READ          = 0x02,
    WRITE         = 0x03,
    REG_WRITE     = 0x04,
    ACTION        = 0x05,
    FACTORY_RESET = 0x06,
    REBOOT        = 0x08,
    SYNC_WRITE    = 0x83,
    BULK_READ     = 0x92
} ax12a_instruction;

void createPacket(uint8_t packet[], 
                uint8_t packetID, 
                ax12a_instruction instruction, 
                uint8_t params[],
                uint8_t paramNum);
// Deklaracja funkcji budowania pakietu

#endif /* AX12A_H */