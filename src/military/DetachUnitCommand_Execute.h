#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(unsigned short) == 2);
static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(unsigned long long) == 8);
static_assert(sizeof(void*) == 8);

struct Unit; // GUESS: game unit object
struct RelatedObject; // GUESS: related object validated before detach

struct UnitRef { // GUESS: unit identifier wrapper
    unsigned int rawId; // +0x00 GUESS: unit handle or identifier
};

struct RelatedObjectRef { // GUESS: related object identifier wrapper
    unsigned int rawId; // +0x00 GUESS: related object handle or identifier
};
static_assert(sizeof(RelatedObjectRef) == 4);

struct UnitVtable { // GUESS: virtual table for unit
    const void* slot00; // +0x00 GUESS: unused virtual slot
    bool (EU5_ABI *isValid)(Unit* self); // +0x08 GUESS: returns whether unit is valid
};
static_assert(__builtin_offsetof(UnitVtable, isValid) == 0x08);

struct Unit { // GUESS: game unit object
    const UnitVtable* vtable; // +0x000 GUESS: virtual table pointer
    unsigned char pad008[0x880];
    unsigned long long detachState; // +0x888 GUESS: 64-bit detach state reset after detach
    unsigned short detachIndex; // +0x890 GUESS: 16-bit index reset to invalid sentinel
    unsigned char pad892[0xA2];
    unsigned int relatedObjectRef; // +0x934 GUESS: handle of related object to validate
};
static_assert(__builtin_offsetof(Unit, vtable) == 0x000);
static_assert(__builtin_offsetof(Unit, detachState) == 0x888);
static_assert(__builtin_offsetof(Unit, detachIndex) == 0x890);
static_assert(__builtin_offsetof(Unit, relatedObjectRef) == 0x934);

struct RelatedObjectVtable { // GUESS: virtual table for related object
    const void* slot00; // +0x00 GUESS: unused virtual slot
    bool (EU5_ABI *isValid)(RelatedObject* self); // +0x08 GUESS: returns whether related object is valid
};
static_assert(__builtin_offsetof(RelatedObjectVtable, isValid) == 0x08);

struct RelatedObject { // GUESS: related object validated before detach
    const RelatedObjectVtable* vtable; // +0x00 GUESS: virtual table pointer
};
static_assert(__builtin_offsetof(RelatedObject, vtable) == 0x00);

struct CDetachUnitCommand {
    const void* vtable; // +0x00 GUESS: virtual table pointer
    UnitRef unitRef; // +0x08 GUESS: target unit reference
};
static_assert(__builtin_offsetof(CDetachUnitCommand, vtable) == 0x00);
static_assert(__builtin_offsetof(CDetachUnitCommand, unitRef) == 0x08);

extern "C" const unsigned long long gDetachContext; // GUESS: global context value passed to detach

extern "C" EU5_ABI Unit* ResolveSharedObject(UnitRef* unitRef); // GUESS: resolves unit from reference
extern "C" EU5_ABI RelatedObject* Unit_ResolveById(RelatedObjectRef* relatedRef); // GUESS: resolves related object from reference
extern "C" EU5_ABI void DetachUnit(Unit* unit, unsigned long long context); // GUESS: detaches the unit

extern "C" EU5_ABI void DetachUnitCommand_Execute(CDetachUnitCommand* command); // GUESS: validates and detaches a unit
