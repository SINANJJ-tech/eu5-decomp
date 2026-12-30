#include "PlaceNavalTransportRequestCommand_IsValid.h"

// Resolves the two 16-bit entity IDs from the command against the global entity table,
// falling back to the default entity if the manager is null or an ID is out of range.
// Returns true only if the virtual validity check succeeds on both resolved entities.
extern "C" EU5_ABI bool PlaceNavalTransportRequestCommand_IsValid(
    const CPlaceNavalTransportRequestCommand* self) { // GUESS: validates both referenced entities
    IndexedEntity** firstSlot = &gDefaultLocation;
    if (const EntityTableManager* manager = gGameState; manager != nullptr) {
        const unsigned short id = self->firstEntityId;
        if (id != 0 && static_cast<int>(id) < manager->entryCount) {
            firstSlot = &manager->entries[id];
        }
    }
    IndexedEntity* firstEntity = *firstSlot;
    if (!firstEntity->vtable->isValid(firstEntity)) {
        return false;
    }

    IndexedEntity** secondSlot = &gDefaultLocation;
    if (const EntityTableManager* manager = gGameState; manager != nullptr) {
        const unsigned short id = self->secondEntityId;
        if (id != 0 && static_cast<int>(id) < manager->entryCount) {
            secondSlot = &manager->entries[id];
        }
    }
    IndexedEntity* secondEntity = *secondSlot;
    return secondEntity->vtable->isValid(secondEntity);
}
