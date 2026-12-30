#pragma once
#include "../common/abi.h"

struct TransferDispatchTarget { // GUESS: target object for occupation transfer
    void* vtable; // +0x00 // GUESS: virtual table pointer
};

struct TransferTargetSlot { // GUESS: table slot holding a dispatch target pointer
    TransferDispatchTarget* target; // +0x00 // GUESS: pointer to dispatch target
};

struct TransferTargetTable { // GUESS: global table of transfer target slots
    char padding_0000[0x150];
    TransferTargetSlot* entries; // +0x150 // GUESS: array of target slots
    char padding_0158[0x04];
    int entryCount; // +0x15C // GUESS: signed upper bound for valid slot indices
};

struct CountryRef { // GUESS: reference to a country
    unsigned int countryId; // +0x00 // GUESS: country identifier
};

struct CTransferOccupationCommand {
    char padding_0000[0x0C];
    CountryRef countryRef; // +0x0C // GUESS: country reference
    unsigned short targetId; // +0x10 // GUESS: 16-bit index into global target table
};

extern "C" TransferTargetTable* gGameState; // GUESS: pointer to global target slot table
extern "C" TransferTargetSlot gDefaultLocation; // GUESS: fallback slot used when index is invalid
extern "C" EU5_ABI unsigned long long Country_ResolveById(CountryRef* countryRef, TransferTargetSlot* slot); // GUESS: resolves the country, the second argument is left over
extern "C" EU5_ABI unsigned long long DispatchTransferOccupation(TransferDispatchTarget* target, unsigned long long country, unsigned long long arg3, unsigned long long arg4); // GUESS: dispatches occupation transfer on target

extern "C" EU5_ABI unsigned long long TransferOccupationCommand_Execute(CTransferOccupationCommand* command); // GUESS: selects target slot, resolves the country, and dispatches occupation transfer
