#include "CancelAreaExplorationEffect_Execute.h"

// Evaluates the effect target into a scope buffer and looks up the matching
// area entry in the global area manager, falling back to the default entry if
// the tag, manager, or index is invalid. Passes the entry's identifier to the
// visitor's virtual callback and returns 1.
extern "C" EU5_ABI unsigned char CancelAreaExplorationEffect_Execute(CCancelAreaExplorationEffect* effect, void** payload, ExplorationVisitor* visitor)
{
    constexpr unsigned short kAreaScopeTag = 0x18u;
    constexpr unsigned int kIndexMask = 0x7FFFFFFFu;
    constexpr unsigned int kAreaEntryShift = 8u;

    ScopeEvalBuffer buffer;
    AreaCallbackParams params;
    params.flags = 0;

    ScopeExpression_Evaluate(effect->unknown_0x50, &buffer, payload, effect->unknown_0x10, 0, 0);

    AreaEntry* areaEntry;
    if (buffer.tag != kAreaScopeTag) {
        areaEntry = gFallbackAreaEntry;
    } else {
        long long rawValue = buffer.value;
        int entryIndex = static_cast<int>(rawValue);
        AreaManager* manager = gAreaManager;
        if (manager == nullptr || entryIndex < 0) {
            areaEntry = gFallbackAreaEntry;
        } else {
            int entryCount = manager->entryCount;
            if (entryCount <= entryIndex) {
                areaEntry = gFallbackAreaEntry;
            } else {
                unsigned int maskedIndex = static_cast<unsigned int>(entryIndex) & kIndexMask;
                long long baseAddress = manager->entriesBase;
                unsigned long long entryAddress = (static_cast<unsigned long long>(maskedIndex) << kAreaEntryShift) + static_cast<unsigned long long>(baseAddress);
                areaEntry = reinterpret_cast<AreaEntry*>(entryAddress);
            }
        }
    }

    params.tag = kAreaScopeTag;
    int resolvedId = areaEntry->areaId;
    params.areaId = static_cast<long long>(resolvedId);

    void* payloadValue = *payload;
    visitor->vtable->onAreaResolved(visitor, payloadValue, &params, 0, effect, payload, 0, 0);

    return 1;
}
