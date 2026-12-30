#pragma once
#include "../common/abi.h"

struct EffectMetadata { // GUESS: effect metadata subobject
    unsigned char unknown_00[1];
};

struct TargetExpression { // GUESS: target scope expression subobject
    unsigned char unknown_00[1];
};

struct CDestroyPopEffect {
    unsigned char pad00[0x10];
    EffectMetadata metadata;      // +0x10 // GUESS: effect metadata subobject
    unsigned char pad11[0x3F];
    TargetExpression targetExpr;  // +0x50 // GUESS: target expression subobject
};

static_assert(__builtin_offsetof(CDestroyPopEffect, metadata) == 0x10);
static_assert(__builtin_offsetof(CDestroyPopEffect, targetExpr) == 0x50);

struct EffectContext { // GUESS: effect execution context
    void* primaryState; // +0x00 // GUESS: primary execution state pointer
};

static_assert(__builtin_offsetof(EffectContext, primaryState) == 0x00);

struct ScopeValue { // GUESS: tagged scope value
    unsigned short scopeType;   // +0x00 // GUESS: scope type tag
    unsigned short flags;       // +0x02 // GUESS: scope value flags
    unsigned char pad04[0x04];
    unsigned long long payload; // +0x08 // GUESS: scope payload holding pop ID
};

static_assert(sizeof(ScopeValue) == 0x10);
static_assert(__builtin_offsetof(ScopeValue, scopeType) == 0x00);
static_assert(__builtin_offsetof(ScopeValue, flags) == 0x02);
static_assert(__builtin_offsetof(ScopeValue, payload) == 0x08);

struct PopEntry { // GUESS: resolved pop lookup entry
    unsigned char pad00[0x08];
    unsigned int popHandle; // +0x08 // GUESS: resolved pop handle
};

static_assert(__builtin_offsetof(PopEntry, popHandle) == 0x08);

struct EffectVisitor;

struct EffectVisitorVtable { // GUESS: vtable for EffectVisitor
    void* unknown_00; // +0x00
    void (EU5_ABI *visit)(
        EffectVisitor* self,
        void* primaryState,
        const ScopeValue* targetScope,
        const void* unknownArg4,
        CDestroyPopEffect* effect,
        EffectContext* context,
        const void* unknownArg7,
        const void* unknownArg8
    ); // +0x08 // GUESS: visits resolved target scope
};

static_assert(__builtin_offsetof(EffectVisitorVtable, visit) == 0x08);

struct EffectVisitor { // GUESS: visitor receiving resolved effect targets
    const EffectVisitorVtable* vtable; // +0x00 // GUESS: vtable pointer
};

static_assert(__builtin_offsetof(EffectVisitor, vtable) == 0x00);

extern "C" EU5_ABI void ScopeExpression_Evaluate(
    TargetExpression* targetExpr,
    ScopeValue* outResult,
    EffectContext* context,
    EffectMetadata* metadata,
    unsigned int unknownArg5,
    unsigned int unknownArg6
); // GUESS: evaluates target expression into a scope value

extern "C" EU5_ABI const PopEntry* LookupPop(const unsigned int* popId); // GUESS: looks up a pop entry by ID

extern "C" EU5_ABI unsigned char DestroyPopEffect_VisitTarget(
    CDestroyPopEffect* self,
    EffectContext* context,
    EffectVisitor* visitor
); // GUESS: resolves target pop and dispatches it to visitor
