#pragma once
#include "../common/abi.h"

struct CommandContext; // GUESS: command serialization context

struct CToggleAutoGarrisonRefillCommand {
    char padding_00[0x20];
    int autoGarrisonRefill; // +0x20 // GUESS: target identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(CommandContext* context); // GUESS: begins a record in the context
extern "C" EU5_ABI void Serializer_WriteToken(CommandContext* context, int value); // GUESS: writes an integer token or value
extern "C" EU5_ABI void Serializer_WriteUInt32(CommandContext* context, int value); // GUESS: writes the target identifier

extern "C" EU5_ABI void ToggleAutoGarrisonRefillCommand_Serialize(CToggleAutoGarrisonRefillCommand* self, CommandContext* context); // GUESS: writes command data into the context
