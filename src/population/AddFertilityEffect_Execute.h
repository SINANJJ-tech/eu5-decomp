#pragma once
#include "../common/abi.h"

struct Scope { // GUESS: script scope reference
    unsigned short kind; // +0x00 // GUESS: scope type tag
    unsigned char padding_02[6]; // +0x02
    unsigned int id; // +0x08 // GUESS: target object ID
};

struct EffectContext { // GUESS: effect execution context
    Scope* current; // +0x00 // GUESS: current active scope
    unsigned char unknown_08[0x20]; // +0x08
    void* environment; // +0x28 // GUESS: evaluation environment
};

struct ValueExpression; // GUESS: opaque numeric expression
struct EffectMetadata; // GUESS: opaque effect metadata

struct AddFertilityEffect {
    unsigned char unknown_00[0x10]; // +0x00
    unsigned char metadata[0x30]; // +0x10 // GUESS: inline effect metadata storage
    unsigned char expression[1]; // +0x40 // GUESS: inline fertility delta expression
};

struct CharacterStats; // GUESS: character stats block

struct CharacterStatsVtable { // GUESS: virtual method table for character stats
    void* unknown_00; // +0x00
    unsigned char (EU5_ABI *isValid)(CharacterStats* self); // +0x08 // GUESS: returns nonzero if stats block is valid
};

struct CharacterStats { // GUESS: character stats block
    CharacterStatsVtable* vtable; // +0x00 // GUESS: virtual method table
    unsigned char unknown_08[0xe0]; // +0x08
    unsigned long long fertility; // +0xe8 // GUESS: raw fertility value
};

struct Character { // GUESS: character record
    unsigned char unknown_00[0x190]; // +0x00
    CharacterStats* stats; // +0x190 // GUESS: pointer to character stats
};

extern "C" EU5_ABI Character* Character_ResolveById(unsigned int* id); // GUESS: looks up a character by ID
extern "C" EU5_ABI void ValueExpression_Evaluate(ValueExpression* expression, unsigned long long* outValue, EffectContext* context, void* environment, EffectMetadata* metadata); // GUESS: evaluates a numeric expression
extern "C" CharacterStats* gFallbackCharacterStats; // GUESS: shared fallback character stats pointer

extern "C" EU5_ABI void AddFertilityEffect_Execute(AddFertilityEffect* effect, EffectContext* context); // GUESS: adds an evaluated delta to a character's fertility
