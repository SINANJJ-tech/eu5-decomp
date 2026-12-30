#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(unsigned short) == 2);
static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(unsigned long long) == 8);
static_assert(sizeof(void*) == 8);

struct ScopeValue { // GUESS: tagged script scope value
    unsigned short typeTag; // +0x00 GUESS: scope type tag
    unsigned char pad02[6];
    unsigned int objectId; // +0x08 GUESS: referenced object identifier
    unsigned char pad0C[4];
};
static_assert(sizeof(ScopeValue) == 0x10);
static_assert(__builtin_offsetof(ScopeValue, typeTag) == 0x00);
static_assert(__builtin_offsetof(ScopeValue, objectId) == 0x08);

struct EffectContext { // GUESS: effect execution context
    const ScopeValue* currentScope; // +0x00 GUESS: active scope value
};
static_assert(__builtin_offsetof(EffectContext, currentScope) == 0x00);

struct EffectEvalData { // GUESS: opaque evaluation metadata
    unsigned char unknown_00[0x40]; // +0x00
};

struct TargetExpression { // GUESS: opaque target scope expression
    unsigned char unknown_00[1]; // +0x00
};

struct CJoinReligiousOrderEffect {
    unsigned char pad00[0x10];
    EffectEvalData evalData; // +0x10 GUESS: evaluation metadata
    TargetExpression targetExpr; // +0x50 GUESS: target religious order expression
};
static_assert(__builtin_offsetof(CJoinReligiousOrderEffect, evalData) == 0x10);
static_assert(__builtin_offsetof(CJoinReligiousOrderEffect, targetExpr) == 0x50);

struct PrimaryObject; // GUESS: entity joining a religious order

struct PrimaryObjectVtable { // GUESS: virtual table for primary entity
    void* slot00; // +0x00 GUESS: unused virtual slot
    bool (EU5_ABI *isValid)(PrimaryObject* self); // +0x08 GUESS: returns whether entity is valid
};
static_assert(__builtin_offsetof(PrimaryObjectVtable, isValid) == 0x08);

struct PrimaryObject { // GUESS: entity joining a religious order
    const PrimaryObjectVtable* vtable; // +0x00 GUESS: virtual table pointer
    unsigned int id; // +0x08 GUESS: entity identifier
    unsigned char pad0C[4];
};
static_assert(__builtin_offsetof(PrimaryObject, vtable) == 0x00);
static_assert(__builtin_offsetof(PrimaryObject, id) == 0x08);

struct TargetObject; // GUESS: target religious order object

struct TargetObjectVtable { // GUESS: virtual table for target order
    void* slot00; // +0x00 GUESS: unused virtual slot
    bool (EU5_ABI *isValid)(TargetObject* self); // +0x08 GUESS: returns whether target is valid
};
static_assert(__builtin_offsetof(TargetObjectVtable, isValid) == 0x08);

struct TargetObject { // GUESS: target religious order object
    const TargetObjectVtable* vtable; // +0x00 GUESS: virtual table pointer
};
static_assert(__builtin_offsetof(TargetObject, vtable) == 0x00);

extern "C" EU5_ABI PrimaryObject* Character_ResolveById(const unsigned int* objectId); // GUESS: resolves primary entity by ID
extern "C" EU5_ABI void ScopeExpression_Evaluate( // GUESS: evaluates target religious order scope
    TargetExpression* targetExpr,
    ScopeValue* outScope,
    EffectContext* context,
    EffectEvalData* evalData,
    unsigned int flagArg5,
    unsigned int flagArg6);
extern "C" EU5_ABI TargetObject* ResolveTargetObject(const unsigned int* objectId); // GUESS: resolves target order by ID
extern "C" EU5_ABI void ApplyJoinReligiousOrder( // GUESS: adds primary entity to target order
    TargetObject* target,
    unsigned int primaryId);

extern "C" EU5_ABI void JoinReligiousOrderEffect_Execute( // GUESS: executes join religious order effect
    CJoinReligiousOrderEffect* effect,
    EffectContext* context);
