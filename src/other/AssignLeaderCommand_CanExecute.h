#pragma once
#include "../common/abi.h"

struct CAssignLeaderCommand {
    unsigned char pad0[0x20];
    int unitId; // +0x20 // GUESS: 32-bit identifier of the target unit
    int leaderId; // +0x24 // GUESS: 32-bit identifier of the leader to assign
};

struct ValidatableVtable { // GUESS: vtable with a validity predicate at slot 1
    void* unknown_0x00; // +0x00
    unsigned char (EU5_ABI *isValid)(void* self); // +0x08 // GUESS: returns nonzero when the object is valid
};

struct UnitRestrictionRef { // GUESS: subobject used to look up unit assignment restriction
    unsigned char unknown_0x00; // +0x00
};

struct UnitData { // GUESS: unit object resolved from unitId
    ValidatableVtable* vtable; // +0x00 // GUESS: pointer to virtual function table
    unsigned char pad0[0x840];
    int lockedUntilValue; // +0x848 // GUESS: signed threshold compared against global state
    unsigned char pad1[0xD4];
    UnitRestrictionRef restrictionRef; // +0x920 // GUESS: subobject passed to restriction lookup
};

struct GlobalDateState { // GUESS: global state holding comparison threshold
    unsigned char pad0[8];
    int currentValue; // +0x08 // GUESS: signed current value compared against unit threshold
};

extern "C" GlobalDateState* gGameState; // GUESS: global state pointer

extern "C" EU5_ABI UnitData* Unit_ResolveById(int* unitId); // GUESS: looks up a unit by identifier
extern "C" EU5_ABI void* Character_ResolveById2(int* leaderId); // GUESS: looks up a leader by identifier
extern "C" EU5_ABI void* ResolveStatusObject(UnitRestrictionRef* restrictionRef); // GUESS: looks up an active restriction object for the unit
extern "C" EU5_ABI int CheckLeaderAssignment(UnitData* unit, void* leader, int arg3, unsigned char arg4, unsigned char arg5, unsigned char arg6); // GUESS: checks whether the leader can be assigned to the unit

extern "C" EU5_ABI unsigned char AssignLeaderCommand_CanExecute(CAssignLeaderCommand* self); // GUESS: validates whether the assign leader command can execute
