#pragma once
#include "../common/abi.h"

struct TaggedScopeValue { // GUESS: tagged scope value holding an identifier
    unsigned short tag; // +0x00 GUESS: scope type tag
    char pad0[6]; // +0x02
    int value; // +0x08 GUESS: building identifier
};

struct EffectContext { // GUESS: effect execution context
    TaggedScopeValue* scopeValue; // +0x00 GUESS: target scope value
    char pad0[0x20]; // +0x08
    void* extraContext; // +0x28 GUESS: secondary context pointer
};

struct BuildingState { // GUESS: building object whose subsidised flag is updated
    char pad0[0x68]; // +0x00
    unsigned char subsidised; // +0x68 GUESS: whether the building is subsidised
};

struct CSetBuildingSubsidisedEffect {
    char pad0[0x10]; // +0x00
    void* extraData; // +0x10 GUESS: auxiliary effect parameter
    char pad1[0x28]; // +0x18
    void* subsidisedExpr; // +0x40 GUESS: expression evaluated for subsidised state
};

extern "C" EU5_ABI BuildingState* ResolveBuildingById(int* buildingId); // GUESS: looks up building state by identifier
extern "C" EU5_ABI unsigned char EvaluateSubsidisedFlag(void* subsidisedExpr, EffectContext* context, void* extraContext, void* extraData); // GUESS: evaluates boolean subsidised flag

extern "C" EU5_ABI void SetBuildingSubsidisedEffect_Execute(CSetBuildingSubsidisedEffect* self, EffectContext* context); // GUESS: evaluates and stores building subsidised flag
