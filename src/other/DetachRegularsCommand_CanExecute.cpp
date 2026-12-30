#include "DetachRegularsCommand_CanExecute.h"

// Resolves the command target from storage and checks its virtual query result and validation helper.
// Reads three unsigned counts from the target state, computes the first minus the sum of the other two, and returns 0 if the difference is zero or matches the target's expected count.
// Otherwise re-invokes and returns the target's virtual query result.
extern "C" EU5_ABI unsigned int DetachRegularsCommand_CanExecute(CDetachRegularsCommand* command) // GUESS: checks whether detach regulars command can execute
{
    CommandTarget* target = Unit_ResolveById(&command->storage);

    CommandTargetVTable* vtable = target->vtable;
    unsigned int queryResult = vtable->query(target);
    if ((queryResult & 0xffu) == 0) {
        return 0;
    }

    if (!CanDetachFromUnit(target, nullptr)) {
        return 0;
    }

    TargetState* state = &target->state;
    unsigned int primaryCount = GetPrimaryCount(state, target);
    unsigned int firstSubtrahend = GetFirstSubtrahendCount(state, target);
    unsigned int secondSubtrahend = CountDetachableLevies(state, target);
    unsigned int difference = primaryCount - (firstSubtrahend + secondSubtrahend);

    if (difference == 0 || difference == target->expectedCount) {
        return 0;
    }

    return target->vtable->query(target);
}
