#pragma once
#include "../common/abi.h"

struct LookupKey { // GUESS: stack wrapper holding lookup identifier
    unsigned int id; // +0x00 GUESS: lookup identifier
};

struct NotificationHandler; // GUESS: polymorphic object notified during refresh

using NotificationCallback = void (EU5_ABI *)(NotificationHandler*); // GUESS: virtual notification callback

struct NotificationHandlerVTable { // GUESS: virtual method table for notification handler
    char pad00[8];
    NotificationCallback notify; // +0x08 GUESS: invokes notification handler
};

struct NotificationHandler { // GUESS: polymorphic object notified during refresh
    NotificationHandlerVTable* vtable; // +0x00 GUESS: virtual method table pointer
};

struct NotificationContainer { // GUESS: wrapper containing notification handler
    char pad00[8];
    NotificationHandler handler; // +0x08 GUESS: embedded notification handler
};

struct ObjectiveLookupResult { // GUESS: primary lookup result with handler and flag
    char pad00[0x39F8];
    NotificationContainer* container; // +0x39F8 GUESS: optional notification container
    char pad3A00[0x564];
    int hasValue; // +0x3F64 GUESS: non-zero when objective value should be updated
};

struct ObjectiveValueResult { // GUESS: secondary lookup result holding value pointer
    char pad00[0x3FA0];
    int* valuePtr; // +0x3FA0 GUESS: pointer to objective value
};

struct CWinWarObjective {
    char pad00[0x30];
    unsigned int targetValue; // +0x30 GUESS: stored objective value
};

extern "C" EU5_ABI ObjectiveLookupResult* Country_ResolveById(LookupKey* key); // GUESS: resolves primary lookup context from key
extern "C" EU5_ABI ObjectiveValueResult* Country_ResolveById2(LookupKey* key); // GUESS: resolves value source from key

extern "C" EU5_ABI unsigned char WinWarObjective_Refresh(CWinWarObjective* self, unsigned int initialValue); // GUESS: refreshes objective state from lookup identifier
