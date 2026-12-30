#pragma once
#include "../common/abi.h"

struct CAssaultCommand
{
    char pad00[0x08];
    unsigned short targetIndex; // +0x08 // GUESS: index into the global entity table
};

struct EntityTable // GUESS: global table holding indexed entity pointers
{
    char pad00[0x150];
    void** entries; // +0x150 // GUESS: array of entity pointers
    char pad158[0x04];
    int count;      // +0x15C // GUESS: upper bound on valid table indices
};

struct AssaultTarget // GUESS: entity referenced by the assault command
{
    char pad00[0x1338];
    unsigned int targetId; // +0x1338 // GUESS: identifier extracted from the entity
};

struct TargetLookupKey // GUESS: wrapper passed by pointer to the handle lookup helper
{
    unsigned int value; // +0x00 // GUESS: target identifier value
};

extern "C" EntityTable* gLocationRegistry; // GUESS: global pointer to the indexed entity table
extern "C" AssaultTarget* gDefaultLocation; // GUESS: fallback target entity pointer

extern "C" unsigned long long EU5_ABI LookupTargetHandle(TargetLookupKey* key, AssaultTarget** fallbackSlot); // GUESS: resolves a handle from the target key
extern "C" unsigned long long EU5_ABI FinalizeTargetQuery(unsigned long long handle, bool flag); // GUESS: processes the resolved handle with a boolean flag

extern "C" unsigned long long EU5_ABI AssaultCommand_ResolveTarget(CAssaultCommand* self); // GUESS: resolves the command's target entity handle
