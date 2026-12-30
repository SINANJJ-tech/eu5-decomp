#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(unsigned short) == 2);
static_assert(sizeof(int) == 4);
static_assert(sizeof(unsigned long long) == 8);
static_assert(sizeof(void*) == 8);

struct Unit; // GUESS: unit game object
struct UnitAbility; // GUESS: unit ability object
struct ContextEntry; // GUESS: context entry passed to ability execution

struct UnitHandle { // GUESS: embedded unit handle
    unsigned long long unknown_00; // +0x00
};
static_assert(sizeof(UnitHandle) == 8);

struct UnitVTable { // GUESS: virtual table for Unit
    const void* unknown_00; // +0x00
    bool (EU5_ABI *isValid)(Unit* self); // +0x08, GUESS: returns true if unit is valid
};
static_assert(__builtin_offsetof(UnitVTable, isValid) == 0x08);

struct Unit { // GUESS: unit game object
    const UnitVTable* vtable; // +0x00, GUESS: virtual table pointer
    unsigned char pad_008[0x9A8];
    unsigned short contextIndex; // +0x9B0, GUESS: index into global context registry
};
static_assert(__builtin_offsetof(Unit, vtable) == 0x00);
static_assert(__builtin_offsetof(Unit, contextIndex) == 0x9B0);

struct UnitAbilityVTable { // GUESS: virtual table for UnitAbility
    bool (EU5_ABI *isValid)(UnitAbility* self); // +0x00, GUESS: returns true if ability is valid
};
static_assert(__builtin_offsetof(UnitAbilityVTable, isValid) == 0x00);

struct UnitAbility { // GUESS: unit ability object
    const UnitAbilityVTable* vtable; // +0x00, GUESS: virtual table pointer
};
static_assert(__builtin_offsetof(UnitAbility, vtable) == 0x00);

struct CUseUnitAbility {
    const void* vtable; // +0x00, GUESS: virtual table pointer
    UnitHandle unitHandle; // +0x08, GUESS: handle to target unit
    UnitAbility* ability; // +0x10, GUESS: pointer to unit ability
};
static_assert(__builtin_offsetof(CUseUnitAbility, vtable) == 0x00);
static_assert(__builtin_offsetof(CUseUnitAbility, unitHandle) == 0x08);
static_assert(__builtin_offsetof(CUseUnitAbility, ability) == 0x10);

struct ContextRegistry { // GUESS: global registry of context entries
    unsigned char pad_000[0x150];
    ContextEntry* const* entries; // +0x150, GUESS: array of context entry pointers
    unsigned char pad_158[0x04];
    int entryCount; // +0x15C, GUESS: upper bound on valid context indices
};
static_assert(__builtin_offsetof(ContextRegistry, entries) == 0x150);
static_assert(__builtin_offsetof(ContextRegistry, entryCount) == 0x15C);

extern "C" EU5_ABI Unit* Unit_ResolveById(UnitHandle* handle); // GUESS: resolves unit handle to Unit
extern "C" EU5_ABI bool UnitAbility_Handle( // GUESS: executes an ability on a unit
    Unit* unit,
    UnitAbility* ability,
    ContextEntry* context,
    void* unusedArg);
extern "C" ContextRegistry* const gLocationRegistry; // GUESS: global pointer to context registry
extern "C" ContextEntry* const gDefaultLocation; // GUESS: fallback context entry slot

extern "C" EU5_ABI bool UseUnitAbility_Execute( // GUESS: validates and executes the unit ability
    CUseUnitAbility* self);
