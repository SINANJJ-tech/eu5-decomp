#pragma once
#include "../common/abi.h"

struct SerializationContext; // GUESS: command serialization context

struct CDismissMercenaryCommand {
    char pad0[0x20]; // +0x00
    int primaryMercenaryId; // +0x20 GUESS: first mercenary identifier
    int secondaryMercenaryId; // +0x24 GUESS: second mercenary identifier
};

extern "C" EU5_ABI void Serializer_BeginField(SerializationContext* context); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializationContext* context, int token); // GUESS: writes a token or marker
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializationContext* context, int value); // GUESS: writes an integer value

extern "C" EU5_ABI void DismissMercenaryCommand_Serialize(CDismissMercenaryCommand* self, SerializationContext* context); // GUESS: serializes mercenary identifiers to context
