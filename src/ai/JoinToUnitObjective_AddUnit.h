#pragma once
#include "../common/abi.h"

using u8 = unsigned char;
using i32 = int;
using u32 = unsigned int;
using i64 = long long;
using u64 = unsigned long long;

static_assert(sizeof(u8) == 1);
static_assert(sizeof(i32) == 4);
static_assert(sizeof(u32) == 4);
static_assert(sizeof(i64) == 8);
static_assert(sizeof(u64) == 8);
static_assert(sizeof(void*) == 8);

constexpr u64 kUnitIdAlignment = 4ULL; // GUESS: allocation alignment for unit id buffer

struct Allocator; // GUESS: memory allocator interface

struct AllocatorVTable { // GUESS: allocator virtual table
    void* unknown_00;                                                            // +0x00
    void* (EU5_ABI *allocate)(Allocator* self, u64 sizeBytes, u64 alignment);    // +0x08 // GUESS: allocates aligned memory
    void (EU5_ABI *deallocate)(Allocator* self, void* ptr);                      // +0x10 // GUESS: frees allocated memory
};
static_assert(__builtin_offsetof(AllocatorVTable, allocate) == 0x08);
static_assert(__builtin_offsetof(AllocatorVTable, deallocate) == 0x10);

struct Allocator { // GUESS: memory allocator interface
    const AllocatorVTable* vtable; // +0x00 // GUESS: virtual table pointer
};
static_assert(__builtin_offsetof(Allocator, vtable) == 0x00);

struct UnitIdArray { // GUESS: dynamic array of unit identifiers
    u32* data;            // +0x00 // GUESS: element buffer
    i32 capacity;         // +0x08 // GUESS: allocated element capacity
    i32 count;            // +0x0C // GUESS: active element count
    Allocator* allocator; // +0x10 // GUESS: backing allocator
};
static_assert(__builtin_offsetof(UnitIdArray, data) == 0x00);
static_assert(__builtin_offsetof(UnitIdArray, capacity) == 0x08);
static_assert(__builtin_offsetof(UnitIdArray, count) == 0x0C);
static_assert(__builtin_offsetof(UnitIdArray, allocator) == 0x10);
static_assert(sizeof(UnitIdArray) == 0x18);

struct CJoinToUnitObjective {
    u8 pad_00[0x10];   // +0x00
    u32 targetId;      // +0x10 // GUESS: target unit identifier
    u8 pad_14[0x04];   // +0x14
    UnitIdArray units; // +0x18 // GUESS: joined unit identifiers
    u8 skipFlag;       // +0x30 // GUESS: non-zero blocks adding units
    u8 pad_31[0x07];   // +0x31
};
static_assert(__builtin_offsetof(CJoinToUnitObjective, targetId) == 0x10);
static_assert(__builtin_offsetof(CJoinToUnitObjective, units) == 0x18);
static_assert(__builtin_offsetof(CJoinToUnitObjective, skipFlag) == 0x30);
static_assert(sizeof(CJoinToUnitObjective) == 0x38);

extern "C" EU5_ABI bool CanUnitJoinTarget(u32 unitId, u32 targetId); // GUESS: checks whether unit can join target
extern "C" const float kArrayGrowthFactor; // GUESS: capacity growth multiplier
extern "C" EU5_ABI void* MoveMemory(void* dst, const void* src, u64 sizeBytes); // GUESS: copies raw bytes between buffers

extern "C" EU5_ABI void JoinToUnitObjective_AddUnit(CJoinToUnitObjective* self, u32 unitId); // GUESS: appends a unit id to the objective if allowed
