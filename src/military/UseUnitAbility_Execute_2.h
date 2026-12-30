#pragma once
#include "../common/abi.h"

using u8 = unsigned char;
using u16 = unsigned short;
using i32 = int;
using u64 = unsigned long long;

static_assert(sizeof(u8) == 1);
static_assert(sizeof(u16) == 2);
static_assert(sizeof(i32) == 4);
static_assert(sizeof(u64) == 8);
static_assert(sizeof(void*) == 8);

struct Unit; // GUESS: unit object
struct UnitAbility; // GUESS: unit ability object
struct OwnerContext; // GUESS: unit owner context

struct UnitRef { // GUESS: unit handle reference
    u64 rawHandle; // +0x00 // GUESS: encoded unit handle
};
static_assert(sizeof(UnitRef) == 0x8);

struct UnitVTable { // GUESS: virtual table for unit
    void* unknown_00;
    bool (EU5_ABI *isValid)(Unit* self); // +0x08 // GUESS: checks whether unit is valid
};
static_assert(__builtin_offsetof(UnitVTable, isValid) == 0x8);

struct Unit { // GUESS: unit object
    const UnitVTable* vtable; // +0x00 // GUESS: virtual table pointer
    u8 pad08[0x9A8];
    u16 ownerId; // +0x9B0 // GUESS: owner registry index
};
static_assert(__builtin_offsetof(Unit, vtable) == 0x0);
static_assert(__builtin_offsetof(Unit, ownerId) == 0x9B0);

struct UnitAbilityVTable { // GUESS: virtual table for unit ability
    bool (EU5_ABI *isValid)(UnitAbility* self); // +0x00 // GUESS: checks whether ability is valid
};
static_assert(__builtin_offsetof(UnitAbilityVTable, isValid) == 0x0);

struct UnitAbility { // GUESS: unit ability object
    const UnitAbilityVTable* vtable; // +0x00 // GUESS: virtual table pointer
};
static_assert(__builtin_offsetof(UnitAbility, vtable) == 0x0);

struct CUseUnitAbility {
    u8 pad00[0x20];
    UnitRef unitRef; // +0x20 // GUESS: target unit reference
    UnitAbility* ability; // +0x28 // GUESS: unit ability to execute
};
static_assert(__builtin_offsetof(CUseUnitAbility, unitRef) == 0x20);
static_assert(__builtin_offsetof(CUseUnitAbility, ability) == 0x28);

struct OwnerRegistry { // GUESS: registry of owner contexts
    u8 pad00[0x150];
    OwnerContext* const* entries; // +0x150 // GUESS: array of owner context pointers
    u8 pad158[0x4];
    i32 entryCount; // +0x15C // GUESS: number of owner entries
};
static_assert(__builtin_offsetof(OwnerRegistry, entries) == 0x150);
static_assert(__builtin_offsetof(OwnerRegistry, entryCount) == 0x15C);

extern "C" const OwnerRegistry* const gLocationRegistry; // GUESS: global owner registry pointer
extern "C" OwnerContext* const gDefaultLocation; // GUESS: fallback owner context pointer

extern "C" EU5_ABI Unit* Unit_ResolveById(UnitRef* unitRef); // GUESS: resolves unit from reference
extern "C" EU5_ABI bool UnitAbility_Handle( // GUESS: executes unit ability for owner
    Unit* unit,
    UnitAbility* ability,
    OwnerContext* ownerContext,
    void* extraArg);

extern "C" EU5_ABI bool UseUnitAbility_Execute_2(CUseUnitAbility* self); // GUESS: validates and executes unit ability
