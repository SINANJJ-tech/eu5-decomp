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

struct ScopeValue { // GUESS: tagged scope reference
    u16 typeTag; // +0x00 GUESS: scope type discriminator
    u8 pad02[6];
    u32 id; // +0x08 GUESS: scope object identifier
    u8 pad0c[4];
};

static_assert(__builtin_offsetof(ScopeValue, typeTag) == 0x00);
static_assert(__builtin_offsetof(ScopeValue, id) == 0x08);
static_assert(sizeof(ScopeValue) == 0x10);

struct EffectContext { // GUESS: effect execution context
    const ScopeValue* currentScope; // +0x00 GUESS: active scope value
};

static_assert(__builtin_offsetof(EffectContext, currentScope) == 0x00);

struct EffectMetadata { // GUESS: opaque effect metadata block
    u8 unknown_00[0x40];
};

static_assert(sizeof(EffectMetadata) == 0x40);

struct TargetExpression { // GUESS: script expression resolving to a scope
    u8 unknown_00[0x88];
};

static_assert(sizeof(TargetExpression) == 0x88);

struct CAddAdditionalMigrationEffect {
    u8 pad00[0x10];
    EffectMetadata metadata; // +0x10 GUESS: effect evaluation metadata
    TargetExpression firstTargetExpr; // +0x50 GUESS: expression for first migration parameter
    TargetExpression secondTargetExpr; // +0xD8 GUESS: expression for second migration parameter
};

static_assert(__builtin_offsetof(CAddAdditionalMigrationEffect, metadata) == 0x10);
static_assert(__builtin_offsetof(CAddAdditionalMigrationEffect, firstTargetExpr) == 0x50);
static_assert(__builtin_offsetof(CAddAdditionalMigrationEffect, secondTargetExpr) == 0xD8);
static_assert(sizeof(CAddAdditionalMigrationEffect) == 0x160);

struct TargetScopeObject; // GUESS: resolved migration target object

struct SecondScopeObject { // GUESS: resolved object supplying migration value
    u8 pad00[0x08];
    u32 unknown_08; // +0x08
};

static_assert(__builtin_offsetof(SecondScopeObject, unknown_08) == 0x08);

struct ThirdScopeObject; // GUESS: resolved object passed to migration handler

extern "C" EU5_ABI TargetScopeObject* ResolveTargetScope(const u32* scopeId); // GUESS: resolves target scope object by id

extern "C" EU5_ABI void ScopeExpression_Evaluate( // GUESS: evaluates target expression into a scope value
    TargetExpression* expr,
    ScopeValue* outScope,
    EffectContext* context,
    EffectMetadata* metadata,
    u32 flagA,
    u32 flagB);

extern "C" EU5_ABI SecondScopeObject* ResolveSecondScope(const u32* scopeId); // GUESS: resolves second scope object by id
extern "C" EU5_ABI ThirdScopeObject* CabinetAction_ResolveById(const u32* scopeId); // GUESS: resolves third scope object by id

extern "C" EU5_ABI void ApplyAdditionalMigration( // GUESS: applies additional migration to target
    TargetScopeObject* target,
    u32 secondValue,
    ThirdScopeObject* thirdObj);

extern "C" EU5_ABI void AddAdditionalMigrationEffect_Execute( // GUESS: executes the additional migration effect
    CAddAdditionalMigrationEffect* self,
    EffectContext* context);
