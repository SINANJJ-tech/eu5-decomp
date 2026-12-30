#pragma once
#include "../common/abi.h"

constexpr unsigned int kInvalidScopeId = 0xFFFFFFFFu; // GUESS: sentinel for missing scope ID
constexpr unsigned int kCharacterScopeType = 11u; // GUESS: scope type ID for character
constexpr unsigned int kAllegianceScopeType = 30u; // GUESS: scope type ID for allegiance target

struct ScopeMember { // GUESS: embedded scope descriptor
    unsigned char value; // +0x00 GUESS: member storage byte
};

struct CChangeCharacterAllegianceEffect {
    unsigned char padding00[0x10]; // +0x00
    ScopeMember sourceScope; // +0x10 GUESS: source scope field
    unsigned char padding11[0x3F]; // +0x11
    ScopeMember targetScope; // +0x50 GUESS: target scope field
};

struct ScopeValue { // GUESS: tagged scope entry
    unsigned short type; // +0x00 GUESS: scope type code
    unsigned char padding02[6]; // +0x02
    unsigned int value; // +0x08 GUESS: scope payload ID
};

struct ScopeContext { // GUESS: holder for current scope value
    ScopeValue* value; // +0x00 GUESS: pointer to current scope entry
};

union EffectTag { // GUESS: dual-width scope tag view
    unsigned int full; // +0x00 GUESS: 32-bit tag value
    unsigned short shortValue; // +0x00 GUESS: 16-bit tag value
};

union EffectValue { // GUESS: dual-width scope payload view
    unsigned long long full; // +0x00 GUESS: 64-bit payload value
    unsigned int lowPart; // +0x00 GUESS: 32-bit payload value
};

struct EffectData { // GUESS: tagged value passed to helpers and callback
    EffectTag tag; // +0x00 GUESS: scope tag
    unsigned int padding04; // +0x04
    EffectValue value; // +0x08 GUESS: scope payload
};

struct EffectObject; // GUESS: resolved target object

using EffectValidateFn = unsigned char (EU5_ABI *)(EffectObject*); // GUESS: virtual validity check

struct EffectVTable { // GUESS: virtual table for resolved target object
    unsigned long long reserved00; // +0x00
    EffectValidateFn isValid; // +0x08 GUESS: returns nonzero if object is valid
};

struct EffectObject { // GUESS: resolved target object with ID
    EffectVTable* vtable; // +0x00 GUESS: virtual table pointer
    unsigned int id; // +0x08 GUESS: resolved object ID
    unsigned int padding0C; // +0x0C
};

struct AllegianceCallback; // GUESS: callback receiver for resolved targets

using AllegianceCallbackFn = void (EU5_ABI *)(
    AllegianceCallback*,
    EffectData*,
    EffectData*,
    unsigned int,
    CChangeCharacterAllegianceEffect*,
    ScopeContext*,
    unsigned long long,
    unsigned long long); // GUESS: virtual callback invocation

struct AllegianceCallbackVTable { // GUESS: virtual table for callback receiver
    unsigned long long reserved00; // +0x00
    AllegianceCallbackFn invoke; // +0x08 GUESS: invokes callback with both targets
};

struct AllegianceCallback { // GUESS: callback receiver object
    AllegianceCallbackVTable* vtable; // +0x00 GUESS: virtual table pointer
};

extern "C" EU5_ABI EffectObject* Character_ResolveById(EffectData* data); // GUESS: resolves character object from tag
extern "C" EU5_ABI void ScopeExpression_Evaluate(
    ScopeMember* targetScope,
    EffectData* outData,
    ScopeContext* scopeContext,
    ScopeMember* sourceScope,
    unsigned int flagsA,
    unsigned int flagsB); // GUESS: evaluates target scope into effect data
extern "C" EU5_ABI EffectObject* Rebel_ResolveById(EffectData* data); // GUESS: resolves allegiance target object from tag

extern "C" EU5_ABI unsigned char ChangeCharacterAllegianceEffect_Execute(
    CChangeCharacterAllegianceEffect* self,
    ScopeContext* scopeContext,
    AllegianceCallback* callback); // GUESS: resolves targets and invokes allegiance callback
