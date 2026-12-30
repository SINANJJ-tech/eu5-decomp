#pragma once
#include "../common/abi.h"

struct CommandContext; // GUESS: command serialization context

struct CToggleAutoGarrisonRefillCommand {
    char padding_00[0x20];
    int unitId; // +0x20 // GUESS: unit identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(CommandContext* context); // GUESS: begins a record in the context
extern "C" EU5_ABI void Serializer_WriteToken(CommandContext* context, int value); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(CommandContext* context, int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void ToggleAutoGarrisonRefillCommand_Serialize(CToggleAutoGarrisonRefillCommand* self, CommandContext* context); // GUESS: saves the object
