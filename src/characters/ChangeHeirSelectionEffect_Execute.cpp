#include "ChangeHeirSelectionEffect_Execute.h"

// Looks up the target country from the context scope, evaluates and resolves
// the effect's heir selection query, and selects either the country's own
// government or the fallback government if the country is invalid. Finally
// applies the resolved heir selection to the chosen government.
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

    Government* targetGovernment = nullptr;
    if (target->stateInterface.vtable->isValid(&target->stateInterface)) {
        targetGovernment = &target->government;
    } else {
        targetGovernment = gFallbackGovernment;
    }

    ApplyHeirSelection(targetGovernment, heirSelection, true);
}
