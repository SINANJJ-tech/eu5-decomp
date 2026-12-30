#pragma once
#include "../common/abi.h"

using u8 = unsigned char;
using u16 = unsigned short;
using i32 = int;
using u32 = unsigned int;
using u64 = unsigned long long;

static_assert(sizeof(u8) == 1);
static_assert(sizeof(u16) == 2);
static_assert(sizeof(i32) == 4);
static_assert(sizeof(u32) == 4);
static_assert(sizeof(u64) == 8);
static_assert(sizeof(void*) == 8);

struct ScopeObject { // GUESS: tagged script scope value
    u16 typeTag; // +0x00 GUESS: scope type tag
    u8 pad_02[6];
    u32 objectId; // +0x08 GUESS: object identifier
    u8 pad_0c[4];
};

static_assert(__builtin_offsetof(ScopeObject, typeTag) == 0x00);
static_assert(__builtin_offsetof(ScopeObject, objectId) == 0x08);
static_assert(sizeof(ScopeObject) == 0x10);

struct EffectContext { // GUESS: script effect execution context
    ScopeObject* scope; // +0x00 GUESS: current scope object
    u8 pad_08[0x20];
    void* extraContext; // +0x28 GUESS: auxiliary evaluation context
};

static_assert(__builtin_offsetof(EffectContext, scope) == 0x00);
static_assert(__builtin_offsetof(EffectContext, extraContext) == 0x28);

struct CEnableReligionEffect {
    u8 pad_00[0x10];
    u8 sourceInfo[0x30]; // +0x10 GUESS: script source information subobject
    u8 valueExpr[0x08]; // +0x40 GUESS: boolean value expression subobject
};

static_assert(__builtin_offsetof(CEnableReligionEffect, sourceInfo) == 0x10);
static_assert(__builtin_offsetof(CEnableReligionEffect, valueExpr) == 0x40);

struct Religion; // GUESS: religion game object

struct ReligionVtable { // GUESS: religion virtual method table
    void* unknown_00; // +0x00
    bool (EU5_ABI *isValid)(Religion* self); // +0x08 GUESS: returns whether the religion handle is valid
};

static_assert(__builtin_offsetof(ReligionVtable, isValid) == 0x08);

struct Religion { // GUESS: religion game object
    const ReligionVtable* vtable; // +0x00 GUESS: virtual method table pointer
};

static_assert(__builtin_offsetof(Religion, vtable) == 0x00);

struct FixedString512 { // GUESS: fixed-capacity 512-byte string buffer
    char text[0x200]; // +0x000 GUESS: formatted text buffer
    i32 length; // +0x200 GUESS: clamped text length
};

static_assert(__builtin_offsetof(FixedString512, text) == 0x000);
static_assert(__builtin_offsetof(FixedString512, length) == 0x200);
static_assert(sizeof(FixedString512) == 0x204);

struct StringView { // GUESS: non-owning string view for error reporting
    const char* data; // +0x00 GUESS: pointer to text characters
    u32 length; // +0x08 GUESS: text length
    u8 flag; // +0x0C GUESS: ownership flag
    u8 pad_0d[3];
};

static_assert(__builtin_offsetof(StringView, data) == 0x00);
static_assert(__builtin_offsetof(StringView, length) == 0x08);
static_assert(__builtin_offsetof(StringView, flag) == 0x0C);
static_assert(sizeof(StringView) == 0x10);

struct GlobalState; // GUESS: global game state singleton

extern "C" GlobalState* gGameState; // GUESS: pointer to global game state
extern "C" const char kInvalidScopeFormat[]; // GUESS: format string for null scope error
extern "C" const char kScopeLabel[]; // GUESS: scope label argument for error formatting

extern "C" EU5_ABI Religion* Religion_ResolveById(const u32* religionId); // GUESS: resolves religion object from id
extern "C" EU5_ABI u32 EvaluateSubsidisedFlag(void* valueExpr, EffectContext* context, void* extraContext, void* sourceInfo); // GUESS: evaluates enable flag expression
extern "C" EU5_ABI i32 FormatString(char* dst, u32 capacity, const char* format, const char* arg0); // GUESS: formats text into fixed buffer
extern "C" EU5_ABI u32 MeasureString(const char* text); // GUESS: measures null-terminated string length
extern "C" EU5_ABI void ReportEffectError(CEnableReligionEffect* self, const StringView* message); // GUESS: reports script effect error
extern "C" EU5_ABI void EnableReligion(Religion* religion, u32 enableFlag); // GUESS: sets religion enabled state
extern "C" EU5_ABI void MarkGlobalDirty(GlobalState* state, u32 channel, u32 flag); // GUESS: marks global state channel dirty
extern "C" EU5_ABI void OnReligionEnabled(Religion* religion); // GUESS: handles post-enable notification for religion

extern "C" EU5_ABI void EnableReligionEffect_Execute(CEnableReligionEffect* self, EffectContext* context); // GUESS: executes enable-religion script effect
