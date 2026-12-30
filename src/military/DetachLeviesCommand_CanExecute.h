#pragma once
#include "../common/abi.h"

struct CommandTargetRef { // GUESS: reference to command target
    unsigned char unknown_00[1]; // +0x00
};

struct CDetachLeviesCommand {
    unsigned char pad_00[0x20]; // +0x00
    CommandTargetRef targetRef; // +0x20 GUESS: reference to target unit
};

struct TargetObject; // GUESS: resolved command target object

struct SubunitMember { // GUESS: subunit collection embedded in target
    unsigned char unknown_00[1]; // +0x00
};

using TargetIsValidFn = bool (EU5_ABI *)(TargetObject* target); // GUESS: target validity predicate

struct TargetVTable { // GUESS: virtual table for command target
    void* unknown_00; // +0x00
    TargetIsValidFn isValid; // +0x08 GUESS: checks whether target is valid
};

struct TargetObject { // GUESS: resolved command target object
    const TargetVTable* vtable; // +0x00 GUESS: virtual table pointer
    unsigned char pad_08[0x08]; // +0x08
    SubunitMember subunitMember; // +0x10 GUESS: embedded subunit collection
    unsigned char pad_11[0x23]; // +0x11
    unsigned int totalCount; // +0x34 GUESS: total subunit count
};

static_assert(sizeof(void*) == 8);
static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(unsigned long long) == 8);
static_assert(__builtin_offsetof(CDetachLeviesCommand, targetRef) == 0x20);
static_assert(__builtin_offsetof(TargetVTable, isValid) == 0x08);
static_assert(__builtin_offsetof(TargetObject, vtable) == 0x00);
static_assert(__builtin_offsetof(TargetObject, subunitMember) == 0x10);
static_assert(__builtin_offsetof(TargetObject, totalCount) == 0x34);

extern "C" EU5_ABI TargetObject* Unit_ResolveById(
    CommandTargetRef* targetRef); // GUESS: resolves target object from command reference
extern "C" EU5_ABI bool CanDetachFromUnit(
    TargetObject* target, unsigned int flag); // GUESS: checks whether target state permits action
extern "C" EU5_ABI unsigned int CountDetachableLevies(
    SubunitMember* subunitMember, TargetObject* target); // GUESS: counts detachable levy subunits

extern "C" EU5_ABI bool DetachLeviesCommand_CanExecute(
    CDetachLeviesCommand* command); // GUESS: checks whether levies can be detached
