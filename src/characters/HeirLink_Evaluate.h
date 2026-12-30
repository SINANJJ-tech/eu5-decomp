#pragma once
#include "../common/abi.h"

using Byte = unsigned char;
using Id = unsigned;

struct Scope { // GUESS: script scope value
    unsigned short kind; // +0x00 GUESS: scope type tag
    unsigned short flags; // +0x02 GUESS: scope flags
    Byte padding[4]; // +0x04
    unsigned long long value; // +0x08 GUESS: scope payload id
};

struct Context { // GUESS: script evaluation context
    Scope* current; // +0x00 GUESS: active scope
};

struct Validity; // GUESS: object validity subobject

struct ValidityVTable { // GUESS: virtual table for validity check
    void* unknown_00; // +0x00
    Byte (EU5_ABI *isValid)(Validity*); // +0x08 GUESS: returns nonzero if object is valid
};

struct Validity { // GUESS: object validity subobject
    ValidityVTable* vtable; // +0x00 GUESS: virtual table pointer

    bool check() { return vtable->isValid(this) != 0; }
};

struct HeirReference {}; // GUESS: opaque reference to an heir character

struct Government { // GUESS: country government subobject
    Byte unknown_00[0x120]; // +0x00
    HeirReference heir; // +0x120 GUESS: reference to current heir
};

struct Character { // GUESS: character object
    Byte unknown_00[8]; // +0x00
    Id id; // +0x08 GUESS: character identifier
};

struct Country { // GUESS: country object
    Byte unknown_00[8]; // +0x00
    Validity validity; // +0x08 GUESS: validity subobject
    Byte unknown_10[0x33e0 - 16]; // +0x10
    Government government; // +0x33e0 GUESS: country government data
};

struct HeirLink;

extern "C" EU5_ABI Country* Country_ResolveById(Id* id); // GUESS: resolves country from scope id
extern "C" Government* gFallbackGovernment; // GUESS: fallback shared government
extern "C" EU5_ABI Character* Character_ResolveById2(HeirReference* ref); // GUESS: resolves heir character from reference

extern "C" EU5_ABI Scope* HeirLink_Evaluate(HeirLink*, Scope* out, Context* context); // GUESS: evaluates heir link from current country scope
