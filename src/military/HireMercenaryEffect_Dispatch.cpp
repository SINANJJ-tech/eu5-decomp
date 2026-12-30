#include "HireMercenaryEffect_Dispatch.h"

// Evaluates the target mercenary scope and resolves both the mercenary object and the hirer object from the current scope.
// If either resolved object fails its validity check, returns false.
// Otherwise packages both resolved object identifiers into scope values, dispatches them to the sink, and returns true.
extern "C" EU5_ABI bool HireMercenaryEffect_Dispatch(
    CHireMercenaryEffect* self,
    ScopeContext* scopeContext,
    EffectSink* sink) { // GUESS: resolves hirer and mercenary scopes and dispatches effect
    constexpr u32 kInvalidId = 0xFFFFFFFFu;
    constexpr u16 kHirerScopeTag = 0x08u;
    constexpr u16 kMercenaryScopeTag = 0x25u;

    ScopeValue evaluatedScope{};
    ScopeExpression_Evaluate(
        &self->targetEvaluator,
        &evaluatedScope,
        scopeContext,
        &self->contextInfo,
        0u,
        0u);

    u32 mercenaryId = kInvalidId;
    if (static_cast<u16>(evaluatedScope.typeTag) == kMercenaryScopeTag) {
        mercenaryId = static_cast<u32>(evaluatedScope.payload);
    }
    MercenaryObject* mercenary = LookupMercenaryById(&mercenaryId);

    const ScopeValue* rootScope = scopeContext->currentScope;
    u32 hirerId = kInvalidId;
    if (static_cast<u16>(rootScope->typeTag) == kHirerScopeTag) {
        hirerId = static_cast<u32>(rootScope->payload);
    }
    HirerObject* hirer = Country_ResolveById2(&hirerId);

    if (!hirer->validatable.vtable->isValid(&hirer->validatable)) {
        return false;
    }
    if (!mercenary->vtable->isValid(mercenary)) {
        return false;
    }

    ScopeValue hirerArg{};
    hirerArg.typeTag = static_cast<u32>(kHirerScopeTag);
    hirerArg.payload = static_cast<u64>(hirer->id);

    ScopeValue mercenaryArg{};
    mercenaryArg.typeTag = static_cast<u32>(kMercenaryScopeTag);
    mercenaryArg.payload = static_cast<u64>(mercenary->id);

    sink->vtable->dispatch(
        sink,
        &hirerArg,
        &mercenaryArg,
        0ULL,
        self,
        scopeContext,
        0ULL,
        0ULL);

    return true;
}
