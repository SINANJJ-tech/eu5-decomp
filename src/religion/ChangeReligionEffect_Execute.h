#pragma once
#include "../common/abi.h"

using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;
using i32 = int;
using u64 = unsigned long long;

static_assert(sizeof(bool) == 1);
static_assert(sizeof(u8) == 1);
static_assert(sizeof(u16) == 2);
static_assert(sizeof(u32) == 4);
static_assert(sizeof(i32) == 4);
static_assert(sizeof(u64) == 8);
static_assert(sizeof(void*) == 8);

struct ObjectHandle { // GUESS: 32-bit object identifier wrapper
    u32 id; // +0x00 GUESS: object identifier
};
static_assert(sizeof(ObjectHandle) == 0x04);
static_assert(__builtin_offsetof(ObjectHandle, id) == 0x00);

struct ScopeObject { // GUESS: tagged script scope value
    u16 typeTag; // +0x00 GUESS: scope type tag
    u8 pad_02[6];
    u32 objectId; // +0x08 GUESS: object identifier
    u8 pad_0c[4];
};
static_assert(sizeof(ScopeObject) == 0x10);
static_assert(__builtin_offsetof(ScopeObject, typeTag) == 0x00);
static_assert(__builtin_offsetof(ScopeObject, objectId) == 0x08);

struct ScopeContext { // GUESS: current script scope context
    const ScopeObject* currentScope; // +0x00 GUESS: pointer to current scope value
};
static_assert(sizeof(ScopeContext) == 0x08);
static_assert(__builtin_offsetof(ScopeContext, currentScope) == 0x00);

struct SourceLocation { // GUESS: opaque script source location subobject
    u8 unknown_00[1];
};

struct TargetEvaluator { // GUESS: opaque target scope evaluator subobject
    u8 unknown_00[1];
};

struct CChangeReligionEffect {
    u8 pad_00[0x10];
    SourceLocation sourceLocation; // +0x10 GUESS: script source location metadata
    u8 pad_11[0x3F];
    TargetEvaluator targetEvaluator; // +0x50 GUESS: target religion scope evaluator
};
static_assert(__builtin_offsetof(CChangeReligionEffect, sourceLocation) == 0x10);
static_assert(__builtin_offsetof(CChangeReligionEffect, targetEvaluator) == 0x50);

struct SubjectEntity; // GUESS: subject entity whose religion is changed
struct ReligionObject; // GUESS: religion game object

struct ReligionVtable { // GUESS: religion virtual method table
    u8 pad_00[0x08];
    bool (EU5_ABI *isValid)(ReligionObject* self); // +0x08 GUESS: returns whether the religion object is valid
};
static_assert(__builtin_offsetof(ReligionVtable, isValid) == 0x08);

struct ReligionObject { // GUESS: religion game object
    const ReligionVtable* vtable; // +0x00 GUESS: virtual method table pointer
};
static_assert(__builtin_offsetof(ReligionObject, vtable) == 0x00);

struct FixedMessageBuffer { // GUESS: fixed-capacity 512-byte message buffer
    char data[0x200]; // +0x000 GUESS: formatted message text
    i32 length; // +0x200 GUESS: clamped message length
};
static_assert(sizeof(FixedMessageBuffer) == 0x204);
static_assert(__builtin_offsetof(FixedMessageBuffer, data) == 0x00);
static_assert(__builtin_offsetof(FixedMessageBuffer, length) == 0x200);

struct StringSlice { // GUESS: non-owning string slice for error reporting
    const char* data; // +0x00 GUESS: pointer to text bytes
    u32 length; // +0x08 GUESS: text length
    u8 ownsBuffer; // +0x0C GUESS: buffer ownership flag
    u8 pad_0d[3];
};
static_assert(sizeof(StringSlice) == 0x10);
static_assert(__builtin_offsetof(StringSlice, data) == 0x00);
static_assert(__builtin_offsetof(StringSlice, length) == 0x08);
static_assert(__builtin_offsetof(StringSlice, ownsBuffer) == 0x0C);

extern "C" const char kInvalidScopeFormat[]; // GUESS: format string for null target error
extern "C" const char kTargetLabel_ChangeReligionEffect[]; // GUESS: label argument for null target error

extern "C" EU5_ABI SubjectEntity* Country_ResolveById2(const ObjectHandle* handle); // GUESS: resolves subject entity from handle
extern "C" EU5_ABI void ScopeExpression_Evaluate(
    TargetEvaluator* evaluator,
    ScopeObject* outTarget,
    ScopeContext* scope,
    SourceLocation* sourceLocation,
    u32 flagA,
    u32 flagB); // GUESS: evaluates target scope expression
extern "C" EU5_ABI ReligionObject* Religion_ResolveById(const ObjectHandle* handle); // GUESS: resolves religion object from handle
extern "C" EU5_ABI void EnableReligion(ReligionObject* religion, bool enable); // GUESS: enables or disables a religion
extern "C" EU5_ABI void ApplyReligionChange(SubjectEntity* subject, ReligionObject* religion, bool flag); // GUESS: changes subject entity religion
extern "C" EU5_ABI void NotifyReligionChanged(SubjectEntity* subject, ReligionObject* religion); // GUESS: notifies listeners of religion change
extern "C" EU5_ABI i32 FormatString(char* buffer, u32 capacity, const char* format, ...); // GUESS: formats message into fixed buffer
extern "C" EU5_ABI u64 MeasureString(const char* text); // GUESS: measures null-terminated string length
extern "C" EU5_ABI void ReportEffectError(CChangeReligionEffect* self, const StringSlice* message); // GUESS: reports script effect error

extern "C" EU5_ABI void ChangeReligionEffect_Execute(CChangeReligionEffect* self, ScopeContext* scope); // GUESS: executes change-religion script effect
