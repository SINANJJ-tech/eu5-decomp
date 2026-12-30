#include "TransportTroopsObjective_SubmitAction.h"

constexpr unsigned int kUnknownActionCode = 0x2Fu;

// Looks up the location in the global game state using the
// objective's index, falling back to a default pointer when the table is null
// or the index is zero or out of range. Populates an action descriptor,
// submits it to the helper with the selected entry, and returns the context
// pointer as a 64-bit integer.
extern "C" unsigned long long EU5_ABI TransportTroopsObjective_SubmitAction(CTransportTroopsObjective* self, void* context) // GUESS: resolves the location and submits a transport troops action
{
    LocationTable* table = gGameState;
    void* selected;
    if (table == nullptr) {
        selected = gDefaultLocation;
    } else {
        int index = self->locationIndex;
        void** entries = table->entries;
        int count = table->count;
        if (index == 0 || count <= index) {
            selected = gDefaultLocation;
        } else {
            selected = entries[index];
        }
    }

    void* selectedSlot = selected;
    TransportTroopsActionInfo info;
    info.actionType = kTransportActionType;
    info.actionCode = kUnknownActionCode;
    info.flag = 0;

    SubmitTransportTroopsAction(context, &info, nullptr, kTransportLocationKey, &selectedSlot);

    return reinterpret_cast<unsigned long long>(context);
}
