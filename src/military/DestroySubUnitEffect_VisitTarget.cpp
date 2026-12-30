#include "DestroySubUnitEffect_VisitTarget.h"

// Looks up the sub-unit referenced by the current scope and checks its validity.
// If the low byte of the validity status is non-zero, builds a sub-unit scope
// from the resolved ID and passes it to the visitor, then returns the status.
extern "C" EU5_ABI unsigned int DestroySubUnitEffect_VisitTarget(
    CDestroySubUnitEffect* effect,
    EffectContext* context,
    SubUnitVisitor* visitor) {
    constexpr unsigned short kSubUnitScopeType = 0x0Au;
    constexpr unsigned int kInvalidSubUnitId = 0xFFFFFFFFu;

    const ScopeObject* currentScope = context->scope;
    unsigned int subUnitId = kInvalidSubUnitId;
    if (currentScope->type == kSubUnitScopeType) {
        subUnitId = static_cast<unsigned int>(currentScope->value);
    }

    SubUnit* subUnit = ResolveUnit(&subUnitId);
    const unsigned int validStatus = subUnit->vtable->isValid(subUnit);
    if ((validStatus & 0xFFu) != 0u) {
        ScopeObject targetScope;
        targetScope.type = kSubUnitScopeType;
        targetScope.flags = 0u;
        targetScope.value = static_cast<unsigned long long>(subUnit->id);

        visitor->vtable->visit(
            visitor,
            &targetScope,
            nullptr,
            nullptr,
            effect,
            context,
            nullptr,
            nullptr);
    }

    return validStatus;
}
