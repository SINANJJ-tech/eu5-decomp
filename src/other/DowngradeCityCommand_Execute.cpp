#include "DowngradeCityCommand_Execute.h"

// Looks up a target pointer from the global table using the command's 16-bit index, falling back to a global default slot if the table is null, the index is zero, or the index is at or above the table count.
// Loads the selected target pointer, resolves the country, and forwards both with the context to the downgrade dispatcher.
extern "C" EU5_ABI unsigned long long DowngradeCityCommand_Execute(CDowngradeCityCommand* self, void* context) { // GUESS: resolves target and dispatches city downgrade command
    constexpr unsigned int kDispatchFlag = 1u; // GUESS: flag passed to downgrade dispatcher
    constexpr unsigned char kDispatchExtraByte = 1u; // GUESS: extra byte passed to downgrade dispatcher

    void** fallbackSlot = &gDefaultLocation;
    DowngradeTargetTable* table = gGameState;

    void** element;
    if (table != nullptr) {
        unsigned short index = self->locationIndex;
        element = table->entries + index;
        if (table->entryCount <= static_cast<int>(index)) {
            element = fallbackSlot;
        }
        if (index == 0) {
            element = fallbackSlot;
        }
    } else {
        element = fallbackSlot;
    }

    void* resolvedTarget = *element;

    unsigned long long country = Country_ResolveById(&self->countryId, table != nullptr ? fallbackSlot : nullptr);

    return DispatchDowngradeCity(country, resolvedTarget, kDispatchFlag, context, kDispatchExtraByte);
}
