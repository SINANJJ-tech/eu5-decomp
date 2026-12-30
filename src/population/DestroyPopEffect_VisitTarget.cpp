#include "DestroyPopEffect_VisitTarget.h"

// Evaluates the effect's target expression to obtain a pop ID, looks up the
// corresponding pop entry, and wraps its handle in a pop scope value. It then
// passes that resolved scope to the visitor's virtual callback and returns 1.
extern "C" EU5_ABI unsigned char DestroyPopEffect_VisitTarget(
    CDestroyPopEffect* self,
    EffectContext* context,
    EffectVisitor* visitor
) {
    constexpr unsigned short kPopScopeType = 0x0Du;
    constexpr unsigned int kInvalidPopId = 0xFFFFFFFFu;

    ScopeValue resolvedScope;
    resolvedScope.flags = 0u;

    ScopeValue evalResult;
    ScopeExpression_Evaluate(
        &self->targetExpr,
        &evalResult,
        context,
        &self->metadata,
        0u,
        0u
    );

    unsigned int popId = kInvalidPopId;
    if (evalResult.scopeType == kPopScopeType) {
        popId = static_cast<unsigned int>(evalResult.payload);
    }

    const PopEntry* popEntry = LookupPop(&popId);

    resolvedScope.scopeType = kPopScopeType;
    resolvedScope.payload = static_cast<unsigned long long>(popEntry->popHandle);

    visitor->vtable->visit(
        visitor,
        context->primaryState,
        &resolvedScope,
        nullptr,
        self,
        context,
        nullptr,
        nullptr
    );

    return 1u;
}
