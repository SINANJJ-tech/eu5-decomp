#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(unsigned short) == 2);
static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(int) == 4);
static_assert(sizeof(unsigned long long) == 8);
static_assert(sizeof(void*) == 8);

struct MercenaryHirePayload { // GUESS: opaque mercenary hire parameters
    unsigned char unknown_00[0xC0]; // +0x00
};
static_assert(sizeof(MercenaryHirePayload) == 0xC0);

struct IndexedEntryTable { // GUESS: global table of indexed entry pointers
    unsigned char pad000[0x150];
    void* const* entries; // +0x150 GUESS: array of entry pointers
    unsigned char pad158[0x04];
    int entryCount; // +0x15C GUESS: upper bound on valid table index
};
static_assert(__builtin_offsetof(IndexedEntryTable, entries) == 0x150);
static_assert(__builtin_offsetof(IndexedEntryTable, entryCount) == 0x15C);
static_assert(sizeof(IndexedEntryTable) == 0x160);

struct CHireMercenaryFromLeaderCommand {
    void* const* vtable; // +0x00 GUESS: virtual table pointer
    unsigned int primaryHandle; // +0x08 GUESS: primary object handle
    unsigned int leaderHandle; // +0x0C GUESS: leader object handle
    MercenaryHirePayload payload; // +0x10 GUESS: hire payload passed by address
    unsigned short tableIndex; // +0xD0 GUESS: 1-based index into global entry table
    unsigned char padD2[2];
    unsigned int hireParam; // +0xD4 GUESS: 32-bit hire parameter
};
static_assert(__builtin_offsetof(CHireMercenaryFromLeaderCommand, vtable) == 0x00);
static_assert(__builtin_offsetof(CHireMercenaryFromLeaderCommand, primaryHandle) == 0x08);
static_assert(__builtin_offsetof(CHireMercenaryFromLeaderCommand, leaderHandle) == 0x0C);
static_assert(__builtin_offsetof(CHireMercenaryFromLeaderCommand, payload) == 0x10);
static_assert(__builtin_offsetof(CHireMercenaryFromLeaderCommand, tableIndex) == 0xD0);
static_assert(__builtin_offsetof(CHireMercenaryFromLeaderCommand, hireParam) == 0xD4);
static_assert(sizeof(CHireMercenaryFromLeaderCommand) == 0xD8);

extern "C" const IndexedEntryTable* const gLocationRegistry; // GUESS: global indexed entry table pointer
extern "C" void* const gDefaultLocation; // GUESS: fallback entry when table index is invalid

extern "C" EU5_ABI void* Character_ResolveById2(unsigned int* leaderHandle); // GUESS: resolves leader object by handle
extern "C" EU5_ABI void* Country_ResolveById(unsigned int* primaryHandle); // GUESS: resolves primary object by handle
extern "C" EU5_ABI void HireMercenaryFromLeader( // GUESS: executes mercenary hire from leader
    void* primaryObject,
    void* leaderObject,
    MercenaryHirePayload* payload,
    void* tableEntry,
    unsigned int hireParam,
    unsigned int zeroArg6,
    void* zeroArg7);

extern "C" EU5_ABI void HireMercenaryFromLeaderCommand_Execute( // GUESS: resolves handles and hires mercenary
    CHireMercenaryFromLeaderCommand* self);
