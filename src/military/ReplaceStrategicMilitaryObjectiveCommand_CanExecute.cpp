#include "ReplaceStrategicMilitaryObjectiveCommand_CanExecute.h"

// Validates that the command's owner is valid and, when a path is specified, walks the owner's objective tree along the path indices.
// Returns true if the resolved target node (or empty path) is valid and a non-null replacement objective is present.
extern "C" EU5_ABI bool ReplaceStrategicMilitaryObjectiveCommand_CanExecute(
    CReplaceStrategicMilitaryObjectiveCommand* self) {
    ResolvedOwner* const initialOwner = ResolveObjectiveOwner(&self->ownerRef);
    if (!initialOwner->vtable->isValid(initialOwner)) {
        return false;
    }

    if (self->pathIndices.count == 0) {
        return self->replacementObjective != nullptr;
    }

    ResolvedOwner* const owner = ResolveObjectiveOwner(&self->ownerRef);
    if (!owner->vtable->isValid(owner)) {
        return false;
    }

    ObjectiveNode* const fallbackNode = kFallbackObjectiveNode;

    ObjectiveNode* rootElement = owner->rootObjective;
    InlineStorageAllocator rootAllocator{};
    rootAllocator.vtable = kInlineStorageAllocatorVTable;
    rootAllocator.buffer = &rootElement;
    rootAllocator.capacity = 1;

    ObjectiveNodeArray rootList{};
    rootList.data = &rootElement;
    rootList.capacity = 1;
    rootList.count = 1;
    rootList.allocator = &rootAllocator;

    ObjectiveNode* targetNode = fallbackNode;
    const i64 pathCount = static_cast<i64>(self->pathIndices.count);
    if (pathCount != 0) {
        const i32* const pathData = self->pathIndices.data;
        const ObjectiveNodeArray* currentChildren = &rootList;
        for (i64 i = 0; i != pathCount; ++i) {
            const i32 childIndex = pathData[i];
            if (childIndex < 0 || childIndex >= currentChildren->count) {
                targetNode = fallbackNode;
                break;
            }
            targetNode = currentChildren->data[static_cast<i64>(childIndex)];
            currentChildren = &targetNode->children;
        }
    }

    if (targetNode == nullptr) {
        return false;
    }

    return self->replacementObjective != nullptr;
}
