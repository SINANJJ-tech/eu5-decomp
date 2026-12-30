#include "FriendlyNavalTransportObjective_Clone.h"

// Allocates a new CFriendlyNavalTransportObjective, copies the base state and payload from this instance, and sets its vtable.
// If allocation fails, constructs and throws a bad allocation exception.
extern "C" EU5_ABI CFriendlyNavalTransportObjective* FriendlyNavalTransportObjective_Clone( // GUESS: allocates and copies the objective
    const CFriendlyNavalTransportObjective* self) {
    auto* cloned = static_cast<CFriendlyNavalTransportObjective*>(
        AllocateMemory(sizeof(CFriendlyNavalTransportObjective)));

    if (cloned == nullptr) {
        BadAllocException exception;
        exception.doFreeAndPad = 0;
        exception.message = kBadAllocMessage;
        exception.vtable = kBadAllocVtable;

        CxxThrowException(&exception, kBadAllocThrowInfo);
        return nullptr;
    }

    cloned->baseState = self->baseState;
    cloned->vtable = kFriendlyNavalTransportObjectiveVtable;
    cloned->payload = self->payload;
    return cloned;
}
