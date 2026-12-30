#pragma once
#include "../common/abi.h"

using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = unsigned long long;

static_assert(sizeof(u8) == 1);
static_assert(sizeof(u16) == 2);
static_assert(sizeof(u32) == 4);
static_assert(sizeof(u64) == 8);
static_assert(sizeof(void*) == 8);

struct MilitaryStance; // GUESS: resolved military stance object

struct ScopeObject { // GUESS: tagged scope reference
    u16 typeTag; // +0x00 // GUESS: scope type identifier
    u8 pad02[6];
    u32 objectId; // +0x08 // GUESS: scoped object identifier
};

static_assert(__builtin_offsetof(ScopeObject, typeTag) == 0x00);
static_assert(__builtin_offsetof(ScopeObject, objectId) == 0x08);

struct EffectContext { // GUESS: effect execution context
    const ScopeObject* currentScope; // +0x00 // GUESS: active target scope
};

static_assert(__builtin_offsetof(EffectContext, currentScope) == 0x00);

struct EffectMetadata { // GUESS: effect evaluation metadata
    u8 unknown_00[0x40];
};

struct StanceExpression { // GUESS: military stance target expression
    u8 unknown_00[8];
};

struct CSetCountryMilitaryStanceEffect {
    u8 pad00[0x10];
    EffectMetadata evalMeta; // +0x10 // GUESS: effect evaluation metadata
    StanceExpression stanceExpr; // +0x50 // GUESS: target stance expression
};

static_assert(__builtin_offsetof(CSetCountryMilitaryStanceEffect, evalMeta) == 0x10);
static_assert(__builtin_offsetof(CSetCountryMilitaryStanceEffect, stanceExpr) == 0x50);

struct alignas(8) StanceRef { // GUESS: intermediate military stance reference
    u8 unknown_00[0x10];
};

static_assert(sizeof(StanceRef) == 0x10);
static_assert(alignof(StanceRef) == 8);

struct CountryMilitary { // GUESS: country military state
    u8 pad0000[0x0D88];
    MilitaryStance* militaryStance; // +0x0D88 // GUESS: active military stance
};

static_assert(__builtin_offsetof(CountryMilitary, militaryStance) == 0x0D88);

struct Country { // GUESS: country state object
    u8 pad0000[0x4E20];
    CountryMilitary* military; // +0x4E20 // GUESS: country military subobject
};

static_assert(__builtin_offsetof(Country, military) == 0x4E20);

extern "C" EU5_ABI Country* Country_ResolveById2(const u32* countryId); // GUESS: resolves country by identifier
extern "C" EU5_ABI void ScopeExpression_Evaluate( // GUESS: evaluates stance expression into reference
    StanceExpression* expr,
    StanceRef* outStanceRef,
    EffectContext* context,
    EffectMetadata* evalMeta,
    u32 flags0,
    u32 flags1);
extern "C" EU5_ABI MilitaryStance* ResolveMilitaryStance(const StanceRef* stanceRef); // GUESS: resolves military stance from reference

extern "C" EU5_ABI void SetCountryMilitaryStanceEffect_Execute( // GUESS: executes set country military stance effect
    CSetCountryMilitaryStanceEffect* self,
    EffectContext* context);
