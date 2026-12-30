#pragma once
#include "../common/abi.h"

using Byte = unsigned char;

static_assert(sizeof(Byte) == 1);
static_assert(sizeof(unsigned short) == 2);
static_assert(sizeof(int) == 4);
static_assert(sizeof(void*) == 8);

struct IndexedObject; // GUESS: entry stored in the global lookup table

struct UnitRef { // GUESS: handle referencing a target unit
    Byte unknown_00[8];
};

struct JoinToUnitObjective {
    Byte unknown_00[0x10];
    UnitRef targetUnitRef; // +0x10 GUESS: reference to target unit
};

static_assert(__builtin_offsetof(JoinToUnitObjective, targetUnitRef) == 0x10);

struct ResolvedUnit { // GUESS: resolved unit holding a table index
    Byte unknown_00[0x9b0];
    unsigned short entryId; // +0x9b0 GUESS: 1-based lookup table index
};

static_assert(__builtin_offsetof(ResolvedUnit, entryId) == 0x9b0);

struct LookupTable { // GUESS: global table of indexed objects
    Byte unknown_00[0x150];
    IndexedObject** entries; // +0x150 GUESS: pointer to entry array
    Byte unknown_158[0x4];
    int entryCount; // +0x15c GUESS: number of entries in table
};

static_assert(__builtin_offsetof(LookupTable, entries) == 0x150);
static_assert(__builtin_offsetof(LookupTable, entryCount) == 0x15c);

extern "C" ResolvedUnit* EU5_ABI Unit_ResolveById(UnitRef* targetRef); // GUESS: resolves a unit reference to a unit object
extern "C" LookupTable* gLocationRegistry; // GUESS: global lookup table pointer
extern "C" IndexedObject* gDefaultLocation; // GUESS: fallback object when lookup fails

extern "C" EU5_ABI IndexedObject* JoinToUnitObjective_GetTarget(JoinToUnitObjective* self); // GUESS: resolves the objective's target table entry
