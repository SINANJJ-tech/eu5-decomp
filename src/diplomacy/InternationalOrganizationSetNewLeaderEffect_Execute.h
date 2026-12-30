#pragma once
#include "../common/abi.h"

struct ScriptObject { // GUESS: tagged script value object
    unsigned short type; // +0x00 // GUESS: value type tag
    unsigned short pad_02;
    unsigned int pad_04;
    unsigned int payload; // +0x08 // GUESS: integer or object id payload
    unsigned int unknown_0c; // +0x0c
};

static_assert(__builtin_offsetof(ScriptObject, payload) == 0x08);

struct ScriptValueHandle { // GUESS: handle holding current script object
    ScriptObject* object; // +0x00 // GUESS: pointer to script object
};

enum ScriptValueTag : unsigned short { // GUESS: script value type tags
    kTagCountry = 0x08, // GUESS: country scope tag
    kTagOrganizationRef = 0x28 // GUESS: international organization reference tag
};

enum ScriptIdConstants : unsigned int { // GUESS: sentinel script identifier values
    kInvalidId = 0xFFFFFFFFu // GUESS: invalid or missing object id
};

struct TaggedSlot { // GUESS: stack slot receiving evaluated tagged value
    unsigned int tagOrId; // +0x00 // GUESS: tag or lookup identifier
    unsigned int pad_04;
    unsigned int payload; // +0x08 // GUESS: evaluated value payload
    unsigned int unknown_0c; // +0x0c
};

static_assert(__builtin_offsetof(TaggedSlot, payload) == 0x08);

struct EffectEvalFrame { // GUESS: stack frame layout for target evaluation
    unsigned char pad_00[0x20];
    unsigned int unknown_20; // +0x20
    unsigned int pad_24;
    unsigned int unknown_28; // +0x28
    unsigned char pad_2c[0x10];
    unsigned int altKey; // +0x3c // GUESS: leader lookup key from custom target
    TaggedSlot slot; // +0x40 // GUESS: evaluation result and lookup slot
};

static_assert(__builtin_offsetof(EffectEvalFrame, unknown_20) == 0x20);
static_assert(__builtin_offsetof(EffectEvalFrame, unknown_28) == 0x28);
static_assert(__builtin_offsetof(EffectEvalFrame, altKey) == 0x3c);
static_assert(__builtin_offsetof(EffectEvalFrame, slot) == 0x40);

struct EffectContext { // GUESS: effect evaluation context blob
    unsigned char pad_00[0x40];
};

struct EffectTargets { // GUESS: custom target expression data
    unsigned char pad_00[0x0c];
};

struct CInternationalOrganizationSetNewLeaderEffect {
    void* vtable; // +0x00 // GUESS: virtual table pointer
    unsigned char pad_08[0x08];
    EffectContext context; // +0x10 // GUESS: effect evaluation context
    EffectTargets targets; // +0x50 // GUESS: custom leader target data
    unsigned int hasCustomLeader; // +0x5c // GUESS: non-zero when leader comes from target expression
};

static_assert(__builtin_offsetof(CInternationalOrganizationSetNewLeaderEffect, context) == 0x10);
static_assert(__builtin_offsetof(CInternationalOrganizationSetNewLeaderEffect, targets) == 0x50);
static_assert(__builtin_offsetof(CInternationalOrganizationSetNewLeaderEffect, hasCustomLeader) == 0x5c);

struct CInternationalOrganization { // GUESS: international organization object
    unsigned char pad_00[0x20];
};

struct LeaderCountry { // GUESS: leading country
    unsigned char pad_00[0x10];
    unsigned int id; // +0x10 // GUESS: country identifier
    unsigned char pad_14[0x0c];
};

static_assert(__builtin_offsetof(LeaderCountry, id) == 0x10);

extern "C" EU5_ABI CInternationalOrganization* LookupInternationalOrganization(unsigned int* id); // GUESS: looks up an international organization by id
extern "C" EU5_ABI void ScopeExpression_Evaluate(EffectTargets* targets, TaggedSlot* outSlot, ScriptValueHandle* valueHandle, EffectContext* context, unsigned int arg5, unsigned int arg6); // GUESS: evaluates a custom leader target into a tagged slot
extern "C" EU5_ABI LeaderCountry* Country_ResolveById(unsigned int* id); // GUESS: resolves the leading country by id
extern "C" EU5_ABI unsigned long long InternationalOrganization_SetNewLeader(CInternationalOrganization* organization, unsigned int leaderId, bool notify); // GUESS: sets the new leader on an international organization

extern "C" EU5_ABI unsigned long long InternationalOrganizationSetNewLeaderEffect_Execute(CInternationalOrganizationSetNewLeaderEffect* effect, ScriptValueHandle* valueHandle); // GUESS: executes the set new leader effect
