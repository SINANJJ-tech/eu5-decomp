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

struct CHasSiegeTrigger;
struct LocationObject; // GUESS: scoped location object
struct SiegeObject; // GUESS: active siege object

struct LocationVTable { // GUESS: virtual table for location object
    u8 pad00[0x60];
    u8 (EU5_ABI *isValid)(LocationObject*); // +0x60 // GUESS: checks whether location is valid
};
static_assert(__builtin_offsetof(LocationVTable, isValid) == 0x60);

struct SiegeHandle { // GUESS: handle identifying a siege
    u32 id; // +0x00 // GUESS: siege identifier
};
static_assert(__builtin_offsetof(SiegeHandle, id) == 0x00);

struct LocationObject { // GUESS: scoped location object
    const LocationVTable* vtable; // +0x00 // GUESS: virtual table pointer
    u8 pad08[0x1330];
    SiegeHandle siegeHandle; // +0x1338 // GUESS: active siege handle
};
static_assert(__builtin_offsetof(LocationObject, vtable) == 0x00);
static_assert(__builtin_offsetof(LocationObject, siegeHandle) == 0x1338);

struct SiegeVTable { // GUESS: virtual table for siege object
    u8 pad00[0x08];
    u8 (EU5_ABI *isActive)(SiegeObject*); // +0x08 // GUESS: checks whether siege is active
};
static_assert(__builtin_offsetof(SiegeVTable, isActive) == 0x08);

struct SiegeObject { // GUESS: active siege object
    const SiegeVTable* vtable; // +0x00 // GUESS: virtual table pointer
};
static_assert(__builtin_offsetof(SiegeObject, vtable) == 0x00);

struct LocationManager { // GUESS: registry of location objects
    u8 pad00[0x150];
    LocationObject** entries; // +0x150 // GUESS: array of location pointers
    u8 pad158[0x04];
    i32 count; // +0x15C // GUESS: number of location entries
};
static_assert(__builtin_offsetof(LocationManager, entries) == 0x150);
static_assert(__builtin_offsetof(LocationManager, count) == 0x15C);

struct ScopeObject { // GUESS: tagged scope reference
    u16 type; // +0x00 // GUESS: scope type identifier
    u8 pad02[0x06];
    u64 rawId; // +0x08 // GUESS: scoped object identifier
};
static_assert(__builtin_offsetof(ScopeObject, type) == 0x00);
static_assert(__builtin_offsetof(ScopeObject, rawId) == 0x08);

struct TriggerContext { // GUESS: trigger evaluation context
    ScopeObject* scope; // +0x00 // GUESS: current scope object
};
static_assert(__builtin_offsetof(TriggerContext, scope) == 0x00);

extern "C" const u32 gLocationRegistryReady; // GUESS: flag indicating location manager is ready
extern "C" LocationManager* const gGameState; // GUESS: global location manager pointer
extern "C" LocationObject* const gDefaultLocation; // GUESS: fallback location pointer

extern "C" EU5_ABI SiegeObject* ResolveSiege(SiegeHandle* siegeHandle); // GUESS: resolves siege object from handle

extern "C" EU5_ABI unsigned char HasSiegeTrigger_Evaluate( // GUESS: evaluates whether scoped location has an active siege
    CHasSiegeTrigger* self,
    TriggerContext* context);
