#pragma once
#include "../common/abi.h"

struct CommandWriter; // GUESS: opaque serializer context

struct CToggleAutoReturnHomeAtWarCommand
{
    void* vtable; // +0x00 // GUESS: virtual function table pointer
    unsigned char padding0[0x18];
    int unitId; // +0x20 // GUESS: unit identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(CommandWriter* writer); // GUESS: begins a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(CommandWriter* writer, unsigned int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(CommandWriter* writer, int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void ToggleAutoReturnHomeAtWarCommand_Serialize(CToggleAutoReturnHomeAtWarCommand* command, CommandWriter* writer); // GUESS: saves the object
