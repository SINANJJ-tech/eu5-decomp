#pragma once
#include "../common/abi.h"

using u8 = unsigned char;
using u32 = unsigned int;
using u64 = unsigned long long;

static_assert(sizeof(u8) == 1);
static_assert(sizeof(u32) == 4);
static_assert(sizeof(u64) == 8);
static_assert(sizeof(void*) == 8);

struct CSetCharacterAsDesignedHeirEffect;

struct StringView { // GUESS: non-owning string slice
    const char* data; // +0x00 GUESS: character data
    u64 length; // +0x08 GUESS: byte count
};

static_assert(sizeof(StringView) == 0x10);
static_assert(__builtin_offsetof(StringView, data) == 0x00);
static_assert(__builtin_offsetof(StringView, length) == 0x08);

struct FormatToNResult { // GUESS: bounded formatting result
    char* out; // +0x00 GUESS: next output position
    u64 size; // +0x08 GUESS: length before truncation
};

static_assert(sizeof(FormatToNResult) == 0x10);
static_assert(__builtin_offsetof(FormatToNResult, out) == 0x00);
static_assert(__builtin_offsetof(FormatToNResult, size) == 0x08);

struct AssignTarget { // GUESS: assignment target
    u32 kind; // +0x00 GUESS: target kind
    u8 pad04[0x04];
    const char* name; // +0x08 GUESS: target name
    u8 pad10[0x04];
    u32 nameLength; // +0x14 GUESS: nonzero when a name is present
};

static_assert(sizeof(AssignTarget) == 0x18);
static_assert(__builtin_offsetof(AssignTarget, kind) == 0x00);
static_assert(__builtin_offsetof(AssignTarget, name) == 0x08);
static_assert(__builtin_offsetof(AssignTarget, nameLength) == 0x14);

struct SourceLocation { // GUESS: script source location
    u8 pad00[0x70];
    const char* description; // +0x70 GUESS: location description
};

static_assert(__builtin_offsetof(SourceLocation, description) == 0x70);

struct EffectContext { // GUESS: effect assignment context
    u8 pad00[0x20];
    const SourceLocation* sourceLocation; // +0x20 GUESS: script location
    u8 pad28[0xA0];
    AssignTarget target; // +0xC8 GUESS: target to assign
};

static_assert(__builtin_offsetof(EffectContext, sourceLocation) == 0x20);
static_assert(__builtin_offsetof(EffectContext, target) == 0xC8);

using AssignTargetFn = bool (EU5_ABI*)(CSetCharacterAsDesignedHeirEffect* self, AssignTarget* target);

struct EffectVtable { // GUESS: effect virtual method table
    u8 pad00[0xD0];
    AssignTargetFn assignTarget; // +0xD0 GUESS: attempts target assignment
};

static_assert(__builtin_offsetof(EffectVtable, assignTarget) == 0xD0);

struct CSetCharacterAsDesignedHeirEffect {
    const EffectVtable* vtable; // +0x00 GUESS: virtual method table
};

static_assert(__builtin_offsetof(CSetCharacterAsDesignedHeirEffect, vtable) == 0x00);

extern "C" const char kEmptyString[]; // GUESS: fallback for a missing name
extern "C" const char kAssignErrorFormat[]; // GUESS: assignment failure format string
extern "C" const char kLogSourceFile[]; // GUESS: source file for logging

extern "C" EU5_ABI void HandleSpecialAssign(CSetCharacterAsDesignedHeirEffect* self, EffectContext* context); // GUESS: handles a special target kind
extern "C" EU5_ABI void FormatAssignError(FormatToNResult* result, char* buffer, u64 maxChars, const StringView* format, const char* const* targetName, const char* const* location); // GUESS: formats a bounded error message
extern "C" EU5_ABI void LogMessage(const char* sourceFile, u32 sourceLine, u32 logLevel, u32 logFlags, const StringView* message); // GUESS: logs an error
extern "C" EU5_ABI void SetCharacterAsDesignedHeirEffect_AssignTarget(CSetCharacterAsDesignedHeirEffect* self, EffectContext* context); // GUESS: assigns the effect target
