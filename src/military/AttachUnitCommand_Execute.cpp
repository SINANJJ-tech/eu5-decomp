#include "AttachUnitCommand_Execute.h"

// Resolves the source and target unit handles stored in the command and verifies that both units are valid.
// If both checks succeed, forwards the two units to the attach helper with null optional arguments and a false flag.
extern "C" EU5_ABI bool AttachUnitCommand_Execute(CAttachUnitCommand* self) { // GUESS: executes attach unit command
    Unit* const sourceUnit = Unit_ResolveById(&self->sourceUnit);
    if (!sourceUnit->vtable->isValid(sourceUnit)) {
        return false;
    }

    Unit* const targetUnit = Unit_ResolveById(&self->targetUnit);
    if (!targetUnit->vtable->isValid(targetUnit)) {
        return false;
    }

    return AttachUnit(sourceUnit, targetUnit, nullptr, nullptr, false);
}
