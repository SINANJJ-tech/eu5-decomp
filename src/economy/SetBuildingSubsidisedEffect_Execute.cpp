#include "SetBuildingSubsidisedEffect_Execute.h"

// Reads the building identifier from the context scope value if its tag matches 0x2C,
// or uses -1 otherwise, and resolves the target building object.
// Evaluates the effect's subsidised flag and writes the resulting byte to offset 0x68 of the building.
extern "C" EU5_ABI void SetBuildingSubsidisedEffect_Execute(CSetBuildingSubsidisedEffect* self, EffectContext* context) // GUESS: evaluates and stores building subsidised flag
{
    constexpr unsigned short kBuildingScopeTag = 0x2C;
    constexpr int kInvalidBuildingId = -1;

    int buildingId;
    TaggedScopeValue* scopeValue = context->scopeValue;
    if (scopeValue->tag != kBuildingScopeTag) {
        buildingId = kInvalidBuildingId;
    } else {
        buildingId = scopeValue->value;
    }

    BuildingState* building = ResolveBuildingById(&buildingId);
    unsigned char subsidised = EvaluateSubsidisedFlag(&self->subsidisedExpr, context, context->extraContext, &self->extraData);
    building->subsidised = subsidised;
}
