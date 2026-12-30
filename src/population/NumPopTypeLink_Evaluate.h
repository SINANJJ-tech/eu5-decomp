#pragma once
#include "../common/abi.h"

using Byte = unsigned char;
using Value = unsigned long long;

struct Scope { // GUESS: script scope value
    unsigned short kind; // +0x00 GUESS: scope type tag
    unsigned short flags; // +0x02 GUESS: scope flags
    unsigned padding; // +0x04
    Value value; // +0x08 GUESS: scope numeric or id payload
};

struct PopType; // GUESS: population type object

struct PopTypeVTable { // GUESS: virtual table for population type
    Byte (EU5_ABI *isValid)(PopType*); // +0x00 GUESS: returns nonzero if pop type is valid
};

struct PopType { // GUESS: population type object
    PopTypeVTable* vtable; // +0x00 GUESS: virtual table pointer
};

struct LinkArgument { // GUESS: link argument wrapper
    void* unknown_00; // +0x00
    PopType* type; // +0x08 GUESS: requested population type
};

struct Context { // GUESS: script evaluation context
    Scope* current; // +0x00 GUESS: active scope
    Byte unknown_08[32]; // +0x08
    LinkArgument* argument; // +0x28 GUESS: link argument
};

struct Population; // GUESS: location population container
struct Location; // GUESS: map location object

struct LocationVTable { // GUESS: virtual table for location
    void* unknown_00[12]; // +0x00
    Byte (EU5_ABI *isValid)(Location*); // +0x60 GUESS: returns nonzero if location is valid
};

struct Location { // GUESS: map location object
    LocationVTable* vtable; // +0x00 GUESS: virtual table pointer
    Byte unknown_08[0xd30 - 8]; // +0x08
    Population* population; // +0xd30 GUESS: location population data
};

struct LocationRegistry { // GUESS: table of locations indexed by id
    Byte unknown_00[0x150]; // +0x00
    Location** entries; // +0x150 GUESS: array of location pointers
    unsigned padding; // +0x158
    int count; // +0x15c GUESS: number of entries in table
};

struct NumPopTypeLink;

extern "C" Location* volatile gDefaultLocation; // GUESS: fallback location when lookup fails
extern "C" unsigned gLocationRegistryReady; // GUESS: nonzero when location registry is available
extern "C" LocationRegistry* gGameState; // GUESS: global registry of locations
extern "C" Population* gSharedPopulation; // GUESS: fallback shared population data
extern "C" EU5_ABI Value* LookupPopTypeCount(Population* population, PopType* type); // GUESS: looks up population count for a pop type

extern "C" EU5_ABI Scope* NumPopTypeLink_Evaluate(NumPopTypeLink*, Scope* out, Context* context); // GUESS: evaluates population count for a pop type in current location
