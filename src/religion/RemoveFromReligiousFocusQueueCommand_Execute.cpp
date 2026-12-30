#include "RemoveFromReligiousFocusQueueCommand_Execute.h"

// Resolves the target owner from the command and removes all matching focus entries from its queue.
// If the removed focus matches the last queued entry (or null when empty), it clears the active focus progress field.
// Finally, it notifies the owner that its state changed with the dirty mask.
extern "C" EU5_ABI void RemoveFromReligiousFocusQueueCommand_Execute(
    CRemoveFromReligiousFocusQueueCommand* command) {
    ReligiousFocusOwner* const owner = Country_ResolveById2(&command->countryRef);
    const ReligiousFocus* const focus = command->focus;

    const i32 initialCount = owner->focusQueue.count;
    const ReligiousFocus* const activeFocus =
        (initialCount != 0)
            ? owner->focusQueue.data[static_cast<i64>(initialCount) - 1]
            : nullptr;
    if (focus == activeFocus) {
        owner->activeFocusProgress = 0;
    }

    i32 writeIndex = 0;
    if (initialCount > 0) {
        const ReligiousFocus* const* const items = owner->focusQueue.data;
        while (writeIndex < initialCount && items[writeIndex] != focus) {
            ++writeIndex;
        }
    }

    for (i32 readIndex = writeIndex + 1;
         readIndex < owner->focusQueue.count;
         ++readIndex) {
        const ReligiousFocus* const item = owner->focusQueue.data[readIndex];
        if (item != focus) {
            owner->focusQueue.data[writeIndex] = item;
            ++writeIndex;
        }
    }

    if (writeIndex < owner->focusQueue.count) {
        owner->focusQueue.count = writeIndex;
    }

    return UpdateTargetEntity(owner, kOwnerDirtyMask);
}
