#include "NavalTransportManager_Clear.h"

// Resets a state field to zero, iterates through both slot tables to deallocate
// and clear every occupied dynamic array slot, and sets the manager's state
// flag to 1.
extern "C" EU5_ABI void NavalTransportManager_Clear(CNavalTransportManager* self) {
    self->unknown_b4 = 0u;

    SlotTable* const tables[2] = {
        &self->primaryTable,
        &self->secondaryTable,
    };

    for (SlotTable* table : tables) {
        if (table->activeCount <= 0) {
            continue;
        }

        ArraySlot* slot = table->slots;
        for (;;) {
            if (slot->occupied != 0u) {
                void* data = slot->value.data;
                if (data != nullptr) {
                    slot->value.size = 0u;
                    Allocator* allocator = slot->value.allocator;
                    allocator->vtable->deallocate(allocator, data);
                    slot->value.data = nullptr;
                    slot->value.capacity = 0u;
                }

                slot->occupied = 0u;
                int remaining = table->activeCount - 1;
                table->activeCount = remaining;
                if (remaining <= 0) {
                    break;
                }
            }
            ++slot;
        }
    }

    self->dirtyFlag = 1u;
}
