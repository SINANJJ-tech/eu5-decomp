#pragma once
#include "../common/abi.h"

struct SerializeStream; // GUESS: command serialization stream

struct CRefreshDiplomaticObjectiveCommand {
    unsigned char pad00[0x20];
    unsigned int objectiveId; // +0x20 // GUESS: diplomatic objective identifier
    unsigned char pad24[4];
    unsigned long long targetId; // +0x28 // GUESS: target identifier
};

extern "C" EU5_ABI void Serializer_BeginField(SerializeStream* stream); // GUESS: starts a serialized field entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializeStream* stream, unsigned int token); // GUESS: writes a token or delimiter to the stream
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializeStream* stream, unsigned int value); // GUESS: writes a 32-bit unsigned integer value
extern "C" EU5_ABI void Writer_WritePointer(SerializeStream* stream, unsigned long long value); // GUESS: writes a 64-bit unsigned integer value

extern "C" EU5_ABI void RefreshDiplomaticObjectiveCommand_Serialize(CRefreshDiplomaticObjectiveCommand* self, SerializeStream* stream); // GUESS: serializes refresh diplomatic objective command fields
