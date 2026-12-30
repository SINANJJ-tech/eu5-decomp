#include "ChangePopAllegianceEffect_VisitRelation.h"

// Resolves the current pop scope and evaluates the effect's allegiance target expression.
// If both resolved objects report valid, builds scope values from their IDs and passes them to the visitor.
// Returns 1 when the visitor is invoked, or 0 if either resolved object is invalid.
extern "C" EU5_ABI unsigned char ChangePopAllegianceEffect_VisitRelation(
    CChangePopAllegianceEffect* effect,
    EventScopeContext* context,
    EffectVisitor* visitor) {
    constexpr unsigned short kPopScopeType = 0x0Du;
    constexpr unsigned short kAllegianceTargetScopeType = 0x1Eu;
    constexpr unsigned int kInvalidObjectId = 0xFFFFFFFFu;

    const ScopeValue* currentScope = context->currentScope;
    unsigned int popId = kInvalidObjectId;
    if (currentScope->type == kPopScopeType) {
        popId = static_cast<unsigned int>(currentScope->data);
    }
    PopObject* pop = Pop_ResolveById(&popId);

    ScopeValue evaluatedTarget;
    ScopeExpression_Evaluate(
        &effect->targetExpr,
        &evaluatedTarget,
        context,
        &effect->sourceInfo,
        0u,
        0u);

    unsigned int targetId = kInvalidObjectId;
    if (evaluatedTarget.type == kAllegianceTargetScopeType) {
        targetId = static_cast<unsigned int>(evaluatedTarget.data);
    }
    AllegianceTargetObject* target = Rebel_ResolveById(&targetId);

    if (pop->vtable->isValid(pop) == 0u) {
        return 0u;
    }
    if (target->vtable->isValid(target) == 0u) {
        return 0u;
    }

    ScopeValue popScope;
    popScope.type = kPopScopeType;
    popScope.flags = 0u;
    popScope.data = static_cast<unsigned long long>(pop->id);

    ScopeValue targetScope;
    targetScope.type = kAllegianceTargetScopeType;
    targetScope.flags = 0u;
    targetScope.data = static_cast<unsigned long long>(target->id);

    visitor->vtable->visitRelation(
        visitor,
        &popScope,
        &targetScope,
        0ULL,
        effect,
        context,
        0ULL,
        0ULL);

    return 1u;
}
