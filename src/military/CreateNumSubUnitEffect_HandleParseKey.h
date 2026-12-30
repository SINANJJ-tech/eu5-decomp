#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(unsigned long long) == 8);
static_assert(sizeof(void*) == 8);

struct TargetSubobject; // GUESS: embedded field handler subobject
struct EffectParseContext; // GUESS: script parser context

struct StringView { // GUESS: non-owning string slice
    const char* data; // +0x00 GUESS: pointer to string bytes
    unsigned int length; // +0x08 GUESS: byte length excluding NUL
    unsigned char flag; // +0x0C GUESS: ownership or encoding flag
    unsigned char pad_0d[3]; // +0x0D
};

static_assert(__builtin_offsetof(StringView, data) == 0x00);
static_assert(__builtin_offsetof(StringView, length) == 0x08);
static_assert(__builtin_offsetof(StringView, flag) == 0x0C);
static_assert(sizeof(StringView) == 0x10);

struct TargetSubobjectVTable { // GUESS: virtual table for target subobject
    using HandleValueFn = void (EU5_ABI *)(
        TargetSubobject* self, StringView* text, unsigned long long* stateValue); // GUESS: parses field value

    void* unknown_00; // +0x00
    void* unknown_08; // +0x08
    void* unknown_10; // +0x10
    HandleValueFn handleValue; // +0x18 GUESS: handles parsed string and state value
};

static_assert(__builtin_offsetof(TargetSubobjectVTable, handleValue) == 0x18);

struct TargetSubobject { // GUESS: embedded polymorphic field handler
    const TargetSubobjectVTable* vtable; // +0x00 GUESS: virtual table pointer
};

static_assert(__builtin_offsetof(TargetSubobject, vtable) == 0x00);
static_assert(sizeof(TargetSubobject) == 0x08);

struct OpaqueSubobject { // GUESS: embedded subobject delegated on subobject key
    unsigned char unknown_00[1]; // +0x00
};

struct CCreateNumSubUnitEffect {
    unsigned char pad_00[0x40]; // +0x00
    TargetSubobject target; // +0x40 GUESS: target field subobject
    unsigned char pad_48[0x80]; // +0x48
    OpaqueSubobject subobject; // +0xC8 GUESS: secondary delegated subobject
};

static_assert(__builtin_offsetof(CCreateNumSubUnitEffect, target) == 0x40);
static_assert(__builtin_offsetof(CCreateNumSubUnitEffect, subobject) == 0xC8);

struct ContextState { // GUESS: nested parser state
    unsigned char pad_00[0x70]; // +0x00
    unsigned long long value; // +0x70 GUESS: state value forwarded to handler
};

static_assert(__builtin_offsetof(ContextState, value) == 0x70);

struct EffectParseContext { // GUESS: script parser context
    unsigned char pad_00[0x20]; // +0x00
    const ContextState* state; // +0x20 GUESS: pointer to nested parser state
    unsigned char pad_28[0xA8]; // +0x28
    const char* textData; // +0xD0 GUESS: parsed text buffer pointer
    unsigned char pad_d8[0x04]; // +0xD8
    unsigned int textSize; // +0xDC GUESS: buffer size including trailing NUL when nonzero
};

static_assert(__builtin_offsetof(EffectParseContext, state) == 0x20);
static_assert(__builtin_offsetof(EffectParseContext, textData) == 0xD0);
static_assert(__builtin_offsetof(EffectParseContext, textSize) == 0xDC);

extern "C" EU5_ABI void ParseNumericField(
    OpaqueSubobject* subobject, EffectParseContext* context, unsigned int flag); // GUESS: delegates parsing to embedded subobject
extern "C" const char kEmptyString[]; // GUESS: static empty string fallback

extern "C" EU5_ABI void CreateNumSubUnitEffect_HandleParseKey(
    CCreateNumSubUnitEffect* self,
    EffectParseContext* context,
    unsigned int key); // GUESS: dispatches parsed field key
