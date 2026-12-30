#include "UseUnitAbility_Execute.h"

// Resolves the unit and checks that both the unit and its ability are valid.
// Looks up the unit's context entry from the global registry (or uses the default
// entry if out of range) and executes the unit ability with it.
extern "C" EU5_ABI bool UseUnitAbility_Execute(CUseUnitAbility* self) {
    Unit* const unit = Unit_ResolveById(&self->unitHandle);
    if (!unit->vtable->isValid(unit)) {
        return false;
    }

    UnitAbility* const initialAbility = self->ability;
    if (!initialAbility->vtable->isValid(initialAbility)) {
        return false;
    }

    UnitAbility* const ability = self->ability;
    const ContextRegistry* const registry = gLocationRegistry;

    ContextEntry* const* contextSlot = &gDefaultLocation;
    if (registry != nullptr) {
        const unsigned short index = unit->contextIndex;
        if (index != 0 && static_cast<int>(index) < registry->entryCount) {
            contextSlot = &registry->entries[index];
        }
    }

    ContextEntry* const context = *contextSlot;
    return UnitAbility_Handle(unit, ability, context, nullptr);
}
