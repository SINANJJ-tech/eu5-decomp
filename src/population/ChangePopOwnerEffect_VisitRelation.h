#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(unsigned short) == 2);
static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(unsigned long long) == 8);
static_assert(sizeof(void*) == 8);

struct ScopeObject { // GUESS: tagged scope value
    unsigned short type; // +0x00 // GUESS: scope type tag
    unsigned short flags; // +0x02 // GUESS: scope flags
    unsigned int pad04;
    unsigned long long value; // +0x08 // GUESS: entity ID payload
};

static_assert(sizeof(ScopeObject) == 0x10);
static_assert(__builtin_offsetof(ScopeObject, type) == 0x00);
static_assert(__builtin_offsetof(ScopeObject, flags) == 0x02);
static_assert(__builtin_offsetof(ScopeObject, value) == 0x08);

struct ScopeContext { // GUESS: active scope evaluation context
    ScopeObject* currentScope; // +0x00 // GUESS: pointer to active scope object
};

static_assert(__builtin_offsetof(ScopeContext, currentScope) == 0x00);

struct SourceInfo { // GUESS: effect source metadata
    unsigned char unknown_00[0x40];
};

static_assert(sizeof(SourceInfo) == 0x40);

struct TargetExpression { // GUESS: target owner scope expression
    unsigned char pad00[0x0C];
    unsigned int hasTarget; // +0x0C // GUESS: nonzero when dynamic target expression is present
};

static_assert(sizeof(TargetExpression) == 0x10);
static_assert(__builtin_offsetof(TargetExpression, hasTarget) == 0x0C);

struct CChangePopOwnerEffect {
    unsigned char pad00[0x10];
    SourceInfo sourceInfo; // +0x10 // GUESS: source metadata passed to target evaluator
    TargetExpression targetExpr; // +0x50 // GUESS: target owner expression
};

static_assert(__builtin_offsetof(CChangePopOwnerEffect, sourceInfo) == 0x10);
static_assert(__builtin_offsetof(CChangePopOwnerEffect, targetExpr) == 0x50);
static_assert(
    __builtin_offsetof(CChangePopOwnerEffect, targetExpr) +
        __builtin_offsetof(TargetExpression, hasTarget) ==
    0x5C);

struct ValidatableBase; // GUESS: common base for validatable entities

struct ValidatableVTable { // GUESS: virtual method table for validatable entity
    void* unknown_00;
    unsigned char (EU5_ABI *isValid)(ValidatableBase* self); // +0x08 // GUESS: returns nonzero if entity is valid
};

static_assert(__builtin_offsetof(ValidatableVTable, isValid) == 0x08);

struct ValidatableBase { // GUESS: common base for validatable entities
    const ValidatableVTable* vtable; // +0x00 // GUESS: virtual method table pointer
    unsigned int id; // +0x08 // GUESS: 32-bit entity ID
    unsigned int pad0c;
};

static_assert(sizeof(ValidatableBase) == 0x10);
static_assert(__builtin_offsetof(ValidatableBase, vtable) == 0x00);
static_assert(__builtin_offsetof(ValidatableBase, id) == 0x08);

struct PopObject { // GUESS: pop entity object
    ValidatableBase base; // +0x00 // GUESS: validatable entity base
};

static_assert(__builtin_offsetof(PopObject, base) == 0x00);
static_assert(
    __builtin_offsetof(PopObject, base) + __builtin_offsetof(ValidatableBase, id) ==
    0x08);

struct TargetOwner { // GUESS: target owner entity object
    unsigned char pad00[0x08];
    ValidatableBase base; // +0x08 // GUESS: secondary validatable entity base
};

static_assert(__builtin_offsetof(TargetOwner, base) == 0x08);
static_assert(
    __builtin_offsetof(TargetOwner, base) +
        __builtin_offsetof(ValidatableBase, id) ==
    0x10);

struct EffectVisitor; // GUESS: effect relation visitor

struct EffectVisitorVTable { // GUESS: virtual method table for effect visitor
    void* unknown_00;
    void (EU5_ABI *visit)( // +0x08 // GUESS: visits pop-to-target-owner relation
        EffectVisitor* self,
        const ScopeObject* popScope,
        const ScopeObject* targetScope,
        const void* unknown_arg4,
        CChangePopOwnerEffect* effect,
        ScopeContext* context,
        const void* unknown_arg7,
        const void* unknown_arg8);
};

static_assert(__builtin_offsetof(EffectVisitorVTable, visit) == 0x08);

struct EffectVisitor { // GUESS: effect relation visitor
    const EffectVisitorVTable* vtable; // +0x00 // GUESS: virtual method table pointer
};

static_assert(__builtin_offsetof(EffectVisitor, vtable) == 0x00);

extern "C" EU5_ABI PopObject* Pop_ResolveById(const unsigned int* popId); // GUESS: resolves pop object by ID
extern "C" EU5_ABI void ScopeExpression_Evaluate( // GUESS: evaluates target owner expression into output scope
    TargetExpression* targetExpr,
    ScopeObject* outScope,
    ScopeContext* context,
    SourceInfo* sourceInfo,
    unsigned int unknown_flagA,
    unsigned int unknown_flagB);
extern "C" EU5_ABI TargetOwner* Country_ResolveById(const unsigned int* ownerId); // GUESS: resolves target owner object by ID

extern "C" EU5_ABI unsigned char ChangePopOwnerEffect_VisitRelation( // GUESS: resolves pop and target owner scopes and reports relation to visitor
    CChangePopOwnerEffect* effect,
    ScopeContext* context,
    EffectVisitor* visitor);
