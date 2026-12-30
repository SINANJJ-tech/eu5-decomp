#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(unsigned short) == 2);
static_assert(sizeof(int) == 4);
static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(long long) == 8);
static_assert(sizeof(unsigned long long) == 8);
static_assert(sizeof(void*) == 8);

struct ScopeTarget { // GUESS: tagged scope target value
    unsigned short scopeType; // +0x00 // GUESS: scope type tag
    unsigned char pad02[6];
    unsigned int objectId; // +0x08 // GUESS: target object ID
};

static_assert(__builtin_offsetof(ScopeTarget, scopeType) == 0x00);
static_assert(__builtin_offsetof(ScopeTarget, objectId) == 0x08);

struct ScopeContext { // GUESS: effect execution scope context
    const ScopeTarget* target; // +0x00 // GUESS: active scope target
    unsigned char pad08[0x20];
    void* extraContext; // +0x28 // GUESS: auxiliary context pointer for value evaluation
};

static_assert(__builtin_offsetof(ScopeContext, target) == 0x00);
static_assert(__builtin_offsetof(ScopeContext, extraContext) == 0x28);

struct EffectMeta { // GUESS: effect source metadata
    unsigned char unknown_00[1];
};

struct ScriptValueExpr { // GUESS: script value expression
    unsigned char unknown_00[1];
};

struct CAddPopSatisfactionEffect {
    unsigned char pad00[0x10];
    EffectMeta effectMeta; // +0x10 // GUESS: effect metadata passed to value evaluator
    unsigned char pad11[0x2F];
    ScriptValueExpr satisfactionExpr; // +0x40 // GUESS: satisfaction delta expression
};

static_assert(__builtin_offsetof(CAddPopSatisfactionEffect, effectMeta) == 0x10);
static_assert(__builtin_offsetof(CAddPopSatisfactionEffect, satisfactionExpr) == 0x40);

struct Pop; // GUESS: pop entity object

struct PopVTable { // GUESS: virtual method table for pop
    void* unknown_00;
    bool (EU5_ABI *isValid)(Pop* self); // +0x08 // GUESS: returns true if pop is valid
};

static_assert(__builtin_offsetof(PopVTable, isValid) == 0x08);

struct Pop { // GUESS: pop entity object
    const PopVTable* vtable; // +0x00 // GUESS: virtual method table pointer
    unsigned char pad08[0xF0];
    long long satisfactionDelta; // +0xF8 // GUESS: fixed-point satisfaction modifier
    unsigned char pad100[0x08];
    long long satisfaction; // +0x108 // GUESS: clamped fixed-point satisfaction value
};

static_assert(__builtin_offsetof(Pop, vtable) == 0x00);
static_assert(__builtin_offsetof(Pop, satisfactionDelta) == 0xF8);
static_assert(__builtin_offsetof(Pop, satisfaction) == 0x108);

struct FixedBuffer512 { // GUESS: fixed-size 512-byte text buffer
    char text[0x200]; // +0x00 // GUESS: formatted character buffer
    int length; // +0x200 // GUESS: clamped character length
};

static_assert(__builtin_offsetof(FixedBuffer512, text) == 0x00);
static_assert(__builtin_offsetof(FixedBuffer512, length) == 0x200);

struct ErrorStringView { // GUESS: error message string view
    const char* data; // +0x00 // GUESS: pointer to message text
    unsigned int length; // +0x08 // GUESS: message length in bytes
    unsigned char flags; // +0x0C // GUESS: ownership or state flags
    unsigned char pad0d[3];
};

static_assert(__builtin_offsetof(ErrorStringView, data) == 0x00);
static_assert(__builtin_offsetof(ErrorStringView, length) == 0x08);
static_assert(__builtin_offsetof(ErrorStringView, flags) == 0x0C);

extern "C" EU5_ABI Pop* Pop_ResolveById(const unsigned int* popId); // GUESS: resolves pop object by ID
extern "C" EU5_ABI void ValueExpression_Evaluate( // GUESS: evaluates script value expression into fixed-point result
    const ScriptValueExpr* expr,
    long long* outValue,
    ScopeContext* context,
    void* extraContext,
    const EffectMeta* effectMeta);
extern "C" EU5_ABI void RecalculatePopRating( // GUESS: recomputes pop satisfaction into fixed-point result
    Pop* pop,
    long long* outSatisfaction,
    unsigned int flags);
extern "C" EU5_ABI int FormatString( // GUESS: formats text into a bounded buffer
    char* buffer,
    unsigned int capacity,
    const char* format,
    ...);
extern "C" EU5_ABI unsigned int MeasureString(const char* text); // GUESS: returns length of null-terminated string
extern "C" EU5_ABI void ReportEffectError( // GUESS: logs an effect execution error
    CAddPopSatisfactionEffect* self,
    const ErrorStringView* message);

extern "C" const char kInvalidScopeFormat[]; // GUESS: format string for null target error
extern "C" const char kEffectName[]; // GUESS: effect name inserted into error message

extern "C" EU5_ABI void AddPopSatisfactionEffect_Execute( // GUESS: applies satisfaction delta to scoped pop or logs error
    CAddPopSatisfactionEffect* self,
    ScopeContext* context);
