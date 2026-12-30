#pragma once
#include "../common/abi.h"

struct ElseBranchObject { // GUESS: fallback effect branch object
    void** vtable; // +0x00 // GUESS: virtual function table pointer
};

struct CIfEffect {
    char pad00[0x20];
    void** childEffects; // +0x20 // GUESS: array of child effect pointers
    char pad28[0x04];
    int childEffectCount; // +0x2C // GUESS: number of child effects
    char pad30[0x10];
    char conditionTrigger[0x1A8]; // +0x40 // GUESS: inline condition trigger data
    ElseBranchObject* elseBranch; // +0x1E8 // GUESS: fallback branch executed when condition is false
};

static_assert(__builtin_offsetof(CIfEffect, childEffects) == 0x20);
static_assert(__builtin_offsetof(CIfEffect, childEffectCount) == 0x2C);
static_assert(__builtin_offsetof(CIfEffect, conditionTrigger) == 0x40);
static_assert(__builtin_offsetof(CIfEffect, elseBranch) == 0x1E8);

using ExecuteElseFn = void (EU5_ABI *)(ElseBranchObject* self, void* context); // GUESS: executes fallback branch

extern "C" bool EU5_ABI Trigger_Evaluate(void* trigger, void* context, int flags); // GUESS: evaluates effect condition trigger
extern "C" void EU5_ABI Effect_Execute(void* effect, void* context); // GUESS: executes a child effect

extern "C" void EU5_ABI IfEffect_Execute(CIfEffect* self, void* context); // GUESS: executes conditional effect branch or else branch
