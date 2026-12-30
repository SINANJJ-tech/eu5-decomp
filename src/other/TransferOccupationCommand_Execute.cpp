#include "TransferOccupationCommand_Execute.h"

// Selects a slot from the global target table using the command's 16-bit target index, falling back to a global default slot if the table is null, the index is zero, or the index is at or above the table count.
// Reads the dispatch target from the selected slot, resolves the command payload with that slot, and calls the transfer dispatcher with the target, resolved handle, and two zero arguments.
extern "C" EU5_ABI unsigned long long TransferOccupationCommand_Execute(CTransferOccupationCommand* command) { // GUESS: selects target slot, resolves handle, and dispatches occupation transfer
    TransferTargetTable* table = gGameState;
    TransferTargetSlot* fallback = &gDefaultLocation;
    TransferTargetSlot* selected = fallback;

    if (table != nullptr) {
        unsigned short targetId = command->targetId;
        selected = table->entries + targetId;
        if (table->entryCount <= static_cast<int>(targetId)) {
            selected = fallback;
        }
        if (targetId == 0) {
            selected = fallback;
        }
    }

    TransferDispatchTarget* target = selected->target;
    unsigned long long resolved = Country_ResolveById(&command->body, selected);
    return DispatchTransferOccupation(target, resolved, 0ULL, 0ULL);
}
