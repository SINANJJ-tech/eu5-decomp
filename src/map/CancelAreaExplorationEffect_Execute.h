#pragma once
#include "../common/abi.h"

struct CCancelAreaExplorationEffect {
    char pad0[0x10];
    char unknown_0x10[0x40]; // +0x10
    char unknown_0x50[0x10]; // +0x50
};

struct ScopeEvalBuffer { // GUESS: tagged scope evaluation result
    unsigned short tag; // +0x00 // GUESS: scope type tag
    char pad0[6];
    long long value; // +0x08 // GUESS: evaluated 64-bit value
};

struct AreaCallbackParams { // GUESS: parameter block passed to the visitor callback
    unsigned short tag; // +0x00 // GUESS: scope type tag
    unsigned short flags; // +0x02 // GUESS: auxiliary flags
    char pad0[4];
    long long areaId; // +0x08 // GUESS: resolved area identifier
};

struct AreaEntry { // GUESS: entry in the area table
    char pad0[0x1C];
    int areaId; // +0x1C // GUESS: 32-bit area identifier
    char pad1[0xE0];
};

struct AreaManager { // GUESS: manager holding the contiguous area entry table
    char pad0[0x370];
    long long entriesBase; // +0x370 // GUESS: base address of 256-byte area entries
    char pad1[4];
    int entryCount; // +0x37C // GUESS: number of valid entries in the table
};

struct ExplorationVisitor; // GUESS: visitor object receiving the resolved area

struct ExplorationVisitorVtable { // GUESS: vtable for ExplorationVisitor
    void* unknown_0x00; // +0x00
    void (EU5_ABI *onAreaResolved)(ExplorationVisitor* self, void* payloadValue, AreaCallbackParams* params, long long arg4, CCancelAreaExplorationEffect* effect, void** payload, long long arg7, long long arg8); // +0x08 // GUESS: invokes visitor with resolved area parameters
};

struct ExplorationVisitor {
    ExplorationVisitorVtable* vtable; // +0x00 // GUESS: pointer to virtual function table
};

extern "C" AreaEntry* gFallbackAreaEntry; // GUESS: fallback area entry used when lookup fails
extern "C" AreaManager* gAreaManager; // GUESS: global area table manager

extern "C" EU5_ABI int ScopeExpression_Evaluate(char* targetField, ScopeEvalBuffer* outBuffer, void** payload, char* contextField, int arg5, int arg6); // GUESS: evaluates effect target into buffer

extern "C" EU5_ABI unsigned char CancelAreaExplorationEffect_Execute(CCancelAreaExplorationEffect* effect, void** payload, ExplorationVisitor* visitor); // GUESS: resolves the target area and dispatches it to the visitor
