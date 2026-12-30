#pragma once
#include "../common/abi.h"

struct CommandStorage { // GUESS: opaque command target handle
    unsigned char opaque; // +0x00 // GUESS: opaque storage byte
};

struct CDetachRegularsCommand {
    void* vtable; // +0x00 // GUESS: virtual method table pointer
    CommandStorage storage; // +0x08 // GUESS: embedded command target handle
};

struct CommandTarget;

using TargetQueryFn = unsigned int (EU5_ABI *)(CommandTarget*);

struct CommandTargetVTable { // GUESS: virtual method table for command target
    void* padding_00; // +0x00
    TargetQueryFn query; // +0x08 // GUESS: checks target status
};

struct TargetState { // GUESS: opaque state subobject inside command target
    unsigned char opaque; // +0x00 // GUESS: opaque state byte
};

struct CommandTarget { // GUESS: target object referenced by detach regulars command
    CommandTargetVTable* vtable; // +0x00 // GUESS: virtual method table pointer
    unsigned char padding_08[8]; // +0x08
    TargetState state; // +0x10 // GUESS: subobject queried for counts
    unsigned char padding_11[0x23]; // +0x11
    unsigned int expectedCount; // +0x34 // GUESS: count compared against computed difference
};

extern "C" EU5_ABI CommandTarget* Unit_ResolveById(CommandStorage* storage); // GUESS: resolves target object from command storage
extern "C" EU5_ABI bool CanDetachFromUnit(CommandTarget* target, void* context); // GUESS: validates target before count checks
extern "C" EU5_ABI unsigned int GetPrimaryCount(TargetState* state, CommandTarget* target); // GUESS: reads minuend count from target state
extern "C" EU5_ABI unsigned int GetFirstSubtrahendCount(TargetState* state, CommandTarget* target); // GUESS: reads first subtrahend count from target state
extern "C" EU5_ABI unsigned int CountDetachableLevies(TargetState* state, CommandTarget* target); // GUESS: reads second subtrahend count from target state

extern "C" EU5_ABI unsigned int DetachRegularsCommand_CanExecute(CDetachRegularsCommand* command); // GUESS: checks whether detach regulars command can execute
