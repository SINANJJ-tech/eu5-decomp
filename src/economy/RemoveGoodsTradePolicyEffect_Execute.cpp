#include "RemoveGoodsTradePolicyEffect_Execute.h"

// Resolves the target handle from the incoming scope descriptor and evaluates
// the effect's target context into a policy object. If the object's validity
// check succeeds, it is passed to the removal helper; otherwise null is passed.
extern "C" EU5_ABI unsigned long long RemoveGoodsTradePolicyEffect_Execute(CRemoveGoodsTradePolicyEffect* effect, GoodsTradeScopeData** scopeDataPtr)
{
    constexpr unsigned short kExpectedScopeTag = 8;
    constexpr int kInvalidTargetId = -1;

    GoodsTradeScopeData* scopeData = *scopeDataPtr;

    int targetId;
    if (scopeData->tag == kExpectedScopeTag) {
        targetId = scopeData->targetId;
    } else {
        targetId = kInvalidTargetId;
    }

    EffectContext context;
    context.targetId = targetId;

    unsigned long long targetHandle = Country_ResolveById2(&context);

    ScopeExpression_Evaluate(effect->unknown_0x50, &context, scopeDataPtr, effect->unknown_0x10, 0ULL, 0ULL);

    PolicyObject* policyObject = ResolvePolicyObject(&context);

    bool keepObject = policyObject->vtable->isValid(policyObject);
    PolicyObject* selectedObject = keepObject ? policyObject : nullptr;

    return RemoveGoodsTradePolicy(targetHandle, selectedObject, nullptr);
}
