#pragma once
#include "../common/abi.h"

struct Allocator;

struct AllocatorVtable { // GUESS: vtable for Allocator
    void* unknown_00;                                      // +0x00
    void* unknown_08;                                      // +0x08
    void (EU5_ABI *deallocate)(Allocator* self, void* data); // +0x10 // GUESS: frees an allocated buffer
};

static_assert(__builtin_offsetof(AllocatorVtable, deallocate) == 0x10);

struct Allocator { // GUESS: memory allocator interface
    const AllocatorVtable* vtable; // +0x00 // GUESS: vtable pointer
};

static_assert(__builtin_offsetof(Allocator, vtable) == 0x00);

struct DynamicArray { // GUESS: heap-allocated dynamic array
    void* data;             // +0x00 // GUESS: element buffer pointer
    unsigned int capacity;  // +0x08 // GUESS: allocated buffer capacity
    unsigned int size;      // +0x0C // GUESS: active element count
    Allocator* allocator;   // +0x10 // GUESS: owning allocator
};

static_assert(__builtin_offsetof(DynamicArray, data) == 0x00);
static_assert(__builtin_offsetof(DynamicArray, capacity) == 0x08);
static_assert(__builtin_offsetof(DynamicArray, size) == 0x0C);
static_assert(__builtin_offsetof(DynamicArray, allocator) == 0x10);
static_assert(sizeof(DynamicArray) == 0x18);

struct ArraySlot { // GUESS: sparse table slot holding a dynamic array
    unsigned char pad00[0x04];
    unsigned char occupied;    // +0x04 // GUESS: nonzero when slot is occupied
    unsigned char pad05[0x0B];
    DynamicArray value;        // +0x10 // GUESS: stored dynamic array
};

static_assert(__builtin_offsetof(ArraySlot, occupied) == 0x04);
static_assert(__builtin_offsetof(ArraySlot, value) == 0x10);
static_assert(sizeof(ArraySlot) == 0x28);

struct SlotTable { // GUESS: sparse table of dynamic array slots
    ArraySlot* slots;          // +0x00 // GUESS: pointer to slot array
    int activeCount;           // +0x08 // GUESS: number of occupied slots
    unsigned char pad0C[0x04];
};

static_assert(__builtin_offsetof(SlotTable, slots) == 0x00);
static_assert(__builtin_offsetof(SlotTable, activeCount) == 0x08);
static_assert(sizeof(SlotTable) == 0x10);

struct CNavalTransportManager {
    unsigned char pad00[0x08];
    unsigned int dirtyFlag;     // +0x08 // GUESS: state flag set after clearing
    unsigned char pad0C[0x7C];
    SlotTable primaryTable;     // +0x88 // GUESS: primary transport slot table
    unsigned char pad98[0x1C];
    unsigned int unknown_b4;    // +0xB4
    unsigned char padB8[0x10];
    SlotTable secondaryTable;   // +0xC8 // GUESS: secondary transport slot table
};

static_assert(__builtin_offsetof(CNavalTransportManager, dirtyFlag) == 0x08);
static_assert(__builtin_offsetof(CNavalTransportManager, primaryTable) == 0x88);
static_assert(__builtin_offsetof(CNavalTransportManager, unknown_b4) == 0xB4);
static_assert(__builtin_offsetof(CNavalTransportManager, secondaryTable) == 0xC8);

extern "C" EU5_ABI void NavalTransportManager_Clear(CNavalTransportManager* self); // GUESS: frees all occupied slots in both tables and resets manager state
