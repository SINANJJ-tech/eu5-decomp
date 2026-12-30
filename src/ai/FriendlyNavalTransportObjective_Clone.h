#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(unsigned long long) == 8);
static_assert(sizeof(void*) == 8);

struct ObjectivePayload { // GUESS: 16-byte objective payload data
    unsigned long long low; // +0x00 GUESS: lower 64 bits of payload
    unsigned long long high; // +0x08 GUESS: upper 64 bits of payload
};

static_assert(sizeof(ObjectivePayload) == 0x10);
static_assert(__builtin_offsetof(ObjectivePayload, low) == 0x00);
static_assert(__builtin_offsetof(ObjectivePayload, high) == 0x08);

struct CFriendlyNavalTransportObjective {
    const void* vtable; // +0x00 GUESS: virtual function table pointer
    unsigned long long baseState; // +0x08 GUESS: base class state word
    ObjectivePayload payload; // +0x10 GUESS: objective-specific payload
};

static_assert(sizeof(CFriendlyNavalTransportObjective) == 0x20);
static_assert(__builtin_offsetof(CFriendlyNavalTransportObjective, vtable) == 0x00);
static_assert(__builtin_offsetof(CFriendlyNavalTransportObjective, baseState) == 0x08);
static_assert(__builtin_offsetof(CFriendlyNavalTransportObjective, payload) == 0x10);

struct BadAllocException { // GUESS: allocation failure exception object
    const void* vtable; // +0x00 GUESS: exception virtual function table pointer
    const char* message; // +0x08 GUESS: exception diagnostic message
    unsigned long long doFreeAndPad; // +0x10 GUESS: message ownership flag and padding
};

static_assert(sizeof(BadAllocException) == 0x18);
static_assert(__builtin_offsetof(BadAllocException, vtable) == 0x00);
static_assert(__builtin_offsetof(BadAllocException, message) == 0x08);
static_assert(__builtin_offsetof(BadAllocException, doFreeAndPad) == 0x10);

extern "C" EU5_ABI void* AllocateMemory(unsigned long long size); // GUESS: allocates raw heap memory
extern "C" EU5_ABI void CxxThrowException( // GUESS: throws C++ runtime exception
    BadAllocException* exceptionObject,
    const void* throwInfo);
extern "C" const char kBadAllocMessage[]; // GUESS: allocation failure message string
extern "C" const void* const kBadAllocVtable[]; // GUESS: virtual table for allocation failure exception
extern "C" const unsigned char kBadAllocThrowInfo[]; // GUESS: exception metadata for allocation failure
extern "C" const void* const kFriendlyNavalTransportObjectiveVtable[]; // GUESS: virtual table for cloned objective

extern "C" EU5_ABI CFriendlyNavalTransportObjective* FriendlyNavalTransportObjective_Clone( // GUESS: allocates and copies the objective
    const CFriendlyNavalTransportObjective* self);
