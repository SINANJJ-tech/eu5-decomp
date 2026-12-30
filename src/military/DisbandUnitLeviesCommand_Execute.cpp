#include "DisbandUnitLeviesCommand_Execute.h"

// Resolves the command's target unit, validates it, and iterates through its subunits.
// If any subunit has a nonzero levy ID, delegates to DisbandUnitLevies and returns its result.
// Otherwise validates each subunit's first reference and invokes the second reference's check method when the first is invalid, returning 0 if no levy is found.
extern "C" EU5_ABI unsigned long long DisbandUnitLeviesCommand_Execute(
    CDisbandUnitLeviesCommand* self,
    void* context) {
    constexpr int kUnknownLevyParam = -1;

    Unit* const unit = Unit_ResolveById(&self->unitHandle);
    if (!unit->vtable->isValid(unit)) {
        return 0;
    }

    const long long subUnitCount = static_cast<long long>(unit->subUnitsCount);
    if (subUnitCount == 0) {
        return 0;
    }

    SubUnit* const* const subUnits = unit->subUnitsData;
    for (long long index = 0; index != subUnitCount; ++index) {
        SubUnit* const subUnit = subUnits[index];
        if (subUnit->levyId != 0) {
            return DisbandUnitLevies(
                unit,
                context,
                kUnknownLevyParam,
                0u,
                self->disbandFlag);
        }

        SubUnitRefA* const firstRef = ResolveFirstSubUnitRef(&subUnit->firstHandle);
        if (!firstRef->vtable->isValid(firstRef)) {
            SubUnitRefB* const secondRef = TransformCommandResult(&subUnit->secondHandle);
            (void)secondRef->vtable->check(secondRef);
        }
    }

    return 0;
}
