#include "JoinToUnitObjective_GetTarget.h"

// Resolves the objective's target unit reference and reads its 16-bit table index.
// If the global lookup table is present and the index is nonzero and in range, returns the
// corresponding table entry; otherwise returns the fallback object pointer.
extern "C" EU5_ABI IndexedObject* JoinToUnitObjective_GetTarget(JoinToUnitObjective* self) { // GUESS: resolves the objective's target table entry
    const ResolvedUnit* const resolved = Unit_ResolveById(&self->targetUnitRef);
    const LookupTable* const table = gLocationRegistry;

    if (table != nullptr) {
        const unsigned short entryId = resolved->entryId;
        const int index = static_cast<int>(entryId);
        if (entryId != 0 && index < table->entryCount) {
            return table->entries[index];
        }
    }

    return gDefaultLocation;
}
