#include "DestroyStrategicMilitaryObjectiveCommand_IsValid.h"

// Resolves and validates the command's owner handle, returning true immediately if the objective path is empty.
// Otherwise resolves and validates the owner again, wraps its root objective in a single-element list, and walks the index path down the objective tree.
// Returns whether the resolved node (or the global fallback node when the path is empty or an index is out of bounds) is non-null.
extern "C" EU5_ABI bool DestroyStrategicMilitaryObjectiveCommand_IsValid(
    CDestroyStrategicMilitaryObjectiveCommand* self) {
    ResolvedOwner* firstOwner = ResolveObjectiveOwner(&self->ownerHandle);
    if (!firstOwner->vtable->isValid(firstOwner)) {
        return false;
    }

    if (self->objectivePath.count == 0) {
        return true;
    }

    ResolvedOwner* owner = ResolveObjectiveOwner(&self->ownerHandle);
    if (!owner->vtable->isValid(owner)) {
        return false;
    }

    StrategicObjectiveNode* fallbackNode = kFallbackObjectiveNode;

    RootNodeList rootList;
    rootList.allocator = &rootList.inlineAllocator;
    rootList.inlineAllocator.vtable = kInlineStorageAllocatorVTable;
    rootList.inlineAllocator.inlineBuffer = &rootList.rootSlot;
    rootList.inlineAllocator.inlineCapacity = 1;
    rootList.array.data = &rootList.rootSlot;
    rootList.array.capacity = 1;
    rootList.rootSlot = owner->rootObjective;
    rootList.array.count = 1;

    const long long pathCount = static_cast<long long>(self->objectivePath.count);
    if (pathCount == 0) {
        return fallbackNode != nullptr;
    }

    const int* pathIndices = self->objectivePath.data;
    const unsigned long long stepCount = static_cast<unsigned long long>(pathCount);
    const NodePointerArray* currentChildren = &rootList.array;
    StrategicObjectiveNode* currentNode = nullptr;

    for (unsigned long long i = 0; i != stepCount; ++i) {
        const int childIndex = pathIndices[i];
        if (childIndex < 0 || childIndex >= currentChildren->count) {
            return fallbackNode != nullptr;
        }
        currentNode = currentChildren->data[childIndex];
        if (i + 1 != stepCount) {
            currentChildren = &currentNode->children;
        }
    }

    return currentNode != nullptr;
}
