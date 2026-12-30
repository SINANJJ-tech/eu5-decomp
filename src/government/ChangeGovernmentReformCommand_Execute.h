#pragma once
#include "../common/abi.h"

struct CChangeGovernmentReformCommand {
    char padding00[0x20];
    void* unknown_20; // +0x20
    void* unknown_28; // +0x28
    void* unknown_30; // +0x30
    void* unknown_38; // +0x38
};

extern "C" EU5_ABI void* Country_ResolveById(void* targetRef); // GUESS: resolves the target object from a reference
extern "C" EU5_ABI bool GovernmentReform_CanChange(void* target, void* param, void* context); // GUESS: checks whether the government reform change is allowed
extern "C" EU5_ABI unsigned int GovernmentReform_ApplyChange(void* target, void* firstParam, void* secondParam, void* extraData, void* context); // GUESS: applies the government reform change

extern "C" EU5_ABI unsigned int ChangeGovernmentReformCommand_Execute(CChangeGovernmentReformCommand* self, void* context); // GUESS: validates and executes the government reform change command
