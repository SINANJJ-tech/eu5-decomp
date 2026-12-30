#include "DiplomaticActionCommandUIClickAction_BuildResult.h"

// Dynamically casts the action object and extracts its inner target pointer.
// If the cast fails or the inner target is null, zero-initializes output;
// otherwise queries an intermediate result and a global handle, resolves the
// handle, and writes the finalized result into output, returning output's
// address.
extern "C" EU5_ABI unsigned long long DiplomaticActionCommandUIClickAction_BuildResult(CDiplomaticActionCommandUIClickAction* self, ActionResult* output) // GUESS: builds UI click action result into output buffer
{
    void* actionObject = self->actionObject;
    CastActionTarget* castResult = static_cast<CastActionTarget*>(
        DynamicCast(actionObject, nullptr, &gSourceTypeDescriptor, &gTargetTypeDescriptor, 0));
    void* innerTarget = nullptr;
    if (castResult != nullptr) {
        innerTarget = castResult->innerTarget;
    }
    if (castResult == nullptr || innerTarget == nullptr) {
        *output = ActionResult{};
        return reinterpret_cast<unsigned long long>(output);
    }
    IntermediateResult intermediate;
    ActionTarget_QueryIntermediate(innerTarget, &intermediate);
    ActionHandle handle;
    GlobalContext_GetHandle(gGameState, &handle, 1);
    unsigned long long resolvedValue = Country_ResolveById(&handle);
    IntermediateResult_Finalize(&intermediate, output, resolvedValue);
    return reinterpret_cast<unsigned long long>(output);
}
