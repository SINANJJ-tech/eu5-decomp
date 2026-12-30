#include "JoinToUnitObjective_AddUnit.h"

// Adds a unit ID to the objective's unit array if the join check passes, the skip flag is clear, and the ID is not already present.
// When the array is full, it grows the backing buffer using the growth factor, copies existing elements, and frees the old buffer.
extern "C" EU5_ABI void JoinToUnitObjective_AddUnit(
    CJoinToUnitObjective* self,
    u32 unitId) {
    if (!CanUnitJoinTarget(unitId, self->targetId)) {
        return;
    }

    if (self->skipFlag != 0) {
        return;
    }

    const i32 count = self->units.count;
    if (count > 0) {
        u32* const existing = self->units.data;
        const i64 limit = static_cast<i64>(count);
        for (i64 i = 0; i < limit; ++i) {
            if (existing[i] == unitId) {
                return;
            }
        }
    }

    if (count != self->units.capacity) {
        self->units.data[static_cast<i64>(count)] = unitId;
        self->units.count = self->units.count + 1;
        return;
    }

    const float growthFactor = kArrayGrowthFactor;
    const i32 scaledCapacity = static_cast<i32>(static_cast<float>(count) * growthFactor);
    i32 newCapacity = count + 1;
    if (newCapacity <= scaledCapacity) {
        newCapacity = scaledCapacity;
    }

    const u64 allocBytes = static_cast<u64>(static_cast<u32>(newCapacity)) * sizeof(u32);
    Allocator* const alloc = self->units.allocator;
    u32* const newData = static_cast<u32*>(alloc->vtable->allocate(alloc, allocBytes, kUnitIdAlignment));

    newData[static_cast<i64>(self->units.count)] = unitId;

    const i64 copyCount = static_cast<i64>(self->units.count);
    i32 finalCount = 0;
    if (copyCount != 0) {
        MoveMemory(newData, self->units.data, static_cast<u64>(copyCount) << 2);
        finalCount = self->units.count;
    }

    self->units.count = 0;
    Allocator* const freeAlloc = self->units.allocator;
    freeAlloc->vtable->deallocate(freeAlloc, self->units.data);
    self->units.data = newData;
    self->units.capacity = newCapacity;
    self->units.count = finalCount + 1;
}
