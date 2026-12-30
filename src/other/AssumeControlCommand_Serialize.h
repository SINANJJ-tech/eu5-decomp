#pragma once
#include "../common/abi.h"

struct SerializationContext; // GUESS: opaque serializer context

struct CAssumeControlCommand {
    char pad00[0x20];
    unsigned short targetShortId; // +0x20 GUESS: optional 16-bit target identifier
    char pad22[2];
    int targetId; // +0x24 GUESS: optional 32-bit target identifier
};

extern "C" EU5_ABI void Serializer_BeginField(SerializationContext* context); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializationContext* context, unsigned int token); // GUESS: writes a format token or key identifier
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializationContext* context, int value); // GUESS: writes a 32-bit signed integer

extern "C" EU5_ABI void AssumeControlCommand_Serialize(CAssumeControlCommand* self, SerializationContext* context); // GUESS: serializes set command identifiers to writer context
