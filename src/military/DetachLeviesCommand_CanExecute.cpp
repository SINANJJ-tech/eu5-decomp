#include "DetachLeviesCommand_CanExecute.h"

// Resolves the command's target and verifies its validity and state.
// Counts the detachable levies and returns false if none are detachable or if
// detaching would remove all subunits, then re-checks the target's validity.
extern "C" EU5_ABI bool DetachLeviesCommand_CanExecute(
    CDetachLeviesCommand* command) { // GUESS: checks whether levies can be detached
    TargetObject* target = Unit_ResolveById(&command->targetRef);
    if (!target->vtable->isValid(target)) {
        return false;
    }

    if (!CanDetachFromUnit(target, 0u)) {
        return false;
    }

    unsigned int detachableCount = CountDetachableLevies(&target->subunitMember, target);
    if (detachableCount == 0u || detachableCount == target->totalCount) {
        return false;
    }

    return target->vtable->isValid(target);
}
