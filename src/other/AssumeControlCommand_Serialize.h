#pragma once
#include "../common/abi.h"

struct SerializationContext; // GUESS: opaque serializer context

struct CAssumeControlCommand {
    char pad00[0x20];
    unsigned short locationId; // +0x20 // GUESS: location identifier, 0xFFFF when unset
    char pad22[2];
    int countryId; // +0x24 // GUESS: country identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(SerializationContext* context); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializationContext* context, unsigned int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializationContext* context, int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void AssumeControlCommand_Serialize(CAssumeControlCommand* self, SerializationContext* context); // GUESS: saves the object
