#include "ChangeUnitBoxCommand_CanExecute.h"

// Resolves the command's unit, its parent unit, and the parent unit's status object to check
// whether the command is blocked. If not blocked, allows execution when the target
// box is not the disallowed value and either the unit's bit flag is clear or its two state values match.
extern "C" EU5_ABI bool ChangeUnitBoxCommand_CanExecute(CChangeUnitBoxCommand* command) {
    constexpr unsigned int kDisallowedTargetBox = 4u;

    const unsigned int targetBox = command->targetBox;
    Unit* const unit = ResolveUnit(&command->unitHandle);

    ParentUnitHandle localParentHandle = unit->parentUnitHandle;
    ParentUnit* const parentUnit = Unit_ResolveById(&localParentHandle);

    StatusObject* const status = ResolveStatusObject(&parentUnit->subObjectRef);
    if (status->vtable->isBlocked(status)) {
        return false;
    }

    const unsigned int currentVal = unit->unknown_24;
    const unsigned int expectedVal = unit->unknown_20;
    const bool valuesMatch = (currentVal == expectedVal);
    const bool flagClear = ((unit->unknown_7c & 1u) == 0u);
    const bool allowedBox = (targetBox != kDisallowedTargetBox);

    return (flagClear || valuesMatch) && allowedBox;
}
