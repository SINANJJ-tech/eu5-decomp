#include "JoinReligiousOrderEffect_Execute.h"

// Resolves and validates the primary entity from the current scope, then evaluates
// the target expression to resolve and validate the religious order. When both are
// valid, it applies the join operation using the primary entity's ID.
extern "C" EU5_ABI void JoinReligiousOrderEffect_Execute( // GUESS: executes join religious order effect
    CJoinReligiousOrderEffect* effect,
    EffectContext* context) {
    constexpr unsigned short kPrimaryScopeTag = 0x000Bu;
    constexpr unsigned short kTargetScopeTag = 0x008Au;
    constexpr unsigned int kInvalidId = 0xFFFFFFFFu;

    const ScopeValue* currentScope = context->currentScope;
    unsigned int primaryId = (currentScope->typeTag == kPrimaryScopeTag)
        ? currentScope->objectId
        : kInvalidId;

    PrimaryObject* primary = Character_ResolveById(&primaryId);
    if (!primary->vtable->isValid(primary)) {
        return;
    }

    ScopeValue evaluatedScope;
    ScopeExpression_Evaluate(
        &effect->targetExpr,
        &evaluatedScope,
        context,
        &effect->evalData,
        0u,
        0u);

    unsigned int targetId = (evaluatedScope.typeTag == kTargetScopeTag)
        ? evaluatedScope.objectId
        : kInvalidId;

    TargetObject* target = ResolveTargetObject(&targetId);
    if (!target->vtable->isValid(target)) {
        return;
    }

    ApplyJoinReligiousOrder(target, primary->id);
}
