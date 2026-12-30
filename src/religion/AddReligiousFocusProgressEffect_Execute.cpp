#include "AddReligiousFocusProgressEffect_Execute.h"

// Resolves the target entity from the current scope, evaluates the progress delta,
// and applies it to the entity's religious focus state. If the state changed, it
// triggers either the secondary update path or the direct entity update path.
extern "C" EU5_ABI void AddReligiousFocusProgressEffect_Execute( // GUESS: executes religious focus progress effect
    CAddReligiousFocusProgressEffect* effect,
    EffectContext* context) {
    constexpr unsigned short kExpectedScopeType = 8u;
    constexpr unsigned int kInvalidObjectId = 0xFFFFFFFFu;
    constexpr unsigned int kUpdateFlags = 0x7FFFu;

    const ScopeValue* scope = context->currentScope;
    unsigned int targetId =
        (scope->scopeType == kExpectedScopeType) ? scope->objectId : kInvalidObjectId;

    TargetEntity* target = Country_ResolveById2(&targetId);

    long long progressDelta;
    ValueExpression_Evaluate(
        &effect->progressExpr,
        &progressDelta,
        context,
        context->extraContext,
        &effect->sourceInfo);

    const bool changed = AddReligiousFocusProgress(&target->religiousFocus, progressDelta);
    if (!changed) {
        return;
    }

    if (target->useSecondaryUpdate != 0u) {
        UpdateSecondaryTarget(&target->secondaryUpdateTarget, kUpdateFlags);
    } else {
        UpdateTargetEntity(target, kUpdateFlags);
    }
}
