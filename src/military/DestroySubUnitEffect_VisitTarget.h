#pragma once
#include "../common/abi.h"

static_assert(sizeof(unsigned char) == 1);
static_assert(sizeof(unsigned short) == 2);
static_assert(sizeof(unsigned int) == 4);
static_assert(sizeof(unsigned long long) == 8);
static_assert(sizeof(void*) == 8);

struct CDestroySubUnitEffect {
    unsigned char unknown_00; // +0x00
};

struct ScopeObject { // GUESS: tagged script scope value
    unsigned short type; // +0x00, GUESS: scope type identifier
    unsigned short flags; // +0x02, GUESS: scope flags
    unsigned char pad_04[4];
    unsigned long long value; // +0x08, GUESS: object ID stored in scope
};
static_assert(__builtin_offsetof(ScopeObject, type) == 0x00);
static_assert(__builtin_offsetof(ScopeObject, flags) == 0x02);
static_assert(__builtin_offsetof(ScopeObject, pad_04) == 0x04);
static_assert(__builtin_offsetof(ScopeObject, value) == 0x08);
static_assert(sizeof(ScopeObject) == 0x10);

struct EffectContext { // GUESS: execution context holding current scope
    const ScopeObject* scope; // +0x00, GUESS: pointer to current scope
};
static_assert(__builtin_offsetof(EffectContext, scope) == 0x00);
static_assert(sizeof(EffectContext) == 0x08);

struct SubUnit; // GUESS: sub-unit game object

struct SubUnitVTable { // GUESS: virtual table for SubUnit
    const void* unknown_00; // +0x00
    unsigned int (EU5_ABI *isValid)(SubUnit* self); // +0x08, GUESS: returns non-zero low byte if valid
};
static_assert(__builtin_offsetof(SubUnitVTable, unknown_00) == 0x00);
static_assert(__builtin_offsetof(SubUnitVTable, isValid) == 0x08);
static_assert(sizeof(SubUnitVTable) == 0x10);

struct SubUnit { // GUESS: sub-unit game object
    const SubUnitVTable* vtable; // +0x00, GUESS: virtual table pointer
    unsigned int id; // +0x08, GUESS: sub-unit identifier
    unsigned char pad_0c[4];
};
static_assert(__builtin_offsetof(SubUnit, vtable) == 0x00);
static_assert(__builtin_offsetof(SubUnit, id) == 0x08);
static_assert(sizeof(SubUnit) == 0x10);

struct SubUnitVisitor; // GUESS: visitor receiving resolved sub-unit scope

struct SubUnitVisitorVTable { // GUESS: virtual table for SubUnitVisitor
    const void* unknown_00; // +0x00
    void (EU5_ABI *visit)( // +0x08, GUESS: visits the resolved sub-unit scope
        SubUnitVisitor* self,
        const ScopeObject* targetScope,
        const void* unknown_arg3,
        const void* unknown_arg4,
        CDestroySubUnitEffect* effect,
        EffectContext* context,
        const void* unknown_arg7,
        const void* unknown_arg8);
};
static_assert(__builtin_offsetof(SubUnitVisitorVTable, unknown_00) == 0x00);
static_assert(__builtin_offsetof(SubUnitVisitorVTable, visit) == 0x08);
static_assert(sizeof(SubUnitVisitorVTable) == 0x10);

struct SubUnitVisitor { // GUESS: visitor receiving resolved sub-unit scope
    const SubUnitVisitorVTable* vtable; // +0x00, GUESS: virtual table pointer
};
static_assert(__builtin_offsetof(SubUnitVisitor, vtable) == 0x00);
static_assert(sizeof(SubUnitVisitor) == 0x08);

extern "C" EU5_ABI SubUnit* ResolveUnit(const unsigned int* id); // GUESS: resolves sub-unit ID to SubUnit

extern "C" EU5_ABI unsigned int DestroySubUnitEffect_VisitTarget( // GUESS: resolves scoped sub-unit and notifies visitor
    CDestroySubUnitEffect* effect,
    EffectContext* context,
    SubUnitVisitor* visitor);
