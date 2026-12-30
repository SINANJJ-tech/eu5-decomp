#pragma once
#include "../common/abi.h"

struct PolicyObject; // GUESS: target goods or policy object

struct PolicyObjectVtable { // GUESS: vtable for PolicyObject
    bool (EU5_ABI *isValid)(PolicyObject* self); // +0x00 // GUESS: checks whether the resolved object is valid
};

struct PolicyObject {
    PolicyObjectVtable* vtable; // +0x00 // GUESS: pointer to virtual function table
};

struct EffectContext { // GUESS: 16-byte evaluation buffer passed to scope helpers
    int targetId; // +0x00 // GUESS: 32-bit scope identifier
    char pad0[12];
};

struct GoodsTradeScopeData { // GUESS: tagged scope value descriptor
    unsigned short tag; // +0x00 // GUESS: scope type tag
    char pad0[6];
    int targetId; // +0x08 // GUESS: 32-bit identifier when tag matches
};

struct CRemoveGoodsTradePolicyEffect {
    char pad0[0x10];
    char unknown_0x10[0x40]; // +0x10
    char unknown_0x50[0x10]; // +0x50
};

extern "C" EU5_ABI unsigned long long Country_ResolveById2(EffectContext* context); // GUESS: resolves target handle from context
extern "C" EU5_ABI void ScopeExpression_Evaluate(void* targetEvaluator, EffectContext* context, GoodsTradeScopeData** scopeDataPtr, void* targetContext, unsigned long long arg5, unsigned long long arg6); // GUESS: evaluates effect target into context
extern "C" EU5_ABI PolicyObject* ResolvePolicyObject(EffectContext* context); // GUESS: resolves policy object from context
extern "C" EU5_ABI unsigned long long RemoveGoodsTradePolicy(unsigned long long targetHandle, PolicyObject* policyObject, void* unusedArg); // GUESS: removes the goods trade policy from the target

extern "C" EU5_ABI unsigned long long RemoveGoodsTradePolicyEffect_Execute(CRemoveGoodsTradePolicyEffect* effect, GoodsTradeScopeData** scopeDataPtr); // GUESS: executes the remove goods trade policy effect
