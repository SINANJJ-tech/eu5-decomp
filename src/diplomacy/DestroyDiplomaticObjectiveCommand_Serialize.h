#pragma once
#include "../common/abi.h"

struct CDestroyDiplomaticObjectiveCommand {
    char pad00[0x20];
    int objectiveId; // +0x20 GUESS: diplomatic objective identifier
    char pad24[4];
    void* identity; // +0x28 // GUESS: identity value
    unsigned char hasIdentity; // +0x30 // GUESS: 1 when identity is set
};

extern "C" EU5_ABI unsigned long long Serializer_BeginField(void* writer); // GUESS: starts a serialized entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(void* writer, unsigned int token); // GUESS: writes a token
extern "C" EU5_ABI unsigned long long Serializer_WriteUInt32(void* writer, int value); // GUESS: writes a 32-bit value
extern "C" EU5_ABI unsigned long long Writer_WritePointer(void* writer, void* value); // GUESS: writes a pointer-backed value

extern "C" EU5_ABI unsigned long long DestroyDiplomaticObjectiveCommand_Serialize(CDestroyDiplomaticObjectiveCommand* self, void* writer); // GUESS: saves the object
