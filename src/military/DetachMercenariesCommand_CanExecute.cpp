#include "DetachMercenariesCommand_CanExecute.h"

// Resolves the target unit from the command handle and checks whether it is valid and eligible for detachment.
// Returns false if the unit has no mercenaries or consists entirely of mercenaries, otherwise returns a final validity check.
extern "C" EU5_ABI bool DetachMercenariesCommand_CanExecute(CDetachMercenariesCommand* command) { // GUESS: checks whether mercenaries can be detached from the target unit
    TargetUnit* unit = Unit_ResolveById(&command->targetUnitHandle);
    if (!unit->vtable->isValid(unit)) {
        return false;
    }

    if (!CanDetachFromUnit(unit, false)) {
        return false;
    }

    const unsigned int mercenaryCount = GetUnitMercenaryCount(unit);
    if (mercenaryCount == 0u || mercenaryCount == unit->totalCount) {
        return false;
    }

    return unit->vtable->isValid(unit);
}
