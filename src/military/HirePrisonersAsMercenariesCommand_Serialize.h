#pragma once
#include "../common/abi.h"

struct CHirePrisonersAsMercenariesCommand {
    unsigned char padding00[0x20];
    int targetId; // +0x20, GUESS: target identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(void* context, void* contextCopy); // GUESS: begins writing a command entry
extern "C" EU5_ABI void Serializer_WriteToken(void* context, unsigned int token); // GUESS: writes a token or delimiter
extern "C" EU5_ABI void Serializer_WriteUInt32(void* context, int value); // GUESS: writes an identifier value

extern "C" EU5_ABI void HirePrisonersAsMercenariesCommand_Serialize(CHirePrisonersAsMercenariesCommand* self, void* context); // GUESS: serializes the hire prisoners as mercenaries command
