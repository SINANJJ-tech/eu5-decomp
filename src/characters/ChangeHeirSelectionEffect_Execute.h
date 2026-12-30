#pragma once
#include "../common/abi.h"

struct Scope { // GUESS: tagged scope reference
    unsigned short typeTag; // +0x00 // GUESS: scope type tag
    unsigned char pad02[0x06];
    unsigned int objectId;  // +0x08 // GUESS: target object ID
};

static_assert(__builtin_offsetof(Scope, typeTag) == 0x00);
static_assert(__builtin_offsetof(Scope, objectId) == 0x08);

struct EffectContext { // GUESS: effect execution context
    Scope* scope; // +0x00 // GUESS: current target scope
};

static_assert(__builtin_offsetof(EffectContext, scope) == 0x00);

struct EffectContextData { // GUESS: effect metadata subobject
    unsigned char unknown_00[0x40];
};

struct HeirSelectionQuery { // GUESS: heir selection query subobject
    unsigned char unknown_00[1];
};

struct CChangeHeirSelectionEffect {
    unsigned char pad00[0x10];
    EffectContextData contextData;         // +0x10 // GUESS: effect metadata subobject
    HeirSelectionQuery heirSelectionQuery; // +0x50 // GUESS: heir selection query expression
};

static_assert(__builtin_offsetof(CChangeHeirSelectionEffect, contextData) == 0x10);
static_assert(__builtin_offsetof(CChangeHeirSelectionEffect, heirSelectionQuery) == 0x50);

struct alignas(8) HeirSelectionRef { // GUESS: evaluated heir selection reference
    unsigned char unknown_00[16];
};

struct HeirSelection { // GUESS: resolved heir selection object
    unsigned char unknown_00[1];
};

struct HeirSelectionComponent { // GUESS: country heir selection component
    unsigned char unknown_00[1];
};

struct TargetStateInterface;

struct TargetStateVtable { // GUESS: vtable for TargetStateInterface
    void* unknown_00;                                      // +0x00
    bool (EU5_ABI *isValid)(TargetStateInterface* self);   // +0x08 // GUESS: checks whether target is valid
};

static_assert(__builtin_offsetof(TargetStateVtable, isValid) == 0x08);

struct TargetStateInterface { // GUESS: target validity interface
    const TargetStateVtable* vtable; // +0x00 // GUESS: vtable pointer
};

static_assert(__builtin_offsetof(TargetStateInterface, vtable) == 0x00);

struct TargetCountry { // GUESS: resolved country target
    unsigned char pad00[0x08];
    TargetStateInterface stateInterface;  // +0x08 // GUESS: validity interface subobject
    unsigned char pad10[0x33D0];
    HeirSelectionComponent heirSelection; // +0x33E0 // GUESS: country heir selection component
};

static_assert(__builtin_offsetof(TargetCountry, stateInterface) == 0x08);
static_assert(__builtin_offsetof(TargetCountry, heirSelection) == 0x33E0);

extern "C" HeirSelectionComponent* const gFallbackGovernment; // GUESS: fallback heir selection component pointer

extern "C" EU5_ABI TargetCountry* Country_ResolveById2(const unsigned int* targetId); // GUESS: looks up target country by ID
extern "C" EU5_ABI void ScopeExpression_Evaluate(
    HeirSelectionQuery* query,
    HeirSelectionRef* outRef,
    EffectContext* context,
    EffectContextData* contextData,
    unsigned int flagsA,
    unsigned int flagsB
); // GUESS: evaluates heir selection query into a reference
extern "C" EU5_ABI HeirSelection* ResolveHeirSelection(HeirSelectionRef* ref); // GUESS: resolves heir selection reference to an object
extern "C" EU5_ABI void ApplyHeirSelection(
    HeirSelectionComponent* component,
    HeirSelection* heirSelection,
    bool forceOrNotify
); // GUESS: applies heir selection to target component

extern "C" EU5_ABI void ChangeHeirSelectionEffect_Execute(
    CChangeHeirSelectionEffect* self,
    EffectContext* context
); // GUESS: evaluates and applies heir selection to the target country
