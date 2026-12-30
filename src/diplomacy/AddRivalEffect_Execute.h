#pragma once
#include "../common/abi.h"

constexpr unsigned short kCountryScopeTag = 8u; // GUESS: scope tag ID for country
constexpr unsigned int kInvalidCountryId = 0xFFFFFFFFu; // GUESS: sentinel for invalid country ID
constexpr unsigned long long kDiplomacyDataOffset = 0x39F8ull; // GUESS: byte offset to diplomacy subobject

struct TaggedValue { // GUESS: tagged scope value
    union TagView { // GUESS: dual-width tag view
        unsigned int tagDword; // +0x00 GUESS: 32-bit tag view
        unsigned short tag; // +0x00 GUESS: 16-bit tag view
    } view; // +0x00 GUESS: tag storage
    unsigned int padding04; // +0x04
    unsigned int value; // +0x08 GUESS: 32-bit payload ID
};

struct StackLookupBlock { // GUESS: stack layout pairing override code with tagged value
    unsigned int fallbackCode; // +0x00 GUESS: extracted target ID on override path
    TaggedValue taggedValue; // +0x04 GUESS: tagged value passed to scope helpers
};

class CAddRivalEffect {
public:
    void* vtable; // +0x00 GUESS: virtual table pointer
    unsigned char padding08[0x08]; // +0x08
    unsigned char sourceScope[0x40]; // +0x10 GUESS: source scope field
    unsigned char targetScope[0x0C]; // +0x50 GUESS: target scope field
    unsigned int hasTargetOverride; // +0x5C GUESS: nonzero evaluates target scope override
};

static_assert(sizeof(TaggedValue) == 12, "TaggedValue size");
static_assert(__builtin_offsetof(TaggedValue, value) == 8, "TaggedValue.value offset");
static_assert(sizeof(StackLookupBlock) == 16, "StackLookupBlock size");
static_assert(__builtin_offsetof(StackLookupBlock, taggedValue) == 4, "StackLookupBlock.taggedValue offset");
static_assert(__builtin_offsetof(CAddRivalEffect, sourceScope) == 0x10, "sourceScope offset");
static_assert(__builtin_offsetof(CAddRivalEffect, targetScope) == 0x50, "targetScope offset");
static_assert(__builtin_offsetof(CAddRivalEffect, hasTargetOverride) == 0x5C, "hasTargetOverride offset");

extern "C" EU5_ABI unsigned long long Country_ResolveById2(void* lookupData); // GUESS: resolves country pointer from ID
extern "C" EU5_ABI unsigned long long ScopeExpression_Evaluate(
    void* targetScope,
    TaggedValue* outValue,
    TaggedValue** valueRef,
    void* sourceScope,
    int flagsA,
    int flagsB); // GUESS: evaluates target scope into tagged value
extern "C" EU5_ABI unsigned long long AddRivalToCountry(void* diplomacyData, unsigned long long rivalCountry); // GUESS: adds rival country to diplomacy data

extern "C" EU5_ABI unsigned long long AddRivalEffect_Execute(
    CAddRivalEffect* self,
    TaggedValue** valueRef); // GUESS: resolves both countries and adds rival
