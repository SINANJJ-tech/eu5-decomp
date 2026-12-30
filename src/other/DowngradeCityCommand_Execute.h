#pragma once
#include "../common/abi.h"

struct CDowngradeCityCommand {
    char padding_0000[0x20];
    unsigned int handleValue; // +0x20 // GUESS: 32-bit handle passed by address to resolver
    unsigned short targetIndex; // +0x24 // GUESS: 16-bit index into global target table
};

struct DowngradeTargetTable { // GUESS: global table of target pointers
    char padding_0000[0x150];
    void** entries; // +0x150 // GUESS: array of target pointers indexed by targetIndex
    char padding_0158[0x04];
    int entryCount; // +0x15C // GUESS: signed upper bound for valid target indices
};

extern "C" EU5_ABI unsigned long long Country_ResolveById(void* handlePtr, void** fallbackSlot); // GUESS: resolves command handle with optional fallback slot
extern "C" EU5_ABI unsigned long long DispatchDowngradeCity(unsigned long long resolvedHandle, void* targetObject, unsigned int flag, void* context, unsigned char extraByte); // GUESS: dispatches the city downgrade action
extern "C" void* gDefaultLocation; // GUESS: default target pointer used when index is out of range
extern "C" DowngradeTargetTable* gGameState; // GUESS: pointer to global target pointer table

extern "C" EU5_ABI unsigned long long DowngradeCityCommand_Execute(CDowngradeCityCommand* self, void* context); // GUESS: resolves target and dispatches city downgrade command
