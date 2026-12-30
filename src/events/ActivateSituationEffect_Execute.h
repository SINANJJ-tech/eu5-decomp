#pragma once
#include "../common/abi.h"

struct ScopeEvalBuffer { // GUESS: 16-byte buffer receiving evaluated scope data
    int unknown_00; // +0x00
    int unknown_04; // +0x04
    int unknown_08; // +0x08
    int unknown_0C; // +0x0C
};

struct CActivateSituationEffect {
    unsigned char pad_00[0x10];
    unsigned char unknown_10[8]; // +0x10
    unsigned char pad_18[0x38];
    unsigned char unknown_50[8]; // +0x50
};

struct SituationDefinition; // GUESS: resolved situation descriptor

struct SituationDefinitionVTable { // GUESS: virtual method table for situation descriptors
    bool (EU5_ABI* isValid)(SituationDefinition* self); // +0x00 GUESS: returns true if the situation definition is valid
};

struct SituationDefinition { // GUESS: resolved situation descriptor
    const SituationDefinitionVTable* vtable; // +0x00 GUESS: virtual method table pointer
    unsigned char pad_08[0x08];
    int situationIndex;                      // +0x10 GUESS: index into the situation instance table
};

struct SituationTable { // GUESS: lookup table of active situation instance pointers
    unsigned char pad_0000[0x2478];
    unsigned long long entriesAddress; // +0x2478 GUESS: base address of pointer array
    unsigned char pad_2480[0x04];
    int entryCount;                    // +0x2484 GUESS: number of entries in the pointer array
};

struct GameState { // GUESS: global game state
    unsigned char pad_00[0x108];
    SituationTable* situationTable; // +0x108 GUESS: pointer to the situation lookup table
};

extern "C" GameState* gGameState; // GUESS: global game state
extern "C" void* gFallbackSituationEntry;       // GUESS: fallback situation pointer slot for out-of-range indices

extern "C" EU5_ABI void ScopeExpression_Evaluate(
    void* expression,
    ScopeEvalBuffer* outBuffer,
    void* context,
    void* contextData,
    int flagsA,
    int flagsB); // GUESS: evaluates the target situation expression into a buffer
extern "C" EU5_ABI SituationDefinition* ResolveSituationDefinition(
    ScopeEvalBuffer* buffer); // GUESS: resolves a situation definition from the evaluated buffer
extern "C" EU5_ABI void ActivateSituationInstance(
    void* situationInstance,
    int flag,
    int value); // GUESS: activates the given situation instance

extern "C" EU5_ABI void ActivateSituationEffect_Execute(
    CActivateSituationEffect* self,
    void* context); // GUESS: evaluates the target situation and activates its instance
