#pragma once
#include "../common/abi.h"

struct Scope { // GUESS: script scope reference
    union {
        unsigned int header; // +0x00 // GUESS: combined scope tag and flags
        unsigned short kind; // +0x00 // GUESS: scope type tag
    };
    unsigned char padding_04[4]; // +0x04
    long long value; // +0x08 // GUESS: scope payload value
};

struct ScopeContext { // GUESS: script evaluation context
    Scope* current; // +0x00 // GUESS: current active scope
};

struct Dynasty; // GUESS: dynasty record

struct DynastyVtable { // GUESS: virtual method table for dynasty
    void* unknown_00; // +0x00
    unsigned char (EU5_ABI *isValid)(Dynasty* self); // +0x08 // GUESS: returns nonzero if dynasty is valid
};

struct Dynasty { // GUESS: dynasty record
    DynastyVtable* vtable; // +0x00 // GUESS: virtual method table
    unsigned char unknown_08[0x198]; // +0x08
    unsigned short homeIndex; // +0x1a0 // GUESS: index into location registry
};

struct Location { // GUESS: map location record
    unsigned char unknown_00[0x20]; // +0x00
    int id; // +0x20 // GUESS: location identifier
};

struct LocationRegistry { // GUESS: registry of map locations
    unsigned char unknown_00[0x150]; // +0x00
    Location** entries; // +0x150 // GUESS: array of location pointers
    unsigned int unknown_158; // +0x158
    int count; // +0x15c // GUESS: number of location entries
};

struct DynastyHomeLink;

extern "C" EU5_ABI Dynasty* Dynasty_ResolveById(unsigned int* id); // GUESS: looks up a dynasty by ID
extern "C" LocationRegistry* gLocationRegistry; // GUESS: global location registry pointer
extern "C" Location* gDefaultLocation; // GUESS: default location fallback pointer

extern "C" EU5_ABI Scope* DynastyHomeLink_Resolve(DynastyHomeLink*, Scope* out, ScopeContext* context); // GUESS: resolves the home location scope for the current dynasty scope
