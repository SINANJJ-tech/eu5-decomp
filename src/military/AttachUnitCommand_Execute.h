#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1, "unsigned char must be 1 byte");
static_assert(sizeof(unsigned int) == 4, "unsigned int must be 4 bytes");
static_assert(sizeof(unsigned long long) == 8, "unsigned long long must be 8 bytes");
static_assert(sizeof(void*) == 8, "64-bit pointers required");

struct Unit; // GUESS: unit entity

struct UnitVtable { // GUESS: virtual function table for unit
    unsigned char pad_00[0x08];
    bool (EU5_ABI *isValid)(Unit* unit); // +0x08 GUESS: checks whether unit is valid
};

static_assert(__builtin_offsetof(UnitVtable, isValid) == 0x08,
              "UnitVtable::isValid offset mismatch");

struct Unit { // GUESS: unit entity
    const UnitVtable* vtable; // +0x00 GUESS: virtual function table pointer
};

static_assert(__builtin_offsetof(Unit, vtable) == 0x00,
              "Unit::vtable offset mismatch");

struct UnitHandle { // GUESS: 32-bit unit handle
    unsigned int value; // +0x00 GUESS: raw unit identifier
};

static_assert(sizeof(UnitHandle) == 4, "UnitHandle must be 4 bytes");

struct CAttachUnitCommand {
    unsigned char pad_00[0x20];
    UnitHandle sourceUnit; // +0x20 GUESS: handle to unit being attached
    UnitHandle targetUnit; // +0x24 GUESS: handle to target unit
};

static_assert(__builtin_offsetof(CAttachUnitCommand, sourceUnit) == 0x20,
              "CAttachUnitCommand::sourceUnit offset mismatch");
static_assert(__builtin_offsetof(CAttachUnitCommand, targetUnit) == 0x24,
              "CAttachUnitCommand::targetUnit offset mismatch");

extern "C" EU5_ABI Unit* Unit_ResolveById(UnitHandle* handle); // GUESS: resolves unit handle to object
extern "C" EU5_ABI bool AttachUnit( // GUESS: attaches source unit to target unit
    Unit* sourceUnit,
    Unit* targetUnit,
    void* unknownArg3,
    void* unknownArg4,
    bool unknownFlag);

extern "C" EU5_ABI bool AttachUnitCommand_Execute(CAttachUnitCommand* self); // GUESS: executes attach unit command
