#pragma once
#include "../common/abi.h"

using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;
using i32 = int;
using u64 = unsigned long long;

static_assert(sizeof(u8) == 1);
static_assert(sizeof(u16) == 2);
static_assert(sizeof(u32) == 4);
static_assert(sizeof(i32) == 4);
static_assert(sizeof(u64) == 8);
static_assert(sizeof(void*) == 8);

struct Character; // GUESS: character game object
struct Religion; // GUESS: religion game object

struct ReligionVtable { // GUESS: religion virtual method table
    void* unknown_00; // +0x00
    bool (EU5_ABI *isValid)(Religion* self); // +0x08 GUESS: returns whether the religion object is valid
};

static_assert(__builtin_offsetof(ReligionVtable, unknown_00) == 0x00);
static_assert(__builtin_offsetof(ReligionVtable, isValid) == 0x08);
static_assert(sizeof(ReligionVtable) == 0x10);

struct Religion { // GUESS: religion game object
    const ReligionVtable* vtable; // +0x00 GUESS: virtual method table pointer
};

static_assert(__builtin_offsetof(Religion, vtable) == 0x00);
static_assert(sizeof(Religion) == 0x08);

struct ScopeValue { // GUESS: tagged script scope value
    u16 scopeType; // +0x00 GUESS: scope type tag
    u8 pad_02[6];
    u32 objectId; // +0x08 GUESS: object identifier
    u8 pad_0c[4];
};

static_assert(__builtin_offsetof(ScopeValue, scopeType) == 0x00);
static_assert(__builtin_offsetof(ScopeValue, objectId) == 0x08);
static_assert(sizeof(ScopeValue) == 0x10);

struct ScopeContext { // GUESS: current script scope context
    const ScopeValue* currentScope; // +0x00 GUESS: pointer to current scope value
};

static_assert(__builtin_offsetof(ScopeContext, currentScope) == 0x00);
static_assert(sizeof(ScopeContext) == 0x08);

struct ScriptLocation { // GUESS: opaque script source location subobject
    u8 unknown_00[0x40];
};

static_assert(sizeof(ScriptLocation) == 0x40);

struct TargetEvaluator { // GUESS: opaque target religion scope evaluator
    u8 unknown_00[0x08];
};

static_assert(sizeof(TargetEvaluator) == 0x08);

struct CChangeCharacterReligionEffect {
    u8 pad_00[0x10];
    ScriptLocation sourceLocation; // +0x10 GUESS: script source location metadata
    TargetEvaluator religionTarget; // +0x50 GUESS: target religion scope evaluator
};

static_assert(__builtin_offsetof(CChangeCharacterReligionEffect, sourceLocation) == 0x10);
static_assert(__builtin_offsetof(CChangeCharacterReligionEffect, religionTarget) == 0x50);
static_assert(sizeof(CChangeCharacterReligionEffect) == 0x58);

struct FixedMessageBuffer { // GUESS: fixed-capacity 512-byte message buffer
    char text[0x200]; // +0x000 GUESS: formatted message text
    i32 length; // +0x200 GUESS: clamped message length
};

static_assert(__builtin_offsetof(FixedMessageBuffer, text) == 0x000);
static_assert(__builtin_offsetof(FixedMessageBuffer, length) == 0x200);
static_assert(sizeof(FixedMessageBuffer) == 0x204);

struct ErrorStringView { // GUESS: non-owning string view for error reporting
    const char* text; // +0x00 GUESS: pointer to message text
    u32 length; // +0x08 GUESS: text length
    u8 ownsBuffer; // +0x0C GUESS: buffer ownership flag
    u8 pad_0d[3];
};

static_assert(__builtin_offsetof(ErrorStringView, text) == 0x00);
static_assert(__builtin_offsetof(ErrorStringView, length) == 0x08);
static_assert(__builtin_offsetof(ErrorStringView, ownsBuffer) == 0x0C);
static_assert(sizeof(ErrorStringView) == 0x10);

extern "C" const char kInvalidScopeFormat[]; // GUESS: format string for null target error
extern "C" const char kTargetLabel_ChangeCharacterReligionEffect[]; // GUESS: label argument for null target error

extern "C" EU5_ABI Character* Character_ResolveById(const u32* characterId); // GUESS: resolves character object from id
extern "C" EU5_ABI void ScopeExpression_Evaluate(
    TargetEvaluator* target,
    ScopeValue* outScope,
    ScopeContext* scopeContext,
    ScriptLocation* sourceLocation,
    u32 unknownFlag0,
    u32 unknownFlag1); // GUESS: evaluates target scope expression
extern "C" EU5_ABI Religion* Religion_ResolveById(const u32* religionId); // GUESS: resolves religion object from id
extern "C" EU5_ABI void ChangeCharacterReligion(Character* character, Religion* religion, bool notifyOrUpdate); // GUESS: changes character religion
extern "C" EU5_ABI i32 FormatString(char* buffer, u32 capacity, const char* format, ...); // GUESS: formats message into fixed buffer
extern "C" EU5_ABI u64 MeasureString(const char* text); // GUESS: measures null-terminated string length
extern "C" EU5_ABI void ReportEffectError(CChangeCharacterReligionEffect* self, const ErrorStringView* message); // GUESS: reports script effect error

extern "C" EU5_ABI void ChangeCharacterReligionEffect_Execute(
    CChangeCharacterReligionEffect* self,
    ScopeContext* scopeContext); // GUESS: executes change-character-religion script effect
