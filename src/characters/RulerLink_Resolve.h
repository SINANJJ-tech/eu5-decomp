#pragma once
#include "../common/abi.h"

struct Scope { // GUESS: script scope reference
    unsigned short kind; // +0x00 // GUESS: scope type tag
    unsigned short flags; // +0x02 // GUESS: scope flags
    unsigned char padding_04[4]; // +0x04
    unsigned long long value; // +0x08 // GUESS: scope payload value
};

struct ScopeContext { // GUESS: script evaluation context
    Scope* current; // +0x00 // GUESS: current active scope
};

struct ValidityObject; // GUESS: validity-checked subobject

struct ValidityVtable { // GUESS: virtual method table for validity subobject
    void* unknown_00; // +0x00
    unsigned char (EU5_ABI *isValid)(ValidityObject* self); // +0x08 // GUESS: returns nonzero if object is valid
};

struct ValidityObject { // GUESS: validity-checked subobject
    ValidityVtable* vtable; // +0x00 // GUESS: virtual method table

    bool check() {
        return vtable->isValid(this) != 0;
    }
};

struct Government { // GUESS: country government record
    unsigned char unknown_00[0x118]; // +0x00
    unsigned int rulerId; // +0x118 // GUESS: ruler character ID
};

struct Country { // GUESS: country record
    unsigned char unknown_00[8]; // +0x00
    ValidityObject validity; // +0x08 // GUESS: validity subobject
    unsigned char unknown_10[0x33d0]; // +0x10
    Government government; // +0x33e0 // GUESS: country government data
};

struct RulerLink;

extern "C" EU5_ABI Country* Country_ResolveById(unsigned int* id); // GUESS: looks up a country by ID
extern "C" Government* gFallbackGovernment; // GUESS: shared fallback government pointer

extern "C" EU5_ABI Scope* RulerLink_Resolve(RulerLink*, Scope* out, ScopeContext* context); // GUESS: resolves the ruler character scope for the current country scope
