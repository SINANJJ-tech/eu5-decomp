#pragma once
#include "../common/abi.h"

struct CommandWriter; // GUESS: opaque serializer context

struct CToggleAutoReturnHomeAtWarCommand
{
    void* vtable; // +0x00 // GUESS: virtual function table pointer
    unsigned char padding0[0x18];
    int targetId; // +0x20 // GUESS: target unit identifier
};

extern "C" EU5_ABI void Serializer_BeginField(CommandWriter* writer); // GUESS: begins a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(CommandWriter* writer, unsigned int token); // GUESS: writes a token or key
extern "C" EU5_ABI void Serializer_WriteUInt32(CommandWriter* writer, int value); // GUESS: writes a signed 32-bit integer

extern "C" EU5_ABI void ToggleAutoReturnHomeAtWarCommand_Serialize(CToggleAutoReturnHomeAtWarCommand* command, CommandWriter* writer); // GUESS: serializes toggle auto return home command
