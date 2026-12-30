#pragma once
#include "../common/abi.h"

struct CToggleCanAttachCommand {
    char padding00[0x20];
    volatile int targetId; // +0x20, GUESS: target identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(void* context); // GUESS: begins writing a command entry
extern "C" EU5_ABI void Serializer_WriteToken(void* context, unsigned int token); // GUESS: writes a token or delimiter
extern "C" EU5_ABI void Serializer_WriteUInt32(void* context, int value); // GUESS: writes an identifier value

extern "C" EU5_ABI void ToggleCanAttachCommand_Serialize(CToggleCanAttachCommand* self, void* context); // GUESS: serializes the toggle can-attach command
