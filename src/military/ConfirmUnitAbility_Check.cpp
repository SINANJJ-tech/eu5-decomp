#include "ConfirmUnitAbility_Check.h"

// Resolves the unit and checks its validity before checking the ability for its owner.
// If the ability check succeeds, looks up the owner again and requires a non-null match with the expected owner.
extern "C" EU5_ABI bool ConfirmUnitAbility_Check(CConfirmUnitAbility* self) { // GUESS: checks the ability and verifies ownership
    UnitObject* unit = Unit_ResolveById(&self->unitRef);
    if (!unit->vtable->isValid(unit)) {
        return false;
    }

    UnitAbility* ability = self->ability;
    const OwnerTable* ownerTable = gGameState;
    OwnerObject* const* ownerSlot = &gDefaultLocation;
    if (ownerTable != nullptr) {
        u16 ownerId = unit->ownerId;
        if (ownerId != 0 && static_cast<i32>(ownerId) < ownerTable->entryCount) {
            ownerSlot = &ownerTable->entries[ownerId];
        }
    }
    OwnerObject* owner = *ownerSlot;

    constexpr u32 kNoFlags = 0;
    if (!UnitAbility_Handle(unit, ability, owner, kNoFlags)) {
        return false;
    }

    const OwnerTable* tableAfterCheck = gGameState;
    OwnerObject* const* slotAfterCheck = &gDefaultLocation;
    if (tableAfterCheck != nullptr) {
        u16 ownerId = unit->ownerId;
        if (ownerId != 0 && static_cast<i32>(ownerId) < tableAfterCheck->entryCount) {
            slotAfterCheck = &tableAfterCheck->entries[ownerId];
        }
    }
    OwnerObject* ownerAfterCheck = *slotAfterCheck;
    if (ownerAfterCheck == nullptr) {
        return false;
    }

    return ownerAfterCheck == self->expectedOwner;
}
