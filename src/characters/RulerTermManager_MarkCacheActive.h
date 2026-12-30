#pragma once
#include "../common/abi.h"

using u8 = unsigned char;
using u32 = unsigned int;
using u64 = unsigned long long;

static_assert(sizeof(u8) == 1);
static_assert(sizeof(u32) == 4);
static_assert(sizeof(u64) == 8);
static_assert(sizeof(void*) == 8);

struct CRulerTermManager {
    u8 pad00[0x08];
    u32 cacheState; // +0x08 GUESS: cache lifecycle state
};

static_assert(__builtin_offsetof(CRulerTermManager, cacheState) == 0x08);
static_assert(sizeof(CRulerTermManager) == 0x0C);

struct StringView { // GUESS: non-owning string slice
    const char* data; // +0x00 GUESS: pointer to character data
    u64 size; // +0x08 GUESS: byte length
};

static_assert(__builtin_offsetof(StringView, data) == 0x00);
static_assert(__builtin_offsetof(StringView, size) == 0x08);
static_assert(sizeof(StringView) == 0x10);

struct FormatToNResult { // GUESS: bounded formatting result
    char* out; // +0x00 GUESS: pointer past last written character
    u64 size; // +0x08 GUESS: untruncated formatted length
};

static_assert(__builtin_offsetof(FormatToNResult, out) == 0x00);
static_assert(__builtin_offsetof(FormatToNResult, size) == 0x08);
static_assert(sizeof(FormatToNResult) == 0x10);

extern "C" u8 gCacheStateAssertReported; // GUESS: one-shot flag for cache state assertion
extern "C" const char kAssertSourceFilePlaceholder[]; // GUESS: placeholder source file label
extern "C" const char kAssertExpressionText[]; // GUESS: failed condition text
extern "C" const u8 kAssertKindData[]; // GUESS: assertion kind descriptor
extern "C" const char kAssertFormatString[]; // GUESS: assertion message format template
extern "C" const char kAssertReporterFile[]; // GUESS: assertion reporter source file path

extern "C" EU5_ABI FormatToNResult FormatAssertionMessage( // GUESS: formats bounded assertion message
    char* outBuffer,
    u64 maxCount,
    const StringView* formatStr,
    const void* argKind,
    const char* const* argFile,
    const u32* argLine,
    const char* const* argExpr);

extern "C" EU5_ABI void LogMessage( // GUESS: reports an assertion failure
    const char* assertFile,
    u32 assertLine,
    u32 level,
    u32 flags,
    const StringView* message);

extern "C" EU5_ABI void RulerTermManager_MarkCacheActive(CRulerTermManager* self); // GUESS: transitions cache state to active
