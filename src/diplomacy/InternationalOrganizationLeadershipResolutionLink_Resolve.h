#pragma once
#include "../common/abi.h"

struct ResolutionObject; // GUESS: international organization object
struct LinkOutput; // GUESS: output scope value
struct LinkInput; // GUESS: input scope value
struct ResolutionSubobject; // GUESS: leadership resolution subobject
struct ResolutionSubobjectVTable; // GUESS: virtual method table for resolution subobject
struct ResolutionResult; // GUESS: leadership resolution result

using ResolutionVirtualFn = ResolutionResult* (EU5_ABI *)(ResolutionSubobject* self, ResolutionSubobjectVTable* vtable, LinkInput** in); // GUESS: virtual getter for leadership resolution

struct LinkOutput { // GUESS: output scope value
    union CodeFlags { // GUESS: packed scope type and flags
        struct Parts { // GUESS: split scope type and flags
            unsigned short code; // +0x00 // GUESS: output scope type code
            unsigned short flags; // +0x02 // GUESS: output scope flags
        } parts; // +0x00 // GUESS: split view
        unsigned int dword; // +0x00 // GUESS: combined 32-bit header
    } codeFlags; // +0x00 // GUESS: scope type and flags header
    unsigned int pad04;
    long long value; // +0x08 // GUESS: resolved scope value
};

struct LinkInput { // GUESS: input scope value
    unsigned short tag; // +0x00 // GUESS: input scope type tag
    unsigned char pad02[6];
    int value; // +0x08 // GUESS: organization identifier
};

struct ResolutionResult { // GUESS: leadership resolution result
    unsigned char pad00[16];
    int value; // +0x10 // GUESS: resolution identifier
};

struct ResolutionSubobject { // GUESS: leadership resolution subobject
    ResolutionSubobjectVTable* vptr; // +0x00 // GUESS: virtual method table pointer
};

struct ResolutionObject { // GUESS: international organization object
    unsigned char pad00[0x60];
    ResolutionSubobject subobject; // +0x60 // GUESS: leadership resolution subobject
};

struct ResolutionSubobjectVTable { // GUESS: virtual method table for resolution subobject
    void* pad00[46];
    ResolutionVirtualFn getLeadershipResolution; // +0x170 // GUESS: retrieves leadership resolution result
};

extern "C" EU5_ABI ResolutionObject* LookupResolutionObject(int* id, LinkOutput* out, LinkInput** in); // GUESS: looks up organization object by identifier

extern "C" EU5_ABI unsigned long long InternationalOrganizationLeadershipResolutionLink_Resolve(void*, LinkOutput* out, LinkInput** in); // GUESS: resolves leadership resolution scope from input scope
