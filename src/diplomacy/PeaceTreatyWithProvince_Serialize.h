#pragma once
#include "../common/abi.h"

struct CPeaceTreatyWithProvince {
    unsigned char pad00[0x40];  // +0x00
    int overrideActualTakerId;              // +0x40 // GUESS: overriding taker identifier, -1 when unset
    unsigned char stateFlags;   // +0x44 // GUESS: treaty state flag byte
    unsigned char pad45[3];     // +0x45
    int provinceId;             // +0x48 // GUESS: target province identifier
};

extern "C" EU5_ABI void Serializer_BeginField(void* context); // GUESS: begins a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(void* context, unsigned int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(void* context, unsigned int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void PeaceTreatyWithProvince_Serialize(CPeaceTreatyWithProvince* self, void* context); // GUESS: saves the object
