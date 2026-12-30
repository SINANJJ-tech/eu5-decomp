#pragma once
#include "../common/abi.h"

struct UnitHandle { // GUESS: opaque handle referencing a target unit
    unsigned char unknown00[1];
};

struct CDetachMercenariesCommand {
    unsigned char pad00[0x20];
    UnitHandle targetUnitHandle; // +0x20 GUESS: handle to the unit to detach mercenaries from
};

struct TargetUnit; // GUESS: unit object targeted by the command

struct TargetUnitVtable { // GUESS: virtual method table for TargetUnit
    void* unknown00;
    bool (EU5_ABI *isValid)(TargetUnit* unit); // +0x08 GUESS: checks whether the unit is valid
};

struct TargetUnit { // GUESS: unit object targeted by the command
    const TargetUnitVtable* vtable; // +0x00 GUESS: pointer to unit vtable
    unsigned char pad08[0x2C];
    unsigned int totalCount; // +0x34 GUESS: total subunit count in the unit
};

static_assert(sizeof(void*) == 8);
static_assert(sizeof(unsigned int) == 4);
static_assert(__builtin_offsetof(CDetachMercenariesCommand, targetUnitHandle) == 0x20);
static_assert(__builtin_offsetof(TargetUnitVtable, isValid) == 0x08);
static_assert(__builtin_offsetof(TargetUnit, vtable) == 0x00);
static_assert(__builtin_offsetof(TargetUnit, totalCount) == 0x34);
static_assert(sizeof(TargetUnit) == 0x38);

extern "C" EU5_ABI TargetUnit* Unit_ResolveById(UnitHandle* handle); // GUESS: resolves a unit handle to a TargetUnit
extern "C" EU5_ABI bool CanDetachFromUnit(TargetUnit* unit, bool flag); // GUESS: checks whether detachment is allowed for the unit
extern "C" EU5_ABI unsigned int GetUnitMercenaryCount(TargetUnit* unit); // GUESS: returns the mercenary count of the unit

extern "C" EU5_ABI bool DetachMercenariesCommand_CanExecute(CDetachMercenariesCommand* command); // GUESS: checks whether mercenaries can be detached from the target unit
