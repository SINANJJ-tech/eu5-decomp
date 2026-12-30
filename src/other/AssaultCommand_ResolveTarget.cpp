#include "AssaultCommand_ResolveTarget.h"

// Looks up a target entity in the global entity table using the command's index, falling back to the default target if the table is null or the index is zero or out of range.
// Reads the entity's identifier, resolves a handle through the lookup helper, and returns the result of the finalization helper.
extern "C" unsigned long long EU5_ABI AssaultCommand_ResolveTarget(CAssaultCommand* self)
{
    EntityTable* table = gLocationRegistry;
    AssaultTarget* target;
    if (table)
    {
        int index = self->targetIndex;
        void** entries = table->entries;
        int count = table->count;
        if (count <= index || index == 0)
        {
            target = gDefaultLocation;
        }
        else
        {
            target = static_cast<AssaultTarget*>(entries[index]);
        }
    }
    else
    {
        target = gDefaultLocation;
    }

    unsigned int targetId = target->targetId;
    TargetLookupKey key;
    key.value = targetId;
    AssaultTarget** fallbackSlot = table ? &gDefaultLocation : nullptr;
    unsigned long long handle = LookupTargetHandle(&key, fallbackSlot);
    return FinalizeTargetQuery(handle, true);
}
