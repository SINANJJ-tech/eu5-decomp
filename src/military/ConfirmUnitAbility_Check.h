#pragma once
#include "../common/abi.h"

using u8 = unsigned char;
using u16 = unsigned short;
using i32 = int;
using u32 = unsigned int;
using u64 = unsigned long long;

static_assert(sizeof(u8) == 1);
static_assert(sizeof(u16) == 2);
static_assert(sizeof(i32) == 4);
static_assert(sizeof(u32) == 4);
static_assert(sizeof(u64) == 8);
static_assert(sizeof(void*) == 8);

struct UnitObject; // GUESS: resolved unit
struct OwnerObject; // GUESS: unit owner
struct UnitAbility; // GUESS: ability to check

struct UnitRef { // GUESS: unit reference
    u8 unknown_00[8];
};
static_assert(sizeof(UnitRef) == 8);

struct UnitVTable { // GUESS: unit virtual functions
    void* unknown_00;
    bool (EU5_ABI *isValid)(UnitObject* self); // +0x08 // GUESS: checks unit validity
};
static_assert(__builtin_offsetof(UnitVTable, isValid) == 0x08);

struct UnitObject { // GUESS: resolved unit
    const UnitVTable* vtable; // +0x00 // GUESS: virtual function table
    u8 pad08[0x9A8];
    u16 ownerId; // +0x9B0 // GUESS: owner table index
};
static_assert(__builtin_offsetof(UnitObject, vtable) == 0x00);
static_assert(__builtin_offsetof(UnitObject, ownerId) == 0x9B0);

struct OwnerTable { // GUESS: owner lookup table
    u8 pad00[0x150];
    OwnerObject* const* entries; // +0x150 // GUESS: array of owner pointers
    u8 pad158[0x04];
    i32 entryCount; // +0x15C // GUESS: exclusive upper bound for owner indices
};
static_assert(__builtin_offsetof(OwnerTable, entries) == 0x150);
static_assert(__builtin_offsetof(OwnerTable, entryCount) == 0x15C);

struct CConfirmUnitAbility {
    u8 pad00[0xD8];
    UnitRef unitRef; // +0xD8 // GUESS: target unit reference
    UnitAbility* ability; // +0xE0 // GUESS: ability to check
    OwnerObject* expectedOwner; // +0xE8 // GUESS: expected owner after the check
};
static_assert(__builtin_offsetof(CConfirmUnitAbility, unitRef) == 0xD8);
static_assert(__builtin_offsetof(CConfirmUnitAbility, ability) == 0xE0);
static_assert(__builtin_offsetof(CConfirmUnitAbility, expectedOwner) == 0xE8);

extern "C" const OwnerTable* gGameState; // GUESS: current owner table
extern "C" OwnerObject* gDefaultLocation; // GUESS: owner used when the lookup fails
extern "C" EU5_ABI UnitObject* Unit_ResolveById(UnitRef* unitRef); // GUESS: resolves a unit reference
extern "C" EU5_ABI bool UnitAbility_Handle(UnitObject* unit, UnitAbility* ability, OwnerObject* owner, u32 flags); // GUESS: checks the ability for the owner
extern "C" EU5_ABI bool ConfirmUnitAbility_Check(CConfirmUnitAbility* self); // GUESS: checks the ability and verifies ownership
