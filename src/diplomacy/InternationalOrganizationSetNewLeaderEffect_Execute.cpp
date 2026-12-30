#include "InternationalOrganizationSetNewLeaderEffect_Execute.h"

// Extracts an international organization id from the script value handle and looks up the organization.
// Resolves the new leader either by evaluating the effect's custom target expression or by reading a country id directly from the handle.
// Assigns the resolved leader's id to the organization and returns the result of that call.
extern "C" EU5_ABI unsigned long long InternationalOrganizationSetNewLeaderEffect_Execute(CInternationalOrganizationSetNewLeaderEffect* effect, ScriptValueHandle* valueHandle) { // GUESS: executes the set new leader effect
    EffectEvalFrame frame;

    ScriptObject* firstObj = valueHandle->object;
    unsigned int firstKey = kInvalidId;
    if (static_cast<unsigned short>(firstObj->type) == kTagOrganizationRef) {
        firstKey = firstObj->payload;
    }
    frame.slot.tagOrId = firstKey;

    CInternationalOrganization* organization = LookupInternationalOrganization(&frame.slot.tagOrId);

    LeaderCountry* leader;

    if (effect->hasCustomLeader != 0u) {
        ScopeExpression_Evaluate(&effect->targets, &frame.slot, valueHandle, &effect->context, 0u, 0u);

        unsigned int leaderKey = kInvalidId;
        if (static_cast<unsigned short>(frame.slot.tagOrId) == kTagCountry) {
            leaderKey = frame.slot.payload;
        }
        frame.altKey = leaderKey;
        leader = Country_ResolveById(&frame.altKey);
    } else {
        ScriptObject* secondObj = valueHandle->object;
        unsigned int leaderKey = kInvalidId;
        if (static_cast<unsigned short>(secondObj->type) == kTagCountry) {
            leaderKey = secondObj->payload;
        }
        frame.slot.tagOrId = leaderKey;
        leader = Country_ResolveById(&frame.slot.tagOrId);
    }

    return InternationalOrganization_SetNewLeader(organization, leader->id, true);
}
