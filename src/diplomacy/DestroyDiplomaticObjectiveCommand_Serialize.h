#pragma once
#include "../common/abi.h"

struct CDestroyDiplomaticObjectiveCommand {
    char pad00[0x20];
    int objectiveId; // +0x20 GUESS: diplomatic objective identifier
    char pad24[4];
    void* targetData; // +0x28 GUESS: optional target payload pointer
    unsigned char hasTargetData; // +0x30 GUESS: flag indicating target payload is present
};

extern "C" EU5_ABI unsigned long long Serializer_BeginField(void* writer); // GUESS: starts a serialized entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(void* writer, unsigned int token); // GUESS: writes a format token or key identifier
extern "C" EU5_ABI unsigned long long Serializer_WriteUInt32(void* writer, int value); // GUESS: writes a 32-bit signed integer
extern "C" EU5_ABI unsigned long long Writer_WritePointer(void* writer, void* value); // GUESS: writes a pointer-backed value

extern "C" EU5_ABI unsigned long long DestroyDiplomaticObjectiveCommand_Serialize(CDestroyDiplomaticObjectiveCommand* self, void* writer); // GUESS: serializes command fields to writer context
