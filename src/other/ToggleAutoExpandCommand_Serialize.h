#pragma once
#include "../common/abi.h"

struct CToggleAutoExpandCommand {
    char pad00[0x20];
    int* entryIds; // +0x20 GUESS: array of integer identifiers
    char pad28[0x04];
    int entryCount; // +0x2C GUESS: number of identifiers in array
};

struct SerializationContext { // GUESS: serializer state holding nesting depth
    char pad00[0x18];
    int nestingDepth; // +0x18 GUESS: current block nesting depth
};

extern "C" EU5_ABI void Serializer_BeginField(SerializationContext* context); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializationContext* context, int token); // GUESS: writes a format token or key identifier
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializationContext* context, int value); // GUESS: writes a 32-bit signed integer

extern "C" EU5_ABI void ToggleAutoExpandCommand_Serialize(CToggleAutoExpandCommand* self, SerializationContext* context); // GUESS: serializes non-empty entry list as a block
