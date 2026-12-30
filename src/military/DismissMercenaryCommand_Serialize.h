#pragma once
#include "../common/abi.h"

struct SerializationContext; // GUESS: command serialization context

struct CDismissMercenaryCommand {
    char pad0[0x20]; // +0x00
    int countryId; // +0x20 // GUESS: country identifier, -1 when unset
    int mercenaryId; // +0x24 // GUESS: mercenary identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(SerializationContext* context); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializationContext* context, int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializationContext* context, int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void DismissMercenaryCommand_Serialize(CDismissMercenaryCommand* self, SerializationContext* context); // GUESS: saves the object
