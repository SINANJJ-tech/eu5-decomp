#pragma once
#include "../common/abi.h"

struct SourceRef { // GUESS: script source reference
    unsigned char unknown_00[8]; // +0x00
};

struct ValidationContext { // GUESS: effect validation context
    unsigned char unknown_00[0x30]; // +0x00
};

struct EffectField { // GUESS: configurable effect field
    unsigned char unknown_00[0x88]; // +0x00
};

struct AddPopEffect {
    unsigned char unknown_00[8]; // +0x00
    SourceRef source; // +0x08 // GUESS: source script reference
    ValidationContext context; // +0x10 // GUESS: validation context
    EffectField culture; // +0x40 // GUESS: pop culture field
    EffectField type; // +0xc8 // GUESS: pop type field
    EffectField religion; // +0x150 // GUESS: pop religion field
};
static_assert(__builtin_offsetof(AddPopEffect, religion) == 0x150);

struct ExternalString { // GUESS: heap-backed string representation
    const char* data; // +0x00 // GUESS: pointer to character buffer
    unsigned int size; // +0x08 // GUESS: string length in bytes
};

union SmallString { // GUESS: small-buffer optimized string
    char inlineData[16]; // +0x00 // GUESS: inline string buffer
    ExternalString external; // +0x00 // GUESS: external string view
};

struct StringView { // GUESS: non-owning string view with presence flag
    const char* data; // +0x00 // GUESS: pointer to string characters
    unsigned int size; // +0x08 // GUESS: string length in bytes
    bool absent; // +0x0c // GUESS: whether the string is absent
};

struct ValidationArgs { // GUESS: field key and source views for validation
    StringView key; // +0x00 // GUESS: field key name view
    StringView source; // +0x10 // GUESS: source name view
};

extern "C" EU5_ABI const SmallString* SourceRef_ResolveName(SourceRef* source); // GUESS: resolves a source reference to its name string
extern "C" EU5_ABI unsigned char EffectField_Validate(EffectField* field, const StringView* key, const StringView* source, ValidationContext* context); // GUESS: validates an effect field against its context
extern "C" const char kTypeKey[]; // GUESS: field key string for pop type
extern "C" const char kReligionKey[]; // GUESS: field key string for pop religion
extern "C" const char kCultureKey[]; // GUESS: field key string for pop culture

extern "C" EU5_ABI unsigned char AddPopEffect_Validate(AddPopEffect* effect); // GUESS: validates the type, religion, and culture fields of the effect
