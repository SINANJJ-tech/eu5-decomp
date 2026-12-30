#include "ChangePopOwnerEffect_VisitRelation.h"

// Resolves the pop from the current scope and obtains the target owner either by evaluating the target expression or falling back to the current scope.
// If both resolved objects report valid, packs their IDs into scope objects and passes them to the visitor.
// Returns 1 when the visitor is invoked, or 0 if either object is invalid.
extern "C" EU5_ABI unsigned char ChangePopOwnerEffect_VisitRelation(
    CChangePopOwnerEffect* effect,
    ScopeContext* context,
    EffectVisitor* visitor) {
    constexpr unsigned short kScopeTypePop = 0x0Du;
    constexpr unsigned short kScopeTypeTargetOwner = 0x08u;
    constexpr unsigned int kInvalidId = 0xFFFFFFFFu;

    const ScopeObject* initialScope = context->currentScope;
    unsigned int popId = (initialScope->type == kScopeTypePop)
        ? static_cast<unsigned int>(initialScope->value)
        : kInvalidId;
    PopObject* pop = Pop_ResolveById(&popId);

    unsigned int targetOwnerId = kInvalidId;
    if (effect->targetExpr.hasTarget != 0u) {
        ScopeObject evaluatedScope;
        ScopeExpression_Evaluate(
            &effect->targetExpr,
            &evaluatedScope,
            context,
            &effect->sourceInfo,
            0u,
            0u);
        if (evaluatedScope.type == kScopeTypeTargetOwner) {
            targetOwnerId = static_cast<unsigned int>(evaluatedScope.value);
        }
    } else {
        const ScopeObject* fallbackScope = context->currentScope;
        if (fallbackScope->type == kScopeTypeTargetOwner) {
            targetOwnerId = static_cast<unsigned int>(fallbackScope->value);
        }
    }

    TargetOwner* targetOwner = Country_ResolveById(&targetOwnerId);

    if (pop->base.vtable->isValid(&pop->base) == 0u) {
        return 0u;
    }
    if (targetOwner->base.vtable->isValid(&targetOwner->base) == 0u) {
        return 0u;
    }

    ScopeObject popScope;
    popScope.type = kScopeTypePop;
    popScope.flags = 0u;
    popScope.pad04 = 0u;
    popScope.value = static_cast<unsigned long long>(pop->base.id);

    ScopeObject targetScope;
    targetScope.type = kScopeTypeTargetOwner;
    targetScope.flags = 0u;
    targetScope.pad04 = 0u;
    targetScope.value = static_cast<unsigned long long>(targetOwner->base.id);

    visitor->vtable->visit(
        visitor,
        &popScope,
        &targetScope,
        nullptr,
        effect,
        context,
        nullptr,
        nullptr);

    return 1u;
}
