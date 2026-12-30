#pragma once
#include "../common/abi.h"

static_assert(sizeof(bool) == 1);
static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(unsigned short) == 2);
static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(long long) == 8);
static_assert(sizeof(void*) == 8);

struct ScopeValue { // GUESS: tagged script scope value
    unsigned short scopeType; // +0x00 GUESS: scope type identifier
    unsigned char pad02[0x06];
    unsigned int objectId; // +0x08 GUESS: target object identifier
};
static_assert(__builtin_offsetof(ScopeValue, scopeType) == 0x00);
static_assert(__builtin_offsetof(ScopeValue, objectId) == 0x08);

struct EffectContext { // GUESS: effect execution context
    ScopeValue* currentScope; // +0x00 GUESS: active scope value
    unsigned char pad08[0x20];
    void* extraContext; // +0x28 GUESS: secondary evaluation context pointer
};
static_assert(__builtin_offsetof(EffectContext, currentScope) == 0x00);
static_assert(__builtin_offsetof(EffectContext, extraContext) == 0x28);

struct EffectSourceInfo { // GUESS: opaque effect source metadata
    unsigned char unknown_00; // +0x00
};

struct ProgressValueExpr { // GUESS: opaque progress value expression
    unsigned char unknown_00; // +0x00
};

struct CAddReligiousFocusProgressEffect {
    unsigned char pad00[0x10];
    EffectSourceInfo sourceInfo; // +0x10 GUESS: effect source metadata
    unsigned char pad11[0x2F];
    ProgressValueExpr progressExpr; // +0x40 GUESS: progress delta expression
};
static_assert(__builtin_offsetof(CAddReligiousFocusProgressEffect, sourceInfo) == 0x10);
static_assert(__builtin_offsetof(CAddReligiousFocusProgressEffect, progressExpr) == 0x40);

struct SecondaryUpdateTarget { // GUESS: opaque secondary update subobject
    unsigned char unknown_00; // +0x00
};

struct ReligiousFocusState { // GUESS: opaque religious focus component
    unsigned char unknown_00; // +0x00
};

struct TargetEntity { // GUESS: target entity owning religious focus state
    unsigned char pad0000[0x2860];
    SecondaryUpdateTarget secondaryUpdateTarget; // +0x2860 GUESS: secondary update subobject
    unsigned char pad2861[0x228F];
    ReligiousFocusState religiousFocus; // +0x4AF0 GUESS: religious focus component
    unsigned char pad4AF1[0x177B];
    unsigned char useSecondaryUpdate; // +0x626C GUESS: non-zero selects secondary update path
};
static_assert(__builtin_offsetof(TargetEntity, secondaryUpdateTarget) == 0x2860);
static_assert(__builtin_offsetof(TargetEntity, religiousFocus) == 0x4AF0);
static_assert(__builtin_offsetof(TargetEntity, useSecondaryUpdate) == 0x626C);

extern "C" EU5_ABI TargetEntity* Country_ResolveById2(const unsigned int* targetId); // GUESS: resolves target entity by ID
extern "C" EU5_ABI void ValueExpression_Evaluate( // GUESS: evaluates progress delta expression
    ProgressValueExpr* expr,
    long long* outProgressDelta,
    EffectContext* context,
    void* extraContext,
    EffectSourceInfo* sourceInfo);
extern "C" EU5_ABI bool AddReligiousFocusProgress( // GUESS: applies delta to religious focus state
    ReligiousFocusState* focusState,
    long long progressDelta);
extern "C" EU5_ABI void UpdateSecondaryTarget( // GUESS: updates secondary target subobject
    SecondaryUpdateTarget* target,
    unsigned int flags);
extern "C" EU5_ABI void UpdateTargetEntity( // GUESS: updates target entity directly
    TargetEntity* target,
    unsigned int flags);

extern "C" EU5_ABI void AddReligiousFocusProgressEffect_Execute( // GUESS: executes religious focus progress effect
    CAddReligiousFocusProgressEffect* effect,
    EffectContext* context);
