#include "DestroyBuildingCommand_Execute.h"

// Resolves the target object from offset 0x20 and checks its second vtable slot.
// Returns 0 if the check fails; otherwise resolves the country from offset 0x24
// and invokes the destroy-building execution function with the country, target, and user data.
extern "C" EU5_ABI unsigned int DestroyBuildingCommand_Execute(CDestroyBuildingCommand* self, void* userData) // GUESS: validates target and executes destroy building command
{
    BuildingTarget* target = ResolveBuildingTarget(&self->targetHandle);
    if (!target->vtable->isValid(target)) {
        return 0;
    }

    void* country = Country_ResolveById(&self->countryId);
    return ExecuteDestroyBuilding(country, target, userData);
}
