#include "DetachUnitCommand_Execute.h"

// Resolves the target unit and its related object, returning early if either fails
// validation. Otherwise it detaches the unit using the global context and resets
// the unit's detach state and index fields.
extern "C" EU5_ABI void DetachUnitCommand_Execute(CDetachUnitCommand* command) {
    constexpr unsigned long long kClearedDetachState = 0xFFFFFFFF00000000ULL;
    constexpr unsigned short kInvalidDetachIndex = 0xFFFFu;

    Unit* const unit = ResolveSharedObject(&command->unitRef);
    if (!unit->vtable->isValid(unit)) {
        return;
    }

    RelatedObjectRef relatedRef{unit->relatedObjectRef};
    RelatedObject* const relatedObject = Unit_ResolveById(&relatedRef);
    if (!relatedObject->vtable->isValid(relatedObject)) {
        return;
    }

    const unsigned long long globalContext = gDetachContext;
    DetachUnit(unit, globalContext);

    unit->detachState = kClearedDetachState;
    unit->detachIndex = kInvalidDetachIndex;
}
