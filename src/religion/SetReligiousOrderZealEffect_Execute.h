#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(unsigned short) == 2);
static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(long long) == 8);
static_assert(sizeof(unsigned long long) == 8);
static_assert(sizeof(void*) == 8);

constexpr unsigned short kReligiousOrderScopeType = 0x8Au; // GUESS: scope type tag for a religious order
constexpr unsigned int kInvalidReligiousOrderId = 0xFFFFFFFFu; // GUESS: sentinel for an invalid religious order ID

struct ReligiousOrder; // GUESS: target religious order entity

struct ZealValue { // GUESS: evaluated 64-bit zeal value
    long long raw; // +0x00 GUESS: raw numeric representation
};
static_assert(sizeof(ZealValue) == 8);

struct ScopeTarget { // GUESS: typed scope object reference
    unsigned short typeTag; // +0x00 GUESS: discriminator for scope target kind
    unsigned char pad_02[6];
    unsigned int objectId; // +0x08 GUESS: target object identifier
};
static_assert(__builtin_offsetof(ScopeTarget, typeTag) == 0x00);
static_assert(__builtin_offsetof(ScopeTarget, objectId) == 0x08);

struct EffectContext { // GUESS: execution context for an effect
    const ScopeTarget* targetScope; // +0x00 GUESS: active scope target
    unsigned char pad_08[0x20];
    void* evalState; // +0x28 GUESS: evaluation state pointer or handle
};
static_assert(__builtin_offsetof(EffectContext, targetScope) == 0x00);
static_assert(__builtin_offsetof(EffectContext, evalState) == 0x28);

struct EffectMetadata { // GUESS: opaque effect metadata subobject
    unsigned char unknown_00;
};

struct ZealExpression { // GUESS: opaque script expression for zeal value
    unsigned char unknown_00;
};

struct CSetReligiousOrderZealEffect {
    unsigned char pad_00[0x10];
    EffectMetadata metadata; // +0x10 GUESS: effect metadata passed to evaluator
    unsigned char pad_11[0x2F];
    ZealExpression zealExpression; // +0x40 GUESS: expression evaluated for new zeal
};
static_assert(__builtin_offsetof(CSetReligiousOrderZealEffect, metadata) == 0x10);
static_assert(__builtin_offsetof(CSetReligiousOrderZealEffect, zealExpression) == 0x40);

extern "C" EU5_ABI ReligiousOrder* ResolveReligiousOrder(const unsigned int* orderId); // GUESS: resolves religious order ID to object
extern "C" EU5_ABI void ValueExpression_Evaluate( // GUESS: evaluates zeal expression into value
    const ZealExpression* expression,
    ZealValue* outValue,
    EffectContext* context,
    void* evalState,
    const EffectMetadata* metadata);
extern "C" EU5_ABI void SetReligiousOrderZeal(ReligiousOrder* order, ZealValue zeal); // GUESS: assigns zeal value to religious order

extern "C" EU5_ABI void SetReligiousOrderZealEffect_Execute( // GUESS: executes set religious order zeal effect
    CSetReligiousOrderZealEffect* effect,
    EffectContext* context);
