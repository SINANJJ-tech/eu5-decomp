#pragma once
#include "../common/abi.h"

struct ScopeValue { // GUESS: tagged scope value
    unsigned short type; // +0x00 // GUESS: scope type tag
    unsigned short flags; // +0x02 // GUESS: scope flags
    unsigned char pad04[4];
    unsigned long long data; // +0x08 // GUESS: 32-bit object ID payload
};

static_assert(sizeof(ScopeValue) == 0x10);
static_assert(__builtin_offsetof(ScopeValue, type) == 0x00);
static_assert(__builtin_offsetof(ScopeValue, flags) == 0x02);
static_assert(__builtin_offsetof(ScopeValue, data) == 0x08);

struct EventScopeContext { // GUESS: active event scope context
    const ScopeValue* currentScope; // +0x00 // GUESS: pointer to current scope value
};

static_assert(__builtin_offsetof(EventScopeContext, currentScope) == 0x00);

struct EffectSourceInfo { // GUESS: effect source metadata
    unsigned char unknown_00[8];
};

struct TargetScopeExpr { // GUESS: target scope expression
    unsigned char unknown_00[8];
};

struct CChangePopAllegianceEffect {
    unsigned char pad00[0x10];
    EffectSourceInfo sourceInfo; // +0x10 // GUESS: source metadata passed to target evaluator
    unsigned char pad18[0x38];
    TargetScopeExpr targetExpr; // +0x50 // GUESS: allegiance target expression
};

static_assert(__builtin_offsetof(CChangePopAllegianceEffect, sourceInfo) == 0x10);
static_assert(__builtin_offsetof(CChangePopAllegianceEffect, targetExpr) == 0x50);

struct PopObject; // GUESS: pop entity object

struct PopObjectVTable { // GUESS: virtual method table for pop object
    const void* unknown_00;
    unsigned char (EU5_ABI *isValid)(PopObject* self); // +0x08 // GUESS: returns nonzero if pop is valid
};

static_assert(__builtin_offsetof(PopObjectVTable, isValid) == 0x08);

struct PopObject { // GUESS: pop entity object
    const PopObjectVTable* vtable; // +0x00 // GUESS: virtual method table pointer
    unsigned int id; // +0x08 // GUESS: 32-bit pop object ID
    unsigned char pad0c[4];
};

static_assert(__builtin_offsetof(PopObject, vtable) == 0x00);
static_assert(__builtin_offsetof(PopObject, id) == 0x08);

struct AllegianceTargetObject; // GUESS: allegiance target entity object

struct AllegianceTargetVTable { // GUESS: virtual method table for allegiance target
    const void* unknown_00;
    unsigned char (EU5_ABI *isValid)(AllegianceTargetObject* self); // +0x08 // GUESS: returns nonzero if target is valid
};

static_assert(__builtin_offsetof(AllegianceTargetVTable, isValid) == 0x08);

struct AllegianceTargetObject { // GUESS: allegiance target entity object
    const AllegianceTargetVTable* vtable; // +0x00 // GUESS: virtual method table pointer
    unsigned int id; // +0x08 // GUESS: 32-bit target object ID
    unsigned char pad0c[4];
};

static_assert(__builtin_offsetof(AllegianceTargetObject, vtable) == 0x00);
static_assert(__builtin_offsetof(AllegianceTargetObject, id) == 0x08);

struct EffectVisitor; // GUESS: effect relation visitor

struct EffectVisitorVTable { // GUESS: virtual method table for effect visitor
    const void* unknown_00;
    void (EU5_ABI *visitRelation)( // +0x08 // GUESS: visits a source-to-target scope relation
        EffectVisitor* self,
        const ScopeValue* sourceScope,
        const ScopeValue* targetScope,
        unsigned long long unknown_arg4,
        CChangePopAllegianceEffect* effect,
        EventScopeContext* context,
        unsigned long long unknown_arg7,
        unsigned long long unknown_arg8);
};

static_assert(__builtin_offsetof(EffectVisitorVTable, visitRelation) == 0x08);

struct EffectVisitor { // GUESS: effect relation visitor
    const EffectVisitorVTable* vtable; // +0x00 // GUESS: virtual method table pointer
};

static_assert(__builtin_offsetof(EffectVisitor, vtable) == 0x00);

extern "C" EU5_ABI PopObject* Pop_ResolveById(const unsigned int* popId); // GUESS: resolves pop object by ID
extern "C" EU5_ABI void ScopeExpression_Evaluate( // GUESS: evaluates target scope expression into output scope
    TargetScopeExpr* targetExpr,
    ScopeValue* outScope,
    EventScopeContext* context,
    EffectSourceInfo* sourceInfo,
    unsigned int unknown_flag1,
    unsigned int unknown_flag2);
extern "C" EU5_ABI AllegianceTargetObject* Rebel_ResolveById(const unsigned int* targetId); // GUESS: resolves allegiance target object by ID

extern "C" EU5_ABI unsigned char ChangePopAllegianceEffect_VisitRelation( // GUESS: resolves pop and target scopes and reports relation to visitor
    CChangePopAllegianceEffect* effect,
    EventScopeContext* context,
    EffectVisitor* visitor);
