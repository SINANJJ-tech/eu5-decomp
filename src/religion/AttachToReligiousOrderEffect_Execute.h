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
static_assert(sizeof(bool) == 1);
static_assert(sizeof(void*) == 8);

constexpr u16 kTargetScopeTag = 7U;            // GUESS: target entity scope type tag
constexpr u16 kReligiousOrderScopeTag = 0x8AU; // GUESS: religious order scope type tag
constexpr u32 kInvalidOrderId = 0xFFFFFFFFU;   // GUESS: sentinel for invalid religious order id

struct TargetObject;   // GUESS: entity attachable to a religious order
struct ReligiousOrder; // GUESS: religious order object

struct ScopeValue { // GUESS: tagged scope value
    u16 type;     // +0x00 // GUESS: scope type identifier
    u8 pad_02[6]; // +0x02
    u64 data;     // +0x08 // GUESS: scope payload value
};
static_assert(__builtin_offsetof(ScopeValue, type) == 0x00);
static_assert(__builtin_offsetof(ScopeValue, data) == 0x08);
static_assert(sizeof(ScopeValue) == 0x10);

struct EffectContext { // GUESS: effect execution context
    ScopeValue* currentScope; // +0x00 // GUESS: active scope value
};
static_assert(__builtin_offsetof(EffectContext, currentScope) == 0x00);

struct TargetVTable { // GUESS: target object virtual table
    void* pad_00[12];                            // +0x00
    bool (EU5_ABI *isValid)(TargetObject* self); // +0x60 // GUESS: checks whether target is valid
};
static_assert(__builtin_offsetof(TargetVTable, isValid) == 0x60);

struct TargetObject { // GUESS: entity attachable to a religious order
    const TargetVTable* vtable; // +0x00 // GUESS: virtual table pointer
};
static_assert(__builtin_offsetof(TargetObject, vtable) == 0x00);

struct TargetRegistry { // GUESS: global registry of target objects
    u8 pad_00[0x150];       // +0x000
    TargetObject** entries; // +0x150 // GUESS: array of target object pointers
    u8 pad_158[0x04];       // +0x158
    i32 count;              // +0x15C // GUESS: number of registered targets
};
static_assert(__builtin_offsetof(TargetRegistry, entries) == 0x150);
static_assert(__builtin_offsetof(TargetRegistry, count) == 0x15C);

struct EffectEvalMeta { // GUESS: effect evaluation metadata subobject
    u8 unknown_00[0x40]; // +0x00
};

struct ScopeAccessor { // GUESS: religious order scope evaluator subobject
    u8 unknown_00[1]; // +0x00
};

struct CAttachToReligiousOrderEffect {
    u8 pad_00[0x10];                      // +0x00
    EffectEvalMeta evalMeta;              // +0x10 // GUESS: scope evaluation metadata
    ScopeAccessor religiousOrderAccessor; // +0x50 // GUESS: religious order scope accessor
};
static_assert(__builtin_offsetof(CAttachToReligiousOrderEffect, evalMeta) == 0x10);
static_assert(__builtin_offsetof(CAttachToReligiousOrderEffect, religiousOrderAccessor) == 0x50);

struct ReligiousOrderVTable { // GUESS: religious order virtual table
    void* unknown_00;                              // +0x00
    bool (EU5_ABI *isValid)(ReligiousOrder* self); // +0x08 // GUESS: checks whether religious order is valid
};
static_assert(__builtin_offsetof(ReligiousOrderVTable, isValid) == 0x08);

struct ReligiousOrder { // GUESS: religious order object
    const ReligiousOrderVTable* vtable; // +0x00 // GUESS: virtual table pointer
    u32 id;                             // +0x08 // GUESS: religious order identifier
};
static_assert(__builtin_offsetof(ReligiousOrder, vtable) == 0x00);
static_assert(__builtin_offsetof(ReligiousOrder, id) == 0x08);

extern "C" TargetRegistry* const gGameState; // GUESS: pointer to global target registry
extern "C" TargetObject* const gDefaultLocation; // GUESS: fallback invalid target object
extern "C" EU5_ABI void ScopeExpression_Evaluate(ScopeAccessor* accessor, ScopeValue* outScope, EffectContext* context, EffectEvalMeta* evalMeta, u32 flagA, u32 flagB); // GUESS: evaluates scope accessor expression
extern "C" EU5_ABI ReligiousOrder* ResolveTargetObject(u32* orderId); // GUESS: resolves religious order pointer from id
extern "C" EU5_ABI void AttachTargetToReligiousOrder(ReligiousOrder* order, TargetObject* target); // GUESS: attaches target object to religious order
extern "C" EU5_ABI void SetTargetReligiousOrderId(TargetObject* target, u32 orderId); // GUESS: records religious order id on target

extern "C" EU5_ABI void AttachToReligiousOrderEffect_Execute(CAttachToReligiousOrderEffect* effect, EffectContext* context); // GUESS: attaches the scoped target to a religious order
