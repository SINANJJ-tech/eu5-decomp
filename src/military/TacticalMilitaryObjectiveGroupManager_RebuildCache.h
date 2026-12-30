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
    const char* data; // +0x00 GUESS: pointer to character data
    u64 size; // +0x08 GUESS: byte length
};

static_assert(sizeof(StringView) == 0x10);
static_assert(__builtin_offsetof(StringView, data) == 0x00);
static_assert(__builtin_offsetof(StringView, size) == 0x08);

struct FormatToNResult { // GUESS: bounded formatting result
    char* out; // +0x00 GUESS: pointer past last written character
    u64 size; // +0x08 GUESS: untruncated formatted length
};

static_assert(sizeof(FormatToNResult) == 0x10);
static_assert(__builtin_offsetof(FormatToNResult, out) == 0x00);
static_assert(__builtin_offsetof(FormatToNResult, size) == 0x08);

struct ObjectiveGroupStorage { // GUESS: internal objective group storage
    u8 unknown_00[0x68];
};

static_assert(sizeof(ObjectiveGroupStorage) == 0x68);

struct CachedObjectiveArray { // GUESS: cached objective array header
    u8 unknown_00[0x0C];
    u32 count; // +0x0C GUESS: number of cached items
};

static_assert(sizeof(CachedObjectiveArray) == 0x10);
static_assert(__builtin_offsetof(CachedObjectiveArray, count) == 0x0C);

struct CTacticalMilitaryObjectiveGroupManager {
    u8 pad00[0x08];
    u32 cacheState; // +0x08 GUESS: cache lifecycle state
    u8 pad0c[0x0C];
    ObjectiveGroupStorage groupStorage; // +0x18 GUESS: source objective groups
    CachedObjectiveArray cachedItems; // +0x80 GUESS: cached objective list
};

static_assert(__builtin_offsetof(CTacticalMilitaryObjectiveGroupManager, cacheState) == 0x08);
static_assert(__builtin_offsetof(CTacticalMilitaryObjectiveGroupManager, groupStorage) == 0x18);
static_assert(__builtin_offsetof(CTacticalMilitaryObjectiveGroupManager, cachedItems) == 0x80);
static_assert(__builtin_offsetof(CTacticalMilitaryObjectiveGroupManager, cachedItems) +
                  __builtin_offsetof(CachedObjectiveArray, count) ==
              0x8C);

extern "C" u8 gCacheStateAssertReported; // GUESS: one-shot flag for cache state assertion
extern "C" const char kAssertSourceFilePlaceholder[]; // GUESS: placeholder source file label
extern "C" const char kAssertExpressionText[]; // GUESS: failed condition text
extern "C" const char kAssertFormatString[]; // GUESS: assertion message format template
extern "C" const u8 kAssertKindData[]; // GUESS: assertion kind descriptor
extern "C" const char kAssertReporterFile[]; // GUESS: assertion reporter source file path

extern "C" EU5_ABI void PopulateCachedItems( // GUESS: populates cached items from group storage
    ObjectiveGroupStorage* storage,
    CachedObjectiveArray* outItems);

extern "C" EU5_ABI FormatToNResult FormatAssertionMessage( // GUESS: formats bounded assertion message
    char* outBuf,
    u64 maxLen,
    const StringView* formatStr,
    const void* arg0Label,
    const char* const* arg1File,
    const u32* arg2Line,
    const char* const* arg3Expr);

extern "C" EU5_ABI void LogMessage( // GUESS: reports an assertion failure
    const char* sourceFile,
    u32 sourceLine,
    u32 category,
    u32 severity,
    const StringView* message);

extern "C" EU5_ABI void TacticalMilitaryObjectiveGroupManager_RebuildCache( // GUESS: rebuilds cached objective items
    CTacticalMilitaryObjectiveGroupManager* self);
