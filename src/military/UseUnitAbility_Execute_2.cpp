#include "UseUnitAbility_Execute_2.h"

// Resolves the target unit and checks that both the unit and the ability are valid.
// Looks up the unit's owner context from the owner registry (or uses the fallback) and executes the unit ability.
extern "C" EU5_ABI bool UseUnitAbility_Execute_2(CUseUnitAbility* self) { // GUESS: validates and executes unit ability
    Unit* unit = Unit_ResolveById(&self->unitRef);
    if (!unit->vtable->isValid(unit)) {
        return false;
    }

    if (!self->ability->vtable->isValid(self->ability)) {
        return false;
    }

    UnitAbility* ability = self->ability;
    const OwnerRegistry* registry = gLocationRegistry;
    OwnerContext* const* contextSlot = &gDefaultLocation;

    if (registry != nullptr) {
        const u16 ownerId = unit->ownerId;
        if (ownerId != 0 && static_cast<i32>(ownerId) < registry->entryCount) {
            contextSlot = &registry->entries[ownerId];
        }
    }

    return UnitAbility_Handle(unit, ability, *contextSlot, nullptr);
}
