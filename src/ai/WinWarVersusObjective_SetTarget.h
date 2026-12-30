#pragma once
#include "../common/abi.h"

struct LookupKey { // GUESS: identifier wrapper passed to lookup helpers
    unsigned int value; // +0x00 // GUESS: lookup key value
};

struct VirtualObject { // GUESS: polymorphic callback target
    void** vtable; // +0x00 // GUESS: virtual function table pointer
};

struct VirtualHolder { // GUESS: container holding a polymorphic callback target
    char pad00[0x08];
    VirtualObject object; // +0x08 // GUESS: embedded virtual object
};

struct LookupResult { // GUESS: record returned by lookup helpers
    char pad00[0x39F8];
    void* virtualHolder; // +0x39F8 // GUESS: optional callback holder pointer
    char pad3A00[0x558];
    unsigned int* valuePtr; // +0x3F58 // GUESS: pointer to target identifier value
    char pad3F60[4];
    unsigned int enabledFlag; // +0x3F64 // GUESS: non-zero when secondary lookup should run
};

struct CWinWarVersusObjective {
    char pad00[0x30];
    unsigned int targetId; // +0x30 // GUESS: resolved objective target identifier
};

using NotifyObjectFn = void (EU5_ABI *)(VirtualObject* object); // GUESS: virtual callback at vtable slot 1

extern "C" LookupResult* EU5_ABI Country_ResolveById(LookupKey* key); // GUESS: looks up primary record for key
extern "C" LookupResult* EU5_ABI Country_ResolveById2(LookupKey* key); // GUESS: looks up secondary record for key

extern "C" unsigned char EU5_ABI WinWarVersusObjective_SetTarget(CWinWarVersusObjective* self, unsigned int keyValue); // GUESS: resolves and stores objective target identifier
