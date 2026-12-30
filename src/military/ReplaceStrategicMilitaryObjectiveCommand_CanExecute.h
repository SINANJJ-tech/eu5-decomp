#pragma once
#include "../common/abi.h"

using u8 = unsigned char;
using i32 = int;
using i64 = long long;

static_assert(sizeof(u8) == 1);
static_assert(sizeof(i32) == 4);
static_assert(sizeof(i64) == 8);
static_assert(sizeof(void*) == 8);

struct ObjectiveNode; // GUESS: strategic military objective tree node

struct InlineStorageAllocator { // GUESS: single-element stack allocator
    const void* vtable;     // +0x00 // GUESS: allocator virtual table pointer
    ObjectiveNode** buffer; // +0x08 // GUESS: inline element buffer
    i32 capacity;           // +0x10 // GUESS: buffer element capacity
    u8 pad_14[4];           // +0x14
};
static_assert(__builtin_offsetof(InlineStorageAllocator, vtable) == 0x00);
static_assert(__builtin_offsetof(InlineStorageAllocator, buffer) == 0x08);
static_assert(__builtin_offsetof(InlineStorageAllocator, capacity) == 0x10);

struct ObjectiveNodeArray { // GUESS: array of child objective node pointers
    ObjectiveNode** data;              // +0x00 // GUESS: element buffer
    i32 capacity;                      // +0x08 // GUESS: allocated element capacity
    i32 count;                         // +0x0C // GUESS: active element count
    InlineStorageAllocator* allocator; // +0x10 // GUESS: backing allocator
};
static_assert(__builtin_offsetof(ObjectiveNodeArray, data) == 0x00);
static_assert(__builtin_offsetof(ObjectiveNodeArray, capacity) == 0x08);
static_assert(__builtin_offsetof(ObjectiveNodeArray, count) == 0x0C);
static_assert(__builtin_offsetof(ObjectiveNodeArray, allocator) == 0x10);

struct ObjectiveNode { // GUESS: strategic military objective tree node
    u8 pad_00[0x18];             // +0x00
    ObjectiveNodeArray children; // +0x18 // GUESS: child objective nodes
};
static_assert(__builtin_offsetof(ObjectiveNode, children) == 0x18);

struct ResolvedOwner; // GUESS: owner of strategic military objectives

struct ResolvedOwnerVTable { // GUESS: resolved owner virtual table
    const void* unknown_00;                        // +0x00
    bool (EU5_ABI *isValid)(ResolvedOwner* self);  // +0x08 // GUESS: checks whether owner is valid
};
static_assert(__builtin_offsetof(ResolvedOwnerVTable, isValid) == 0x08);

struct ResolvedOwner { // GUESS: owner of strategic military objectives
    const ResolvedOwnerVTable* vtable; // +0x00 // GUESS: virtual table pointer
    u8 pad_08[0x10];                   // +0x08
    ObjectiveNode* rootObjective;      // +0x18 // GUESS: root objective node
};
static_assert(__builtin_offsetof(ResolvedOwner, vtable) == 0x00);
static_assert(__builtin_offsetof(ResolvedOwner, rootObjective) == 0x18);

struct OwnerHandle { // GUESS: opaque owner handle
    u8 unknown_00[0x08]; // +0x00
};

struct IndexArray { // GUESS: dynamic array of signed 32-bit indices
    const i32* data; // +0x00 // GUESS: index element buffer
    i32 capacity;    // +0x08 // GUESS: allocated element capacity
    i32 count;       // +0x0C // GUESS: active element count
};
static_assert(__builtin_offsetof(IndexArray, data) == 0x00);
static_assert(__builtin_offsetof(IndexArray, capacity) == 0x08);
static_assert(__builtin_offsetof(IndexArray, count) == 0x0C);

struct CReplaceStrategicMilitaryObjectiveCommand {
    u8 pad_00[0x28];                  // +0x00
    OwnerHandle ownerRef;             // +0x28 // GUESS: target owner handle
    IndexArray pathIndices;           // +0x30 // GUESS: objective tree traversal path
    u8 pad_40[0x38];                  // +0x40
    const void* replacementObjective; // +0x78 // GUESS: replacement objective pointer
};
static_assert(__builtin_offsetof(CReplaceStrategicMilitaryObjectiveCommand, ownerRef) == 0x28);
static_assert(__builtin_offsetof(CReplaceStrategicMilitaryObjectiveCommand, pathIndices) == 0x30);
static_assert(__builtin_offsetof(CReplaceStrategicMilitaryObjectiveCommand, replacementObjective) == 0x78);

extern "C" EU5_ABI ResolvedOwner* ResolveObjectiveOwner(OwnerHandle* handle); // GUESS: resolves owner handle to objective owner
extern "C" ObjectiveNode* const kFallbackObjectiveNode; // GUESS: fallback node when traversal fails
extern "C" const void* const kInlineStorageAllocatorVTable[]; // GUESS: inline storage allocator virtual table

extern "C" EU5_ABI bool ReplaceStrategicMilitaryObjectiveCommand_CanExecute(CReplaceStrategicMilitaryObjectiveCommand* self); // GUESS: validates whether the objective replacement command can run
