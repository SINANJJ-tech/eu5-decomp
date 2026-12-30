#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(unsigned long long) == 8);
static_assert(sizeof(void*) == 8);

struct UnitHandle { // GUESS: 32-bit handle for a unit
    unsigned int rawId; // +0x00, GUESS: raw unit handle value
};
static_assert(sizeof(UnitHandle) == 4);

struct OwnerHandle { // GUESS: 32-bit handle for a unit owner
    unsigned int rawId; // +0x00, GUESS: raw owner handle value
};
static_assert(sizeof(OwnerHandle) == 4);

struct CChangeUnitBoxCommand {
    unsigned char pad_00[0x20];
    UnitHandle unitHandle; // +0x20, GUESS: handle of the target unit
    unsigned int targetBox; // +0x24, GUESS: destination unit box identifier
};
static_assert(__builtin_offsetof(CChangeUnitBoxCommand, unitHandle) == 0x20);
static_assert(__builtin_offsetof(CChangeUnitBoxCommand, targetBox) == 0x24);

struct Unit { // GUESS: unit game object
    unsigned char pad_00[0x20];
    unsigned int unknown_20; // +0x20
    unsigned int unknown_24; // +0x24
    OwnerHandle ownerHandle; // +0x28, GUESS: handle of the unit's owner
    unsigned char pad_2c[0x50];
    unsigned char unknown_7c; // +0x7C
};
static_assert(__builtin_offsetof(Unit, unknown_20) == 0x20);
static_assert(__builtin_offsetof(Unit, unknown_24) == 0x24);
static_assert(__builtin_offsetof(Unit, ownerHandle) == 0x28);
static_assert(__builtin_offsetof(Unit, unknown_7c) == 0x7C);

struct SubObjectRef { // GUESS: embedded reference inside Owner
    unsigned char unknown_00; // +0x00
};

struct Owner { // GUESS: unit owner object
    unsigned char pad_000[0x920];
    SubObjectRef subObjectRef; // +0x920, GUESS: reference used to look up status object
};
static_assert(__builtin_offsetof(Owner, subObjectRef) == 0x920);

struct StatusObject; // GUESS: status object queried for blocking state

struct StatusObjectVTable { // GUESS: virtual table for StatusObject
    void* unknown_00; // +0x00
    bool (EU5_ABI *isBlocked)(StatusObject* self); // +0x08, GUESS: returns true when command is blocked
};
static_assert(__builtin_offsetof(StatusObjectVTable, isBlocked) == 0x08);

struct StatusObject { // GUESS: status object queried for blocking state
    const StatusObjectVTable* vtable; // +0x00, GUESS: virtual table pointer
};
static_assert(__builtin_offsetof(StatusObject, vtable) == 0x00);

extern "C" EU5_ABI Unit* ResolveUnit(UnitHandle* handle); // GUESS: resolves unit handle to Unit
extern "C" EU5_ABI Owner* Unit_ResolveById(OwnerHandle* handle); // GUESS: resolves owner handle to Owner
extern "C" EU5_ABI StatusObject* ResolveStatusObject(SubObjectRef* ref); // GUESS: resolves owner sub-object to StatusObject

extern "C" EU5_ABI bool ChangeUnitBoxCommand_CanExecute( // GUESS: validates whether the unit box change is allowed
    CChangeUnitBoxCommand* command);
