#pragma once
#include "../common/abi.h"

struct CToggleAutoExpandCommand {
    char pad00[0x20];
    int* buildingIds; // +0x20 // GUESS: array of building identifiers
    char pad28[0x04];
    int buildingCount; // +0x2C // GUESS: number of building identifiers
};

struct SerializationContext { // GUESS: serializer state holding nesting depth
    char pad00[0x18];
    int nestingDepth; // +0x18 GUESS: current block nesting depth
};

extern "C" EU5_ABI void Serializer_BeginField(SerializationContext* context); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializationContext* context, int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializationContext* context, int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void ToggleAutoExpandCommand_Serialize(CToggleAutoExpandCommand* self, SerializationContext* context); // GUESS: saves the object
