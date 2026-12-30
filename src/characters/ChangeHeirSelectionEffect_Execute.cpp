#include "ChangeHeirSelectionEffect_Execute.h"

// Looks up the target country from the context scope, evaluates and resolves
// the effect's heir selection query, and selects either the country's own heir
// selection component or the fallback global component if invalid. Finally
// applies the resolved heir selection to the chosen component.
extern "C" EU5_ABI void ChangeHeirSelectionEffect_Execute(
    CChangeHeirSelectionEffect* self,
    EffectContext* context
) {
    constexpr unsigned short kCountryScopeType = 8u;
    constexpr unsigned int kInvalidTargetId = 0xFFFFFFFFu;

    Scope* scope = context->scope;
    unsigned int targetId = (scope->typeTag == kCountryScopeType)
        ? scope->objectId
        : kInvalidTargetId;

    TargetCountry* target = Country_ResolveById2(&targetId);

    HeirSelectionRef heirSelectionRef;
    ScopeExpression_Evaluate(
        &self->heirSelectionQuery,
        &heirSelectionRef,
        context,
        &self->contextData,
        0u,
        0u
    );

    HeirSelection* heirSelection = ResolveHeirSelection(&heirSelectionRef);

    HeirSelectionComponent* targetComponent = nullptr;
    if (target->stateInterface.vtable->isValid(&target->stateInterface)) {
        targetComponent = &target->heirSelection;
    } else {
        targetComponent = gFallbackGovernment;
    }

    ApplyHeirSelection(targetComponent, heirSelection, true);
}
