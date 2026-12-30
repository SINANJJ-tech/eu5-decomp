#pragma once
#include "../common/abi.h"

using u8 = unsigned char;
using u32 = unsigned int;
using i32 = int;
using u64 = unsigned long long;

static_assert(sizeof(u8) == 1);
static_assert(sizeof(u32) == 4);
static_assert(sizeof(i32) == 4);
static_assert(sizeof(u64) == 8);
static_assert(sizeof(void*) == 8);

struct StringView { // GUESS: non-owning string view
    const char* data; // +0x00 // GUESS: pointer to character data
    u64 size; // +0x08 // GUESS: byte length
};

static_assert(sizeof(StringView) == 0x10);
static_assert(__builtin_offsetof(StringView, data) == 0x00);
static_assert(__builtin_offsetof(StringView, size) == 0x08);

struct FormatToNResult { // GUESS: bounded formatting result
    char* out; // +0x00 // GUESS: pointer past last written byte
    u64 size; // +0x08 // GUESS: total untruncated byte length
};

static_assert(sizeof(FormatToNResult) == 0x10);
static_assert(__builtin_offsetof(FormatToNResult, out) == 0x00);
static_assert(__builtin_offsetof(FormatToNResult, size) == 0x08);

struct EffectSourceLocation { // GUESS: script source location
    u8 unknown_00[0x30];
};

static_assert(sizeof(EffectSourceLocation) == 0x30);

struct CRaiseLeviesEffect {
    u8 pad00[0x10];
    EffectSourceLocation sourceLocation; // +0x10 // GUESS: script source location
    i32 levyType; // +0x40 // GUESS: configured levy type
};

static_assert(__builtin_offsetof(CRaiseLeviesEffect, sourceLocation) == 0x10);
static_assert(__builtin_offsetof(CRaiseLeviesEffect, levyType) == 0x40);

extern "C" const char kMissingLevyTypeFormat[]; // GUESS: error format string for missing levy type
extern "C" const char kSourceFilePath[]; // GUESS: source file path for diagnostics

extern "C" EU5_ABI FormatToNResult FormatLocationMessageToN( // GUESS: formats location argument into bounded buffer
    char* outBuffer,
    u64 maxChars,
    const StringView* formatStr,
    const EffectSourceLocation* locationArg);
extern "C" EU5_ABI void LogMessage( // GUESS: logs a diagnostic message
    const char* sourceFile,
    u32 sourceLine,
    u32 category,
    u32 severity,
    const StringView* message);

extern "C" EU5_ABI bool RaiseLeviesEffect_Validate(const CRaiseLeviesEffect* effect); // GUESS: validates levy type configuration
