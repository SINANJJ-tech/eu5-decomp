#pragma once
#include "../common/abi.h"

using u8 = unsigned char;
using u32 = unsigned int;

static_assert(sizeof(u8) == 1);
static_assert(sizeof(u32) == 4);
static_assert(sizeof(void*) == 8);

struct ShortString { // GUESS: small-string-optimized string
    const char* heapData; // +0x00 GUESS: heap character buffer when heap flag is set
    u32 heapLength; // +0x08 GUESS: byte length when heap flag is set
    u8 pad0c[3];
    u8 tag; // +0x0F GUESS: heap flag in bit 7 and inline length in low nibble
};

static_assert(sizeof(ShortString) == 0x10);
static_assert(__builtin_offsetof(ShortString, heapData) == 0x00);
static_assert(__builtin_offsetof(ShortString, heapLength) == 0x08);
static_assert(__builtin_offsetof(ShortString, tag) == 0x0F);

struct StringView { // GUESS: non-owning string view with flags
    const char* data; // +0x00 GUESS: pointer to character data
    u32 length; // +0x08 GUESS: byte length
    u8 flags; // +0x0C GUESS: view flags
    u8 pad0d[3];
};

static_assert(sizeof(StringView) == 0x10);
static_assert(__builtin_offsetof(StringView, data) == 0x00);
static_assert(__builtin_offsetof(StringView, length) == 0x08);
static_assert(__builtin_offsetof(StringView, flags) == 0x0C);

struct TypeTokenSlot { // GUESS: token slot holding type identifier
    u8 unknown_00[0x08];
};

static_assert(sizeof(TypeTokenSlot) == 0x08);

struct ResolvedTypeStorage { // GUESS: output storage for resolved type
    u8 unknown_00[0x30];
};

static_assert(sizeof(ResolvedTypeStorage) == 0x30);

struct ValidatorSubobject; // GUESS: embedded type validator

struct ValidatorVtable { // GUESS: virtual method table for validator
    const void* pad00[6];
    u8 (EU5_ABI* isReadyForValidation)(ValidatorSubobject* self); // +0x30 GUESS: returns nonzero if ready to validate
};

static_assert(__builtin_offsetof(ValidatorVtable, isReadyForValidation) == 0x30);

struct ValidatorSubobject { // GUESS: embedded type validator
    const ValidatorVtable* vtable; // +0x00 GUESS: virtual method table pointer
};

static_assert(sizeof(ValidatorSubobject) == 0x08);
static_assert(__builtin_offsetof(ValidatorSubobject, vtable) == 0x00);

struct CCommissionArtCharacterEffect {
    const void* vtable; // +0x00 GUESS: virtual method table pointer
    TypeTokenSlot typeToken; // +0x08 GUESS: token for type parameter
    ResolvedTypeStorage resolvedType; // +0x10 GUESS: resolved type storage
    ValidatorSubobject validator; // +0x40 GUESS: embedded validator subobject
    u8 deferredValidation; // +0x48 GUESS: flag set when validation is deferred
    u8 pad49[7];
};

static_assert(__builtin_offsetof(CCommissionArtCharacterEffect, vtable) == 0x00);
static_assert(__builtin_offsetof(CCommissionArtCharacterEffect, typeToken) == 0x08);
static_assert(__builtin_offsetof(CCommissionArtCharacterEffect, resolvedType) == 0x10);
static_assert(__builtin_offsetof(CCommissionArtCharacterEffect, validator) == 0x40);
static_assert(__builtin_offsetof(CCommissionArtCharacterEffect, deferredValidation) == 0x48);
static_assert(sizeof(CCommissionArtCharacterEffect) == 0x50);

extern "C" const char kTypeKey[]; // GUESS: type parameter key name
extern "C" const char kValidationErrorText[]; // GUESS: validation failure message text

extern "C" EU5_ABI const ShortString* SourceRef_ResolveName(TypeTokenSlot* tokenSlot); // GUESS: obtains short string from type token

extern "C" EU5_ABI u8 EffectField_Validate( // GUESS: resolves type parameter through validator
    ValidatorSubobject* validator,
    const StringView* keyView,
    const StringView* valueView,
    ResolvedTypeStorage* outStorage);

extern "C" EU5_ABI void ReportEffectError( // GUESS: reports a validation failure
    CCommissionArtCharacterEffect* self,
    const StringView* errorView);

extern "C" EU5_ABI u8 CommissionArtCharacterEffect_Validate(CCommissionArtCharacterEffect* self); // GUESS: validates and resolves the type parameter
