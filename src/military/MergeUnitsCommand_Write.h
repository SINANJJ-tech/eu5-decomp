#pragma once
#include "../common/abi.h"

struct MergeContext { // GUESS: context receiving serialized merge command data
    char unknown_00[0x18];
    int batchDepth; // +0x18 // GUESS: nesting counter for grouped entries
};

struct CMergeUnitsCommand {
    char unknown_00[0x20];
    int unitId; // +0x20 // GUESS: unit identifier, -1 when unset
    char pad24[4];
    int* unitIds; // +0x28 // GUESS: array of 32-bit unit identifiers
    char pad30[4];
    int unitCount; // +0x34 // GUESS: number of unit identifiers in the array
};

static_assert(__builtin_offsetof(CMergeUnitsCommand, unitId) == 0x20);
static_assert(__builtin_offsetof(CMergeUnitsCommand, unitIds) == 0x28);
static_assert(__builtin_offsetof(CMergeUnitsCommand, unitCount) == 0x34);
static_assert(__builtin_offsetof(MergeContext, batchDepth) == 0x18);

extern "C" void EU5_ABI Serializer_BeginField(MergeContext* context); // GUESS: prepares context for a new entry
extern "C" void EU5_ABI Serializer_WriteToken(MergeContext* context, int token); // GUESS: writes a token
extern "C" void EU5_ABI Serializer_WriteUInt32(MergeContext* context, int value); // GUESS: writes a 32-bit value

extern "C" void EU5_ABI MergeUnitsCommand_Write(CMergeUnitsCommand* command, MergeContext* context); // GUESS: saves the object
