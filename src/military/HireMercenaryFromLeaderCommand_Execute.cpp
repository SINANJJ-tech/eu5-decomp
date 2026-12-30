#include "HireMercenaryFromLeaderCommand_Execute.h"

// Looks up a table entry using the command's index (falling back to a default slot),
// resolves the leader and primary objects from their handles, and invokes the
// mercenary hire helper with the command's payload and parameter.
extern "C" EU5_ABI void HireMercenaryFromLeaderCommand_Execute( // GUESS: resolves handles and hires mercenary
    CHireMercenaryFromLeaderCommand* self) {
    unsigned int hireParam = self->hireParam;

    const IndexedEntryTable* table = gLocationRegistry;
    void* const* selectedSlot = &gDefaultLocation;

    if (table != nullptr) {
        unsigned short index = self->tableIndex;
        if (index != 0u && static_cast<int>(index) < table->entryCount) {
            selectedSlot = &table->entries[index];
        }
    }

    void* tableEntry = *selectedSlot;

    void* leaderObject = Character_ResolveById2(&self->leaderHandle);
    void* primaryObject = Country_ResolveById(&self->primaryHandle);

    HireMercenaryFromLeader(
        primaryObject,
        leaderObject,
        &self->payload,
        tableEntry,
        hireParam,
        0u,
        nullptr);
}
