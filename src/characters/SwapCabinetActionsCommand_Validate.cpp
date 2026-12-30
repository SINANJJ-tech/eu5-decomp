#include "SwapCabinetActionsCommand_Validate.h"

// Resolves the country and validates the two cabinet action objects indexed by the command.
// If the first resolved action's query returns zero in its low byte, returns 0 immediately;
// otherwise resolves the second action and returns its query result.
extern "C" EU5_ABI unsigned int SwapCabinetActionsCommand_Validate(
    CSwapCabinetActionsCommand* self)
{
    Country* country = Country_ResolveById(&self->payload);
    CabinetActionObject* embedded = &country->stateObject;
    unsigned int firstState = embedded->vtable->queryValid(embedded);
    Government* government1 = (firstState & 0xFFu) ? &country->government : gFallbackGovernment;

    int index1 = self->payload.firstIndex;
    CabinetActionObject* action1;
    if (index1 < 0 || index1 >= government1->count) {
        action1 = gFallbackCabinetAction;
    } else {
        char* element = government1->entries + static_cast<long long>(index1) * 4;
        action1 = CabinetAction_ResolveById(element, government1);
    }

    unsigned int result1 = action1->vtable->queryValid(action1);
    if ((result1 & 0xFFu) == 0) {
        return 0;
    }

    unsigned int secondState = embedded->vtable->queryValid(embedded);
    Government* government2 = (secondState & 0xFFu) ? &country->government : gFallbackGovernment;

    int index2 = self->payload.secondIndex;
    CabinetActionObject* action2;
    if (index2 < 0 || index2 >= government2->count) {
        action2 = gFallbackCabinetAction;
    } else {
        char* element = government2->entries + static_cast<long long>(index2) * 4;
        action2 = CabinetAction_ResolveById(element);
    }

    return action2->vtable->queryValid(action2);
}
