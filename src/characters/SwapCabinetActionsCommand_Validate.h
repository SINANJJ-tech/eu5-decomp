#pragma once
#include "../common/abi.h"

struct CabinetActionObject; // GUESS: queryable cabinet or state object

struct CabinetActionVTable { // GUESS: virtual method table for queryable cabinet objects
    void* unknown_00;                                                  // +0x00
    unsigned int (EU5_ABI* queryValid)(CabinetActionObject* self);     // +0x08 GUESS: returns non-zero in low byte when valid
};

struct CabinetActionObject { // GUESS: queryable cabinet or state object
    const CabinetActionVTable* vtable; // +0x00 GUESS: virtual method table pointer
};

struct Government { // GUESS: country government with a table of 4-byte cabinet action IDs
    char pad_000[0x2C8];
    char* entries; // +0x2C8 GUESS: base pointer to 4-byte entry array
    char pad_2D0[4];
    int count;     // +0x2D4 GUESS: number of entries in the table
};

struct CabinetSwapPayload { // GUESS: embedded command arguments holding two action indices
    char pad_00[4];
    int firstIndex;  // +0x04 GUESS: index of the first cabinet action
    int secondIndex; // +0x08 GUESS: index of the second cabinet action
};

struct CSwapCabinetActionsCommand {
    char pad_00[0x20];
    CabinetSwapPayload payload; // +0x20 GUESS: embedded swap command payload
};

struct Country { // GUESS: resolved country
    char pad_00[8];
    CabinetActionObject stateObject; // +0x08 GUESS: embedded object queried to check that the country is valid
    char pad_10[0x33E0 - 0x10];
    Government government;  // +0x33E0 GUESS: country government data
};

extern "C" Government* gFallbackGovernment; // GUESS: fallback government when the country is not valid
extern "C" CabinetActionObject* gFallbackCabinetAction;     // GUESS: fallback cabinet action object used for out-of-range indices

extern "C" EU5_ABI Country* Country_ResolveById(CabinetSwapPayload* payload); // GUESS: resolves the country from command payload
extern "C" EU5_ABI CabinetActionObject* CabinetAction_ResolveById(void* element, ...);        // GUESS: resolves a cabinet action object from a table entry pointer

extern "C" EU5_ABI unsigned int SwapCabinetActionsCommand_Validate(
    CSwapCabinetActionsCommand* self); // GUESS: validates both cabinet action targets for the swap command
