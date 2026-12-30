#pragma once
#include "../common/abi.h"

constexpr unsigned int kUnknownKey515 = 0x515u;
constexpr unsigned int kUnknownKey3277 = 0x3277u;

struct EffectContext; // GUESS: opaque context passed through property dispatch
struct CMakeUnitAvailableForHireEffect;

struct MemberAt40 { // GUESS: subobject at +0x40
    unsigned char unknown00[1];
};

struct MemberAt100 { // GUESS: subobject at +0x100
    unsigned char unknown00[1];
};

struct MakeUnitAvailableForHireEffectVtable { // GUESS: virtual method table for CMakeUnitAvailableForHireEffect
    void* unknown00[7];
    unsigned int (EU5_ABI *getFallbackValue)(
        CMakeUnitAvailableForHireEffect* effect,
        EffectContext* context,
        unsigned int key); // +0x38 GUESS: computes fallback value for unrecognized keys
};

struct CMakeUnitAvailableForHireEffect {
    const MakeUnitAvailableForHireEffectVtable* vtable; // +0x00 GUESS: pointer to effect vtable
    unsigned char pad08[0x38];
    MemberAt40 member40; // +0x40 GUESS: subobject handled for key 0x3277
    unsigned char pad41[0xBF];
    MemberAt100 member100; // +0x100 GUESS: subobject handled for key 0x515
};

static_assert(sizeof(void*) == 8);
static_assert(sizeof(unsigned int) == 4);
static_assert(__builtin_offsetof(MakeUnitAvailableForHireEffectVtable, getFallbackValue) == 0x38);
static_assert(__builtin_offsetof(CMakeUnitAvailableForHireEffect, vtable) == 0x00);
static_assert(__builtin_offsetof(CMakeUnitAvailableForHireEffect, member40) == 0x40);
static_assert(__builtin_offsetof(CMakeUnitAvailableForHireEffect, member100) == 0x100);

extern "C" EU5_ABI void HandleMember40(MemberAt40* member, EffectContext* context, unsigned int flags); // GUESS: handles dispatch for the +0x40 subobject
extern "C" EU5_ABI void ParseNumericField(MemberAt100* member, EffectContext* context, unsigned int flags); // GUESS: handles dispatch for the +0x100 subobject
extern "C" EU5_ABI void HandleFallbackProperty(
    CMakeUnitAvailableForHireEffect* effect,
    EffectContext* context,
    unsigned int key,
    unsigned int fallbackValue); // GUESS: handles unrecognized property keys

extern "C" EU5_ABI void MakeUnitAvailableForHireEffect_DispatchProperty(
    CMakeUnitAvailableForHireEffect* effect,
    EffectContext* context,
    unsigned int key); // GUESS: dispatches a property key to a member handler or fallback
