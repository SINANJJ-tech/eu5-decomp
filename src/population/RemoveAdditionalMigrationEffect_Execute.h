#pragma once
#include "../common/abi.h"

struct ScriptScopeObject { // GUESS: current script scope holding a type tag and entity ID
    unsigned short tag; // +0x00 GUESS: scope type tag
    unsigned char pad_02[6];
    unsigned int value; // +0x08 GUESS: scope entity ID
};

struct ScopeVariant { // GUESS: tagged scope value used for expression evaluation
    union {
        unsigned int initial; // +0x00 GUESS: initial ID passed to source lookup
        unsigned short tag;   // +0x00 GUESS: type tag written by scope evaluator
    };
    unsigned char pad_04[4];
    unsigned int value;       // +0x08 GUESS: resolved entity ID
    unsigned char pad_0C[4];
};

struct MigrationTargetHandle { // GUESS: wrapper holding a resolved target ID
    unsigned char pad_00[8];
    unsigned int value; // +0x08 GUESS: resolved target ID
};

struct CRemoveAdditionalMigrationEffect {
    unsigned char pad_00[0x10];
    unsigned char unknown_10[8]; // +0x10
    unsigned char pad_18[0x38];
    unsigned char unknown_50[8]; // +0x50
    unsigned char pad_58[0x80];
    unsigned char unknown_D8[8]; // +0xD8
};

enum ScopeTag : unsigned short { // GUESS: expected script scope type tags
    kUnknownScopeTagSource = 0x14,    // GUESS: expected tag for the root scope
    kUnknownScopeTagTarget = 0x16,    // GUESS: expected tag for the first evaluated expression
    kUnknownScopeTagSecondary = 0x38, // GUESS: expected tag for the second evaluated expression
};

constexpr unsigned int kInvalidEntityId = 0xFFFFFFFFu; // GUESS: sentinel ID when tag does not match

extern "C" EU5_ABI void* ResolveTargetScope(ScopeVariant* variant); // GUESS: resolves the source entity pointer from the scope ID
extern "C" EU5_ABI void ScopeExpression_Evaluate(
    void* expression,
    ScopeVariant* outVariant,
    ScriptScopeObject** scopeSlot,
    void* contextData,
    unsigned int flagsA,
    unsigned int flagsB); // GUESS: evaluates an embedded scope expression into a variant
extern "C" EU5_ABI MigrationTargetHandle* ResolveSecondScope(unsigned int* entityId); // GUESS: resolves the target handle from an entity ID
extern "C" EU5_ABI void* CabinetAction_ResolveById(unsigned int* entityId);                  // GUESS: resolves the secondary entity pointer from an entity ID
extern "C" EU5_ABI unsigned long long RemoveAdditionalMigration(
    void* sourceEntity,
    unsigned int targetId,
    void* secondaryEntity); // GUESS: removes the additional migration entry between the resolved entities

extern "C" EU5_ABI unsigned long long RemoveAdditionalMigrationEffect_Execute(
    CRemoveAdditionalMigrationEffect* self,
    ScriptScopeObject** scopeSlot); // GUESS: resolves effect arguments and executes migration removal
