#pragma once
#include "../common/abi.h"

enum : unsigned short { // GUESS: spreader tag constants
    kSpreaderResultTag = 0x0B, // GUESS: expected tag for evaluated secondary target
    kSpreaderDefTag = 0x80, // GUESS: expected tag for spreader definition header
};

enum : unsigned int { // GUESS: spreader identifier constants
    kInvalidSpreaderId = 0xFFFFFFFFu, // GUESS: sentinel for missing identifier
};

struct SpreaderDefHeader { // GUESS: tagged header for spreader definition
    unsigned short tag; // +0x00 // GUESS: definition type tag
    unsigned short pad_02; // +0x02
    unsigned int pad_04; // +0x04
    unsigned int id; // +0x08 // GUESS: target identifier
};

struct EffectApplyParams { // GUESS: parameters passed to effect execution
    SpreaderDefHeader* def; // +0x00 // GUESS: pointer to tagged definition header
};

struct OpaqueField { // GUESS: opaque 8-byte member field
    unsigned long long storage; // +0x00 // GUESS: raw 64-bit storage
};

struct CAddSpreaderEffect {
    unsigned char pad_00[0x10]; // +0x00
    OpaqueField unknown_10; // +0x10
    unsigned char pad_18[0x38]; // +0x18
    OpaqueField unknown_50; // +0x50
    unsigned char pad_58[0x70]; // +0x58
    OpaqueField unknown_C8; // +0xC8
};

union IdHead { // GUESS: union of raw identifier and output tag
    unsigned int raw; // +0x00 // GUESS: 32-bit identifier
    unsigned short tag; // +0x00 // GUESS: 16-bit result tag
};

struct IdSlot { // GUESS: query and result slot for target resolution
    IdHead head; // +0x00 // GUESS: input id or result tag
    unsigned int unknown_04; // +0x04
    unsigned int value; // +0x08 // GUESS: resolved identifier value
};

struct Character { // GUESS: character
    unsigned char pad_00[8]; // +0x00
    unsigned int characterId; // +0x08 // GUESS: character identifier
};

struct AddSpreaderFrame { // GUESS: stack frame layout for spreader effect
    unsigned char pad_00[0x20]; // +0x00
    unsigned int stackArg5; // +0x20 // GUESS: fifth argument slot
    unsigned int pad_24; // +0x24
    unsigned int stackArg6; // +0x28 // GUESS: sixth argument slot
    unsigned int pad_2C; // +0x2C
    unsigned int pad_30; // +0x30
    unsigned int resolvedId; // +0x34 // GUESS: resolved secondary target id
    IdSlot query; // +0x38 // GUESS: lookup query slot
    unsigned char pad_44[0x04]; // +0x44
};

struct EffectTarget; // GUESS: opaque resolved effect target
struct Spreader; // GUESS: opaque spreader instance

extern "C" EU5_ABI EffectTarget* LookupSpreaderEffectTarget(IdSlot* query); // GUESS: looks up effect target by id slot
extern "C" EU5_ABI Spreader* CreateSpreader(OpaqueField* fieldC8, EffectApplyParams* params, OpaqueField* field10); // GUESS: creates or resolves spreader object
extern "C" EU5_ABI void ScopeExpression_Evaluate(OpaqueField* field50, IdSlot* query, EffectApplyParams* params, OpaqueField* field10, unsigned int arg5, unsigned int arg6); // GUESS: evaluates secondary target into query slot
extern "C" EU5_ABI Character* Character_ResolveById2(unsigned int* resolvedId); // GUESS: resolves the character
extern "C" EU5_ABI unsigned long long ApplySpreaderToTarget(EffectTarget* effectTarget, unsigned int characterId, Spreader* spreader); // GUESS: applies spreader to target and returns result

extern "C" EU5_ABI unsigned long long AddSpreaderEffect_Execute(CAddSpreaderEffect* effect, EffectApplyParams* params); // GUESS: executes add-spreader effect
