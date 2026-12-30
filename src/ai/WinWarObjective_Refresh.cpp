#include "WinWarObjective_Refresh.h"

// Resolves a lookup context from initialValue and invokes its notification handler when present.
// If the lookup context indicates a value is available, resolves the value source and copies it into targetValue.
// Always returns 1.
extern "C" EU5_ABI unsigned char WinWarObjective_Refresh(CWinWarObjective* self, unsigned int initialValue) // GUESS: refreshes objective state from lookup identifier
{
    LookupKey key;
    key.id = initialValue;

    ObjectiveLookupResult* lookupResult = Country_ResolveById(&key);

    if (lookupResult->container != nullptr) {
        NotificationContainer* container = lookupResult->container;
        NotificationHandler* handler = &container->handler;
        handler->vtable->notify(handler);
    }

    if (lookupResult->hasValue != 0) {
        ObjectiveValueResult* valueResult = Country_ResolveById2(&key);
        int* valuePtr = valueResult->valuePtr;
        self->targetValue = static_cast<unsigned int>(*valuePtr);
    }

    return 1;
}
