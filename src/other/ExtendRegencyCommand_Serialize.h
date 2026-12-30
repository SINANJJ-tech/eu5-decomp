#pragma once
#include "../common/abi.h"

struct CExtendRegencyCommand {
    char padding_00[0x20];
    int targetId; // +0x20 // GUESS: target identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(void* context); // GUESS: begins a record
extern "C" EU5_ABI void Serializer_WriteToken(void* context, int value); // GUESS: writes an integer token or value
extern "C" EU5_ABI void Serializer_WriteUInt32(void* context, int targetId); // GUESS: writes the target identifier

extern "C" EU5_ABI void ExtendRegencyCommand_Serialize(CExtendRegencyCommand* self, void* context); // GUESS: writes command data into the context
