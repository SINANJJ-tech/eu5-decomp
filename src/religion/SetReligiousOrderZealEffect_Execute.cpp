#include "SetReligiousOrderZealEffect_Execute.h"

// Extracts the religious order ID from the context's target scope when its type matches, otherwise uses an invalid sentinel ID.
// Resolves the religious order, evaluates the effect's zeal expression, and applies the resulting zeal value to the order.
extern "C" EU5_ABI void SetReligiousOrderZealEffect_Execute( // GUESS: executes set religious order zeal effect
    CSetReligiousOrderZealEffect* effect,
    EffectContext* context) {
    const ScopeTarget* scope = context->targetScope;
    unsigned int orderId = kInvalidReligiousOrderId;
    if (scope->typeTag == kReligiousOrderScopeType) {
        orderId = scope->objectId;
    }

    ReligiousOrder* order = ResolveReligiousOrder(&orderId);

    ZealValue evaluatedZeal;
    ValueExpression_Evaluate(
        &effect->zealExpression,
        &evaluatedZeal,
        context,
        context->evalState,
        &effect->metadata);

    SetReligiousOrderZeal(order, evaluatedZeal);
}
