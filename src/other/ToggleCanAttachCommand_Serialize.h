#pragma once
#include "../common/abi.h"

struct CToggleCanAttachCommand {
    char padding00[0x20];
    volatile int unitId; // +0x20 // GUESS: unit identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(void* context); // GUESS: begins writing a command entry
extern "C" EU5_ABI void Serializer_WriteToken(void* context, unsigned int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(void* context, int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void ToggleCanAttachCommand_Serialize(CToggleCanAttachCommand* self, void* context); // GUESS: saves the object
