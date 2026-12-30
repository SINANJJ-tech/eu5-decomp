#include "SetCountryMilitaryStanceEffect_Execute.h"

// Resolves the country from the current scope if its tag matches the country scope type.
// Evaluates the effect's stance expression, resolves the resulting military stance, and assigns it to the country's military state.
extern "C" EU5_ABI void SetCountryMilitaryStanceEffect_Execute( // GUESS: executes set country military stance effect
    CSetCountryMilitaryStanceEffect* self,
    EffectContext* context) {
    constexpr u16 kCountryScopeTag = 8u;
    constexpr u32 kInvalidCountryId = 0xFFFFFFFFu;

    const ScopeObject* scope = context->currentScope;
    u32 countryId = kInvalidCountryId;
    if (scope->typeTag == kCountryScopeTag) {
        countryId = scope->objectId;
    }

    Country* country = Country_ResolveById2(&countryId);

    StanceRef stanceRef;
    ScopeExpression_Evaluate(
        &self->stanceExpr,
        &stanceRef,
        context,
        &self->evalMeta,
        0u,
        0u);

    MilitaryStance* stance = ResolveMilitaryStance(&stanceRef);
    country->military->militaryStance = stance;
}
