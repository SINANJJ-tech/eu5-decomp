#include "CancelConstructionCommand_Execute.h"

// Looks up the building type from the command's building ID and checks via its virtual method whether it can be canceled.
// If not cancelable, returns 0; otherwise looks up the province from the command's province ID and delegates cancellation to the helper.
extern "C" unsigned int EU5_ABI CancelConstructionCommand_Execute(CCancelConstructionCommand* self, CommandContext* context)
{
    BuildingType* buildingType = LookupBuildingType(&self->buildingId);
    if (!buildingType->vptr->isCancelable(buildingType))
    {
        return 0u;
    }
    Province* province = Country_ResolveById(&self->provinceId);
    return CancelProvinceConstruction(province, buildingType, context);
}
