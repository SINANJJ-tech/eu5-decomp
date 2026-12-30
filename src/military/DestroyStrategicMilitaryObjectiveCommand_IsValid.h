#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(int) == 4);
static_assert(sizeof(long long) == 8);
static_assert(sizeof(unsigned long long) == 8);
static_assert(sizeof(void*) == 8);
static_assert(sizeof(bool) == 1);

struct OwnerHandle { // GUESS: opaque handle to objective owner
    unsigned char unknown_00[0x08];
};

struct Int32Array { // GUESS: dynamic array of 32-bit indices
    const int* data; // +0x00 // GUESS: pointer to index elements
    int capacity; // +0x08 // GUESS: allocated element capacity
    int count; // +0x0C // GUESS: number of valid elements
};

static_assert(__builtin_offsetof(Int32Array, data) == 0x00);
static_assert(__builtin_offsetof(Int32Array, capacity) == 0x08);
static_assert(__builtin_offsetof(Int32Array, count) == 0x0C);
static_assert(sizeof(Int32Array) == 0x10);

struct CDestroyStrategicMilitaryObjectiveCommand {
    unsigned char pad00[0x20];
    OwnerHandle ownerHandle; // +0x20 // GUESS: handle to objective owner
    Int32Array objectivePath; // +0x28 // GUESS: index path into objective tree
};

static_assert(__builtin_offsetof(CDestroyStrategicMilitaryObjectiveCommand, ownerHandle) == 0x20);
static_assert(__builtin_offsetof(CDestroyStrategicMilitaryObjectiveCommand, objectivePath) == 0x28);
static_assert(__builtin_offsetof(CDestroyStrategicMilitaryObjectiveCommand, objectivePath) +
              __builtin_offsetof(Int32Array, count) == 0x34);

struct StrategicObjectiveNode; // GUESS: node in strategic military objective tree

struct NodePointerArray { // GUESS: dynamic array of objective node pointers
    StrategicObjectiveNode* const* data; // +0x00 // GUESS: pointer to child node pointers
    int capacity; // +0x08 // GUESS: allocated element capacity
    int count; // +0x0C // GUESS: number of child nodes
};

static_assert(__builtin_offsetof(NodePointerArray, data) == 0x00);
static_assert(__builtin_offsetof(NodePointerArray, capacity) == 0x08);
static_assert(__builtin_offsetof(NodePointerArray, count) == 0x0C);
static_assert(sizeof(NodePointerArray) == 0x10);

struct StrategicObjectiveNode { // GUESS: node in strategic military objective tree
    unsigned char pad00[0x18];
    NodePointerArray children; // +0x18 // GUESS: child objective nodes
};

static_assert(__builtin_offsetof(StrategicObjectiveNode, children) == 0x18);

struct ResolvedOwner; // GUESS: resolved objective owner object

struct ResolvedOwnerVTable { // GUESS: virtual method table for objective owner
    const void* unknown_00;
    bool (EU5_ABI *isValid)(ResolvedOwner* self); // +0x08 // GUESS: returns true if owner is valid
};

static_assert(__builtin_offsetof(ResolvedOwnerVTable, isValid) == 0x08);

struct ResolvedOwner { // GUESS: resolved objective owner object
    const ResolvedOwnerVTable* vtable; // +0x00 // GUESS: virtual method table pointer
    unsigned char pad08[0x10];
    StrategicObjectiveNode* rootObjective; // +0x18 // GUESS: root node of objective tree
};

static_assert(__builtin_offsetof(ResolvedOwner, vtable) == 0x00);
static_assert(__builtin_offsetof(ResolvedOwner, rootObjective) == 0x18);

struct InlineNodeAllocator { // GUESS: stack-backed 1-element node allocator
    const void* vtable; // +0x00 // GUESS: virtual method table pointer
    StrategicObjectiveNode** inlineBuffer; // +0x08 // GUESS: pointer to inline storage slot
    int inlineCapacity; // +0x10 // GUESS: inline element capacity
    unsigned char pad14[0x04];
};

static_assert(__builtin_offsetof(InlineNodeAllocator, vtable) == 0x00);
static_assert(__builtin_offsetof(InlineNodeAllocator, inlineBuffer) == 0x08);
static_assert(__builtin_offsetof(InlineNodeAllocator, inlineCapacity) == 0x10);

struct RootNodeList { // GUESS: single-element root list wrapper
    StrategicObjectiveNode* rootSlot; // +0x00 // GUESS: inline storage for root node pointer
    NodePointerArray array; // +0x08 // GUESS: array header referencing rootSlot
    InlineNodeAllocator* allocator; // +0x18 // GUESS: pointer to inlineAllocator
    InlineNodeAllocator inlineAllocator; // +0x20 // GUESS: embedded inline allocator state
};

static_assert(__builtin_offsetof(RootNodeList, rootSlot) == 0x00);
static_assert(__builtin_offsetof(RootNodeList, array) == 0x08);
static_assert(__builtin_offsetof(RootNodeList, allocator) == 0x18);
static_assert(__builtin_offsetof(RootNodeList, inlineAllocator) == 0x20);

extern "C" EU5_ABI ResolvedOwner* ResolveObjectiveOwner(OwnerHandle* handle); // GUESS: resolves objective owner from handle
extern "C" StrategicObjectiveNode* kFallbackObjectiveNode; // GUESS: default fallback strategic objective node pointer
extern "C" const void* const kInlineStorageAllocatorVTable[]; // GUESS: vtable for inline node allocator

extern "C" EU5_ABI bool DestroyStrategicMilitaryObjectiveCommand_IsValid( // GUESS: checks if owner and objective path resolve to a valid node
    CDestroyStrategicMilitaryObjectiveCommand* self);
