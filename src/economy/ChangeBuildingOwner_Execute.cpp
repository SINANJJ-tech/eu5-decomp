#include "ChangeBuildingOwner_Execute.h"

// Looks up a building object from the tagged parameter and resolves the target owner either dynamically or directly from the parameter.
// If both the building object and the resolved owner object pass their virtual validity checks, updates the building with the resolved owner identifier.
extern "C" EU5_ABI void ChangeBuildingOwner_Execute(void* ownerParam, void* paramParam) // GUESS: executes building owner change effect
{
    CChangeBuildingOwner* owner = static_cast<CChangeBuildingOwner*>(ownerParam);
    BuildingOwnerParam* param = static_cast<BuildingOwnerParam*>(paramParam);

    ChangeBuildingOwnerFrame frame;

    if (param->data->tag == kBuildingTag) {
        frame.querySlot.dword = param->data->value;
    } else {
        frame.querySlot.dword = kInvalidId;
    }

    ValidatedObject* building = ResolveBuildingById(&frame.querySlot.dword, param);

    void* rawResult = nullptr;
    if (owner->status != 0) {
        ScopeExpression_Evaluate(&owner->context, &frame.querySlot.dword, param, &owner->subObject, 0, 0);
        if (frame.querySlot.word == kOwnerTag) {
            frame.evaluatedOwnerId = frame.evaluatedValue;
        } else {
            frame.evaluatedOwnerId = kInvalidId;
        }
        rawResult = Country_ResolveById2(&frame.evaluatedOwnerId);
    } else {
        if (param->data->tag == kOwnerTag) {
            frame.querySlot.dword = param->data->value;
        } else {
            frame.querySlot.dword = kInvalidId;
        }
        rawResult = Country_ResolveById2(&frame.querySlot.dword);
    }

    OwnerLookupResult* result = static_cast<OwnerLookupResult*>(rawResult);

    if (building->vtable->isValid(building)) {
        ValidatedObject* ownerObject = &result->object;
        if (ownerObject->vtable->isValid(ownerObject)) {
            SetBuildingOwner(building, result->ownerId);
        }
    }
}
