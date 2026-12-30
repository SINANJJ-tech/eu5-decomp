#pragma once
#include "../common/abi.h"

struct Scope { // GUESS: script scope reference
    unsigned short kind; // +0x00 // GUESS: scope type tag
    unsigned char padding_02[6]; // +0x02
    unsigned int id; // +0x08 // GUESS: target object ID
    unsigned int unknown_0c; // +0x0c

    unsigned int as(unsigned short required) const {
        return kind == required ? id : ~0u;
    }
};

struct TriggerContext { // GUESS: trigger evaluation context
    Scope* current; // +0x00 // GUESS: current active scope
};

struct Rebel { // GUESS: rebel faction record
    unsigned char unknown_00[0x18c]; // +0x00
    unsigned int eligibility; // +0x18c // GUESS: nonzero when rebel can be supported
};

struct CharacterData { // GUESS: character data block
    unsigned char unknown_00[0x1c0]; // +0x00
    unsigned int supportedRebelId; // +0x1c0 // GUESS: ID of rebel supported by this character
};

struct Character { // GUESS: character record
    unsigned char unknown_00[0x190]; // +0x00
    CharacterData* data; // +0x190 // GUESS: pointer to character data block
};

struct RebelIsSupportedByCharacter;

struct RebelIsSupportedByCharacterVtable { // GUESS: virtual method table for trigger
    void* unknown_00; // +0x00
    void* (EU5_ABI *getEnvironment)(RebelIsSupportedByCharacter* self); // +0x08 // GUESS: returns trigger evaluation environment
};

struct ScopeExpression { // GUESS: opaque target scope expression
    unsigned char unknown_00; // +0x00
};

struct RebelIsSupportedByCharacter {
    RebelIsSupportedByCharacterVtable* vtable; // +0x00 // GUESS: virtual method table
    unsigned char unknown_08[0x38]; // +0x08
    ScopeExpression target; // +0x40 // GUESS: target character expression
};

extern "C" EU5_ABI Rebel* Rebel_ResolveById(unsigned int* id); // GUESS: looks up a rebel by ID
extern "C" EU5_ABI void ScopeExpression_Evaluate(ScopeExpression* expression, Scope* outScope, TriggerContext* context, void* environment, unsigned int arg5, unsigned int arg6); // GUESS: evaluates a target scope expression
extern "C" EU5_ABI Character* Character_ResolveById2(unsigned int* id); // GUESS: looks up a character by ID
extern "C" CharacterData* gFallbackCharacterStats; // GUESS: shared fallback character data pointer

extern "C" EU5_ABI bool RebelIsSupportedByCharacter_Evaluate(RebelIsSupportedByCharacter* trigger, TriggerContext* context); // GUESS: checks whether the target character supports the current rebel
