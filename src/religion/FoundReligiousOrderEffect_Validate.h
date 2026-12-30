#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1, "expected 1-byte unsigned char");
static_assert(sizeof(unsigned int) == 4, "expected 4-byte unsigned int");
static_assert(sizeof(unsigned long long) == 8, "expected 8-byte unsigned long long");
static_assert(sizeof(void*) == 8, "expected 64-bit pointers");

constexpr unsigned int kTypeParamNameLength = 4u; // GUESS: length of type parameter name
constexpr unsigned int kCallingParamNameLength = 7u; // GUESS: length of calling parameter name
constexpr unsigned int kReligionParamNameLength = 8u; // GUESS: length of religion parameter name

struct StringSpan { // GUESS: string slice descriptor
    const char* data; // +0x00 GUESS: pointer to character buffer
    unsigned int length; // +0x08 GUESS: length in bytes
    unsigned char flags; // +0x0C GUESS: span flags
    unsigned char pad_0d[3];
};

static_assert(__builtin_offsetof(StringSpan, data) == 0x00, "StringSpan::data offset");
static_assert(__builtin_offsetof(StringSpan, length) == 0x08, "StringSpan::length offset");
static_assert(__builtin_offsetof(StringSpan, flags) == 0x0C, "StringSpan::flags offset");
static_assert(__builtin_offsetof(StringSpan, pad_0d) == 0x0D, "StringSpan::pad_0d offset");
static_assert(sizeof(StringSpan) == 0x10, "StringSpan size");

struct EffectParam { // GUESS: opaque effect parameter subobject
    unsigned char unknown_00[0x88];
};

static_assert(sizeof(EffectParam) == 0x88, "EffectParam size");

struct CFoundReligiousOrderEffect {
    unsigned char pad_00[0x40];
    EffectParam typeParam; // +0x40 GUESS: religious order type parameter
    EffectParam callingParam; // +0xC8 GUESS: religious order calling parameter
    EffectParam religionParam; // +0x150 GUESS: religious order religion parameter
};

static_assert(__builtin_offsetof(CFoundReligiousOrderEffect, typeParam) == 0x40, "typeParam offset");
static_assert(__builtin_offsetof(CFoundReligiousOrderEffect, callingParam) == 0xC8, "callingParam offset");
static_assert(__builtin_offsetof(CFoundReligiousOrderEffect, religionParam) == 0x150, "religionParam offset");
static_assert(sizeof(CFoundReligiousOrderEffect) == 0x1D8, "CFoundReligiousOrderEffect size");

extern "C" EU5_ABI unsigned int BindEffectParameter(EffectParam* param, CFoundReligiousOrderEffect* owner, const StringSpan* paramName); // GUESS: validates an effect parameter
extern "C" const char kTypeKey[]; // GUESS: name string for type parameter
extern "C" const char kCallingParamName[]; // GUESS: name string for calling parameter
extern "C" const char kReligionKey[]; // GUESS: name string for religion parameter

extern "C" EU5_ABI unsigned int FoundReligiousOrderEffect_Validate(CFoundReligiousOrderEffect* self); // GUESS: validates effect parameters
