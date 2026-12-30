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

struct ScopeValue { // GUESS: tagged scope value
    u32 typeTag; // +0x00 GUESS: scope type tag
    u32 pad_04;
    u64 payload; // +0x08 GUESS: object identifier payload
};

static_assert(sizeof(ScopeValue) == 0x10);
static_assert(__builtin_offsetof(ScopeValue, typeTag) == 0x00);
static_assert(__builtin_offsetof(ScopeValue, payload) == 0x08);

struct ScopeContext { // GUESS: current script scope context
    const ScopeValue* currentScope; // +0x00 GUESS: pointer to root or current scope value
};

static_assert(__builtin_offsetof(ScopeContext, currentScope) == 0x00);

struct EffectContextSubobject { // GUESS: opaque effect context subobject
    u8 unknown_00[1];
};

struct TargetScopeEvaluator { // GUESS: opaque target scope evaluator subobject
    u8 unknown_00[1];
};

struct CHireMercenaryEffect {
    u8 pad_00[0x10];
    EffectContextSubobject contextInfo; // +0x10 GUESS: effect source or context metadata
    u8 pad_11[0x3F];
    TargetScopeEvaluator targetEvaluator; // +0x50 GUESS: target mercenary scope evaluator
};

static_assert(__builtin_offsetof(CHireMercenaryEffect, contextInfo) == 0x10);
static_assert(__builtin_offsetof(CHireMercenaryEffect, targetEvaluator) == 0x50);

struct HirerValidatableSubobject; // GUESS: embedded validatable interface of hirer object

struct HirerValidatableVtable { // GUESS: virtual method table for hirer validity interface
    const void* unknown_00; // +0x00
    bool (EU5_ABI *isValid)(const HirerValidatableSubobject* self); // +0x08 GUESS: returns whether the hirer object is valid
};

static_assert(__builtin_offsetof(HirerValidatableVtable, isValid) == 0x08);

struct HirerValidatableSubobject { // GUESS: embedded validatable interface of hirer object
    const HirerValidatableVtable* vtable; // +0x00 GUESS: virtual method table pointer
};

static_assert(sizeof(HirerValidatableSubobject) == 0x08);
static_assert(__builtin_offsetof(HirerValidatableSubobject, vtable) == 0x00);

struct HirerObject { // GUESS: country or hirer game object
    u8 pad_00[0x08];
    HirerValidatableSubobject validatable; // +0x08 GUESS: embedded validity interface
    u32 id; // +0x10 GUESS: hirer object identifier
};

static_assert(__builtin_offsetof(HirerObject, validatable) == 0x08);
static_assert(__builtin_offsetof(HirerObject, id) == 0x10);

struct MercenaryObject; // GUESS: mercenary game object

struct MercenaryVtable { // GUESS: virtual method table for mercenary object
    const void* unknown_00; // +0x00
    bool (EU5_ABI *isValid)(const MercenaryObject* self); // +0x08 GUESS: returns whether the mercenary object is valid
};

static_assert(__builtin_offsetof(MercenaryVtable, isValid) == 0x08);

struct MercenaryObject { // GUESS: mercenary game object
    const MercenaryVtable* vtable; // +0x00 GUESS: virtual method table pointer
    u32 id; // +0x08 GUESS: mercenary object identifier
};

static_assert(__builtin_offsetof(MercenaryObject, vtable) == 0x00);
static_assert(__builtin_offsetof(MercenaryObject, id) == 0x08);

struct EffectSink; // GUESS: effect dispatch receiver

struct EffectSinkVtable { // GUESS: virtual method table for effect sink
    const void* unknown_00; // +0x00
    void (EU5_ABI *dispatch)(
        EffectSink* self,
        const ScopeValue* hirerScope,
        const ScopeValue* mercenaryScope,
        u64 unknownArg4,
        CHireMercenaryEffect* effect,
        ScopeContext* scopeContext,
        u64 unknownArg7,
        u64 unknownArg8); // +0x08 GUESS: dispatches hire mercenary effect to sink
};

static_assert(__builtin_offsetof(EffectSinkVtable, dispatch) == 0x08);

struct EffectSink { // GUESS: effect dispatch receiver
    const EffectSinkVtable* vtable; // +0x00 GUESS: virtual method table pointer
};

static_assert(__builtin_offsetof(EffectSink, vtable) == 0x00);

extern "C" EU5_ABI void ScopeExpression_Evaluate(
    TargetScopeEvaluator* evaluator,
    ScopeValue* outScope,
    ScopeContext* scopeContext,
    EffectContextSubobject* contextInfo,
    u32 flagA,
    u32 flagB); // GUESS: evaluates target scope expression
extern "C" EU5_ABI MercenaryObject* LookupMercenaryById(const u32* mercenaryId); // GUESS: resolves mercenary object from id
extern "C" EU5_ABI HirerObject* Country_ResolveById2(const u32* hirerId); // GUESS: resolves hirer object from id

extern "C" EU5_ABI bool HireMercenaryEffect_Dispatch(
    CHireMercenaryEffect* self,
    ScopeContext* scopeContext,
    EffectSink* sink); // GUESS: resolves hirer and mercenary scopes and dispatches effect
