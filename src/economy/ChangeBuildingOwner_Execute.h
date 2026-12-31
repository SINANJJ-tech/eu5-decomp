#pragma once
#include "../common/abi.h"

enum : unsigned short { // GUESS: scope tag constants
    kOwnerTag = 8, // GUESS: tag for owner scope data
    kBuildingTag = 0x2C, // GUESS: tag for building scope data
};

enum : unsigned int { // GUESS: identifier sentinel constants
    kInvalidId = 0xFFFFFFFFu, // GUESS: sentinel for missing identifier
};

struct TaggedScopeData { // GUESS: tagged scope value record
    unsigned short tag; // +0x00 // GUESS: scope type tag
    char pad_02[6]; // +0x02
    unsigned int value; // +0x08 // GUESS: scope object identifier
};

struct BuildingOwnerParam { // GUESS: parameter wrapper holding tagged scope data
    TaggedScopeData* data; // +0x00 // GUESS: pointer to tagged scope data
};

struct CChangeBuildingOwner {
    char pad_00[0x10]; // +0x00
    void* subObject; // +0x10 // GUESS: effect sub-object reference
    char pad_18[0x38]; // +0x18
    void* context; // +0x50 // GUESS: dynamic target evaluator context
    char pad_58[4]; // +0x58
    volatile unsigned int status; // +0x5C // GUESS: flag selecting dynamic target evaluation
};

struct ValidatedObject; // GUESS: object supporting virtual validity check

using IsObjectValidFn = bool (EU5_ABI*)(ValidatedObject* obj); // GUESS: virtual validity check

struct ValidatedObjectVTable { // GUESS: virtual function table for validated object
    void* unknown_00; // +0x00
    IsObjectValidFn isValid; // +0x08 // GUESS: returns whether the object is valid
};

struct ValidatedObject { // GUESS: object with validity vtable
    ValidatedObjectVTable* vtable; // +0x00 // GUESS: virtual function table pointer
};

struct OwnerLookupResult { // GUESS: result record returned by owner lookup
    char pad_00[8]; // +0x00
    ValidatedObject object; // +0x08 // GUESS: resolved owner object
    volatile unsigned int ownerId; // +0x10 // GUESS: resolved owner identifier
};

union QuerySlot { // GUESS: union of query id and evaluator result tag
    unsigned int dword; // +0x00 // GUESS: 32-bit identifier
    unsigned short word; // +0x00 // GUESS: 16-bit result tag
};

struct ChangeBuildingOwnerFrame { // GUESS: stack layout for building owner lookup
    char shadow[0x20]; // +0x00
    char pad_20[0x1C]; // +0x20
    unsigned int evaluatedOwnerId; // +0x3C // GUESS: resolved owner id from dynamic evaluator
    QuerySlot querySlot; // +0x40 // GUESS: lookup query and evaluator output slot
    char pad_44[4]; // +0x44
    volatile unsigned int evaluatedValue; // +0x48 // GUESS: output value written by evaluator
    char pad_4C[4]; // +0x4C
};

extern "C" EU5_ABI ValidatedObject* ResolveBuildingById(unsigned int* id, BuildingOwnerParam* param); // GUESS: looks up building object by id
extern "C" EU5_ABI void ScopeExpression_Evaluate(void** context, unsigned int* outSlot, BuildingOwnerParam* param, void** subObject, unsigned int arg5, unsigned int arg6); // GUESS: evaluates dynamic target into output slot
extern "C" EU5_ABI void* Country_ResolveById2(void* id); // GUESS: looks up owner result record by id
extern "C" EU5_ABI void SetBuildingOwner(ValidatedObject* building, unsigned int ownerId); // GUESS: assigns new owner id to building

extern "C" EU5_ABI void ChangeBuildingOwner_Execute(void* ownerParam, void* paramParam); // GUESS: executes building owner change effect
