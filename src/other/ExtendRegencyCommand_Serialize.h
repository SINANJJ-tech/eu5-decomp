#pragma once
#include "../common/abi.h"

struct CExtendRegencyCommand {
    char padding_00[0x20];
    int countryId; // +0x20 // GUESS: country identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(void* context); // GUESS: begins a record
extern "C" EU5_ABI void Serializer_WriteToken(void* context, int value); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(void* context, int countryId); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void ExtendRegencyCommand_Serialize(CExtendRegencyCommand* self, void* context); // GUESS: saves the object
