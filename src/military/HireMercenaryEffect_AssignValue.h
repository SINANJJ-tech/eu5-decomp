#pragma once
#include "../common/abi.h"

using u8 = unsigned char;
using u32 = unsigned int;
using u64 = unsigned long long;

static_assert(sizeof(u8) == 1);
static_assert(sizeof(u32) == 4);
static_assert(sizeof(u64) == 8);
static_assert(sizeof(void*) == 8);

struct StringView { // GUESS: non-owning string slice
    const char* data; // +0x00 GUESS: character data
    u64 size; // +0x08 GUESS: byte count
};

static_assert(sizeof(StringView) == 0x10);
static_assert(__builtin_offsetof(StringView, data) == 0x00);
static_assert(__builtin_offsetof(StringView, size) == 0x08);

struct FormatToNResult { // GUESS: bounded formatting result
    char* out; // +0x00 GUESS: next output position
    u64 size; // +0x08 GUESS: untruncated length
};

static_assert(sizeof(FormatToNResult) == 0x10);
static_assert(__builtin_offsetof(FormatToNResult, out) == 0x00);
static_assert(__builtin_offsetof(FormatToNResult, size) == 0x08);

struct AssignSourceLocation { // GUESS: script source location
    u8 pad00[0x70];
    const char* locationText; // +0x70 GUESS: location description
};

static_assert(__builtin_offsetof(AssignSourceLocation, locationText) == 0x70);

struct AssignValue { // GUESS: input to assignment
    u32 kind; // +0x00 GUESS: value kind
    u8 pad04[0x04];
    const char* text; // +0x08 GUESS: value text
    u8 pad10[0x04];
    u32 textLength; // +0x14 GUESS: value text length
};

static_assert(__builtin_offsetof(AssignValue, kind) == 0x00);
static_assert(__builtin_offsetof(AssignValue, text) == 0x08);
static_assert(__builtin_offsetof(AssignValue, textLength) == 0x14);

struct AssignContext { // GUESS: effect assignment context
    u8 pad00[0x20];
    const AssignSourceLocation* sourceLocation; // +0x20 GUESS: origin of assignment
    u8 pad28[0xA0];
    AssignValue value; // +0xC8 GUESS: value to assign
};

static_assert(__builtin_offsetof(AssignContext, sourceLocation) == 0x20);
static_assert(__builtin_offsetof(AssignContext, value) == 0xC8);

struct CHireMercenaryEffect; // GUESS: assignment target

using TryAssignValueFn = bool (EU5_ABI *)(CHireMercenaryEffect* self, AssignValue* value);

struct HireMercenaryEffectVTable { // GUESS: effect virtual methods
    void* pad00[26];
    TryAssignValueFn tryAssignValue; // +0xD0 GUESS: attempts value assignment
};

static_assert(__builtin_offsetof(HireMercenaryEffectVTable, tryAssignValue) == 0xD0);

struct CHireMercenaryEffect { // GUESS: assignment target
    const HireMercenaryEffectVTable* vtable; // +0x00 GUESS: virtual method table
};

static_assert(__builtin_offsetof(CHireMercenaryEffect, vtable) == 0x00);

extern "C" const char kEmptyString[]; // GUESS: fallback for absent text
extern "C" const char kAssignErrorFormat[]; // GUESS: assignment error format
extern "C" const char kLogSourceFile[]; // GUESS: source file for logging

extern "C" EU5_ABI void HandleSpecialAssign(CHireMercenaryEffect* self, AssignContext* context); // GUESS: handles special value kind
extern "C" EU5_ABI FormatToNResult FormatAssignError(char* buffer, u64 maxChars, const StringView* format, const char* const* valueText, const char* const* locationText); // GUESS: formats a bounded assignment error
extern "C" EU5_ABI void LogMessage(const char* sourceFile, u32 sourceLine, u32 severity, u32 channel, const StringView* message); // GUESS: writes a log message

extern "C" EU5_ABI void HireMercenaryEffect_AssignValue(CHireMercenaryEffect* self, AssignContext* context); // GUESS: assigns an effect value
