#pragma once
#include "../common/abi.h"

struct ChildRef { // GUESS: opaque reference to target child
    unsigned char unknown_00[1];
};

struct CChangeChildEducationCommand {
    unsigned char pad_00[0x20];
    void* educationValue; // +0x20 GUESS: target education value or pointer
    ChildRef childRef; // +0x28 GUESS: reference to target child
};

struct ChildObject; // GUESS: resolved child entity

struct ChildVtable { // GUESS: virtual function table for child entity
    void* unknown_00; // +0x00
    bool (EU5_ABI *isValid)(ChildObject* self); // +0x08 GUESS: checks whether child is valid
};

struct ChildObject { // GUESS: resolved child entity
    const ChildVtable* vtable; // +0x00 GUESS: virtual function table pointer
    unsigned char pad_08[0x120];
    unsigned int ownerId; // +0x128 GUESS: identifier of owning entity
};

struct OwnerObject; // GUESS: resolved owner entity

static_assert(sizeof(void*) == 8, "Expected 64-bit pointers");
static_assert(sizeof(unsigned int) == 4, "Expected 32-bit unsigned int");
static_assert(sizeof(unsigned long long) == 8, "Expected 64-bit address integer");
static_assert(__builtin_offsetof(CChangeChildEducationCommand, educationValue) == 0x20,
              "educationValue offset mismatch");
static_assert(__builtin_offsetof(CChangeChildEducationCommand, childRef) == 0x28,
              "childRef offset mismatch");
static_assert(__builtin_offsetof(ChildVtable, isValid) == 0x08,
              "isValid vtable slot offset mismatch");
static_assert(__builtin_offsetof(ChildObject, vtable) == 0x00,
              "vtable offset mismatch");
static_assert(__builtin_offsetof(ChildObject, ownerId) == 0x128,
              "ownerId offset mismatch");

extern "C" EU5_ABI ChildObject* Character_ResolveById2(ChildRef* ref); // GUESS: resolves child reference to object
extern "C" EU5_ABI OwnerObject* Country_ResolveById(unsigned int* id); // GUESS: resolves owner ID to object
extern "C" EU5_ABI bool ApplyChildEducationChange( // GUESS: applies education change to child
    OwnerObject* owner,
    ChildObject* child,
    void* educationValue,
    void* context);

extern "C" EU5_ABI bool ChangeChildEducationCommand_Execute( // GUESS: executes child education change command
    CChangeChildEducationCommand* self,
    void* context);
