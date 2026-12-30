#pragma once
#include "../common/abi.h"

enum : unsigned long long { // GUESS: agenda table layout constants
    kProviderIndexVTableSlot = 0xE8 / 8, // GUESS: vtable index for agenda index getter
    kAgendaEntryOffset = 0x360ULL, // GUESS: byte offset added to table entry value
    kAgendaTableBaseOffset = 0x398ULL, // GUESS: byte offset to agenda entries in table
};

struct AgendaToken { // GUESS: token identifying active actor
    unsigned int value; // +0x00 // GUESS: raw token identifier
};

struct ClickActionOutput { // GUESS: 16-byte click action output buffer
    unsigned long long words[2]; // +0x00 // GUESS: raw output words
};

struct AgendaContextData { // GUESS: agenda acceptance payload data
    unsigned char pad_00[0x10]; // +0x00
    void* context; // +0x10 // GUESS: dispatch context pointer
    unsigned long long extra; // +0x18 // GUESS: extra payload value
    unsigned int code; // +0x20 // GUESS: agenda or action code
};

struct AgendaProviderObject { // GUESS: object providing agenda table and active index
    void** vtable; // +0x00 // GUESS: virtual function table pointer
    unsigned char pad_08[0x68]; // +0x08
    unsigned char* table; // +0x70 // GUESS: base pointer to agenda table
};

struct ValidatableObject { // GUESS: object supporting virtual validity check
    void** vtable; // +0x00 // GUESS: virtual function table pointer
};

struct CountryObject { // GUESS: wrapper holding validatable actor object
    unsigned char pad_00[8]; // +0x00
    ValidatableObject object; // +0x08 // GUESS: embedded validatable object
};

struct CParliamentAgendaAcceptUIClickAction {
    unsigned char pad_00[0xF0]; // +0x00
    AgendaContextData* inner; // +0xF0 // GUESS: pointer to agenda payload data
    void* requiredPointer; // +0xF8 // GUESS: required non-null guard pointer
    AgendaProviderObject* provider; // +0x100 // GUESS: pointer to agenda provider object
};

using VirtualBoolFn = unsigned char (EU5_ABI*)(ValidatableObject* self); // GUESS: virtual validity check
using VirtualIndexFn = int (EU5_ABI*)(AgendaProviderObject* self); // GUESS: virtual index getter

extern "C" EU5_ABI void GlobalContext_GetHandle(void* globalState, AgendaToken* token, unsigned char flag); // GUESS: fetches active token from global state
extern "C" EU5_ABI CountryObject* Country_ResolveById(AgendaToken* token); // GUESS: resolves the country
extern "C" EU5_ABI void* LookupResolutionObject(unsigned long long entryAddress); // GUESS: resolves agenda entry pointer from offset address
extern "C" EU5_ABI void DispatchParliamentAgendaAccept(void* context, ClickActionOutput* output, CountryObject* wrapper, void* resolved, unsigned long long extra, unsigned int code); // GUESS: dispatches parliament agenda acceptance action

extern "C" void* gGameState; // GUESS: global state pointer for token lookup

extern "C" EU5_ABI unsigned long long ParliamentAgendaAcceptUIClickAction_Execute(CParliamentAgendaAcceptUIClickAction* action, ClickActionOutput* output); // GUESS: executes parliament agenda accept click action
