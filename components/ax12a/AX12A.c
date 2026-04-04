#include "AX12A.h"

void createPacket(
        uint8_t packet[], 
        uint8_t packetID, 
        ax12a_instruction instruction, 
        uint8_t params[], 
        uint8_t paramNum
    ){
    uint8_t length = paramNum + 2;
    uint8_t paramSum = 0;

    packet[0] = packet[1] = 0xFF; //Headers
    packet[2] = packetID;
    packet[3] = length; // Byte size of the Instruction, Parameter and Checksum field
    packet[4] = instruction;

    for(uint8_t n = 5; n < paramNum + 5; n++){
        packet[n] = params[n-5];
    }

    for(uint8_t n = 0; n < paramNum; n++){
        paramSum += params[n];
    }

    packet[5+paramNum] = ~(packetID + length + instruction + paramSum);
}