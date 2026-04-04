#include "AX12A.h"

void createPacket(
        uint8_t packet[], 
        uint8_t packetID, 
        ax12a_instruction instruction, 
        uint8_t params[], 
        uint8_t paramNum
    ){

    uint8_t length = paramNum + 2;
    uint32_t paramSum = 0; // Michał -> szerszy typ, żeby uniknąć przepełnienia

    packet[0] = 0xFF; // nagłówki pakietu
    packet[1] = 0xFF;
    packet[2] = packetID;
    packet[3] = length;
    packet[4] = instruction;
    
    if (paramNum > 0 && params != NULL)
    {
        for(uint8_t n = 0; n < paramNum; n++)
        {
            packet[5 + n] = params[n];
            paramSum += params[n];
        }
    }
    uint32_t totalSum = packetID + length + instruction + paramSum;
    packet[5 + paramNum] = (uint8_t)(~totalSum & 0xFF);
    // Michał -> negacja sumy i maska, do upewnienia się, 
    // czy wynik jest poprawnie ograniczony do 8 bitów.
}