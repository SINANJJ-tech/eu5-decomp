#include "WinWarVersusObjective_SetTarget.h"

// Looks up a primary record for the given key and invokes its holder callback if present.
// When the primary record's enabled flag is non-zero, performs a secondary lookup, invokes its holder callback if present, and stores the dereferenced value in targetId.
// Always returns 1.
extern "C" unsigned char EU5_ABI WinWarVersusObjective_SetTarget(CWinWarVersusObjective* self, unsigned int keyValue) // GUESS: resolves and stores objective target identifier
{
    constexpr unsigned int kNotifyVtableIndex = 1;

    LookupKey key{ keyValue };

    LookupResult* firstResult = Country_ResolveById(&key);

    if (firstResult->virtualHolder != nullptr) {
        VirtualHolder* holder = reinterpret_cast<VirtualHolder*>(firstResult->virtualHolder);
        VirtualObject* object = &holder->object;
        void** vtable = object->vtable;
        NotifyObjectFn notify = reinterpret_cast<NotifyObjectFn>(vtable[kNotifyVtableIndex]);
        notify(object);
    }

    if (firstResult->enabledFlag != 0) {
        LookupResult* secondResult = Country_ResolveById2(&key);

        if (secondResult->virtualHolder != nullptr) {
            VirtualHolder* holder = reinterpret_cast<VirtualHolder*>(secondResult->virtualHolder);
            VirtualObject* object = &holder->object;
            void** vtable = object->vtable;
            NotifyObjectFn notify = reinterpret_cast<NotifyObjectFn>(vtable[kNotifyVtableIndex]);
            notify(object);
        }

        unsigned int* valuePtr = secondResult->valuePtr;
        unsigned int resolvedValue = *valuePtr;
        self->targetId = resolvedValue;
    }

    return 1;
}
