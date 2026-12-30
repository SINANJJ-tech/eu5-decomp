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

struct ParentUnitHandle { // GUESS: 32-bit handle for a parent unit
    unsigned int rawId; // +0x00, GUESS: raw parent unit handle value
};
static_assert(sizeof(ParentUnitHandle) == 4);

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
    ParentUnitHandle parentUnitHandle; // +0x28, GUESS: handle of the unit's parent unit
    unsigned char pad_2c[0x50];
    unsigned char unknown_7c; // +0x7C
};
static_assert(__builtin_offsetof(Unit, unknown_20) == 0x20);
static_assert(__builtin_offsetof(Unit, unknown_24) == 0x24);
static_assert(__builtin_offsetof(Unit, parentUnitHandle) == 0x28);
static_assert(__builtin_offsetof(Unit, unknown_7c) == 0x7C);

struct SubObjectRef { // GUESS: embedded reference inside ParentUnit
    unsigned char unknown_00; // +0x00
};

struct ParentUnit { // GUESS: parent unit object
    unsigned char pad_000[0x920];
    SubObjectRef subObjectRef; // +0x920, GUESS: reference used to look up status object
};
static_assert(__builtin_offsetof(ParentUnit, subObjectRef) == 0x920);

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
extern "C" EU5_ABI ParentUnit* Unit_ResolveById(ParentUnitHandle* handle); // GUESS: resolves the parent unit from its handle
extern "C" EU5_ABI StatusObject* ResolveStatusObject(SubObjectRef* ref); // GUESS: resolves parent unit sub-object to StatusObject

extern "C" EU5_ABI bool ChangeUnitBoxCommand_CanExecute( // GUESS: validates whether the unit box change is allowed
    CChangeUnitBoxCommand* command);
