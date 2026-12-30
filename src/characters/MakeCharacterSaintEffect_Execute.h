#pragma once
#include "../common/abi.h"

using Byte = unsigned char;
using Id = unsigned;

struct Scope { // GUESS: script scope value
    unsigned short kind; // +0x00 GUESS: scope type tag
    Byte padding[6]; // +0x02
    unsigned long long payload; // +0x08 GUESS: scope payload id

    Id idFor(unsigned short expected) const {
        return kind == expected ? static_cast<Id>(payload) : ~Id{0};
    }
};

struct Context { // GUESS: script evaluation context
    Scope* current; // +0x00 GUESS: active scope
};

struct CountrySelector { // GUESS: optional country target selector
    Byte unknown_00[12]; // +0x00
    unsigned present; // +0x0c GUESS: nonzero when selector is configured
};

struct MakeCharacterSaintEffect {
    Byte unknown_00[16]; // +0x00
    Byte metadata[64]; // +0x10 GUESS: effect evaluation metadata
    CountrySelector selector; // +0x50 GUESS: optional country target selector
};

struct Character; // GUESS: character object
struct SaintService; // GUESS: religion or saint service object

struct ObjectReference { // GUESS: handle referencing a game object
    Id id; // +0x00 GUESS: referenced object identifier
};

struct Country { // GUESS: country object
    Byte unknown_00[0x43b4]; // +0x00
    ObjectReference serviceRef; // +0x43b4 GUESS: reference to country saint service
};

struct SaintOptions { // GUESS: options passed to saint creation
    unsigned unknown_00; // +0x00
    Id unknown_04; // +0x04
};

extern "C" EU5_ABI Character* Character_ResolveById(Id* id); // GUESS: resolves character from scope id
extern "C" EU5_ABI Country* Country_ResolveById2(Id* id); // GUESS: resolves country from scope id
extern "C" EU5_ABI void ScopeExpression_Evaluate(CountrySelector* selector, Scope* outScope, Context* context, Byte* metadata, unsigned unknownA, unsigned unknownB); // GUESS: evaluates target country selector into a scope
extern "C" EU5_ABI SaintService* Religion_ResolveById(ObjectReference* ref); // GUESS: resolves saint service from reference
extern "C" EU5_ABI void MakeCharacterSaint(SaintService* service, Character* subject, Country* country, unsigned unknownFlag, SaintOptions* options); // GUESS: makes a character a saint in the given service and country

extern "C" EU5_ABI void MakeCharacterSaintEffect_Execute(MakeCharacterSaintEffect* effect, Context* context); // GUESS: executes effect to make current character a saint
