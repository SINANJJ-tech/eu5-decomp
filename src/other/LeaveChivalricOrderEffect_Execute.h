#pragma once
#include "../common/abi.h"

struct CLeaveChivalricOrderEffect;

struct EffectRequest { // GUESS: scope or request descriptor passed to the effect
    unsigned short kind; // +0x00 // GUESS: request type code
    unsigned short pad02;
    unsigned int pad04;
    int value; // +0x08 // GUESS: target identifier when kind matches
};

struct OrderLookupArg { // GUESS: argument block passed to context resolution
    int value; // +0x00 // GUESS: target identifier
};

struct EffectTarget; // GUESS: target object owning chivalric order membership

using CanLeaveOrderFn = bool (EU5_ABI *)(EffectTarget* self); // GUESS: virtual check for whether the target can leave

struct EffectTargetVTable { // GUESS: virtual method table for EffectTarget
    void* unknown_00; // +0x00
    CanLeaveOrderFn canLeaveOrder; // +0x08 // GUESS: checks whether the target can leave the order
};

struct EffectTarget { // GUESS: target object owning chivalric order membership
    EffectTargetVTable* vtable; // +0x00 // GUESS: virtual table pointer
    unsigned char pad08[0x150];
    void* chivalricOrder; // +0x158 // GUESS: pointer to the target's chivalric order
};

struct Character { // GUESS: resolved context for the chivalric order effect
    unsigned char pad00[0x190];
    EffectTarget* target; // +0x190 // GUESS: target object affected by the effect
};

static_assert(__builtin_offsetof(EffectRequest, value) == 0x8);
static_assert(__builtin_offsetof(EffectTargetVTable, canLeaveOrder) == 0x8);
static_assert(__builtin_offsetof(EffectTarget, chivalricOrder) == 0x158);
static_assert(__builtin_offsetof(Character, target) == 0x190);

extern "C" Character* EU5_ABI Character_ResolveById(OrderLookupArg* arg); // GUESS: resolves the character
extern "C" void* EU5_ABI NotifyCharacterStateChanged(Character* context, unsigned int code); // GUESS: notifies the character after updating the target
extern "C" void* gDefaultChivalricOrder; // GUESS: default or empty chivalric order pointer
extern "C" EffectTarget* gFallbackCharacterStats; // GUESS: fallback target used if context target becomes null

extern "C" void EU5_ABI LeaveChivalricOrderEffect_Execute(CLeaveChivalricOrderEffect* self, EffectRequest** requestPtr); // GUESS: executes the leave chivalric order effect
