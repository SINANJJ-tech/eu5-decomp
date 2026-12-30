#include "AttachToReligiousOrderEffect_Execute.h"

// Resolves the current scope to a target object from the global registry, falling back to a default object if invalid.
// If the target is valid, it evaluates the effect's religious order scope and resolves the order.
// When both target and religious order are valid, it attaches the target to the order and stores the order ID on the target.
extern "C" EU5_ABI void AttachToReligiousOrderEffect_Execute(
    CAttachToReligiousOrderEffect* effect,
    EffectContext* context) {
    const ScopeValue* scope = context->currentScope;
    TargetObject* target = nullptr;

    if (scope->type == kTargetScopeTag) {
        const TargetRegistry* registry = gGameState;
        const i32 targetId = static_cast<i32>(scope->data);
        TargetObject* resolved = (targetId > 0 && targetId < registry->count)
            ? registry->entries[targetId]
            : gDefaultLocation;

        if (resolved != nullptr && resolved->vtable->isValid(resolved)) {
            target = resolved;
        } else {
            target = gDefaultLocation;
        }
    } else {
        target = gDefaultLocation;
    }

    if (!target->vtable->isValid(target)) {
        return;
    }

    ScopeValue orderScope;
    ScopeExpression_Evaluate(
        &effect->religiousOrderAccessor,
        &orderScope,
        context,
        &effect->evalMeta,
        0U,
        0U);

    u32 orderId = (orderScope.type == kReligiousOrderScopeTag)
        ? static_cast<u32>(orderScope.data)
        : kInvalidOrderId;

    ReligiousOrder* order = ResolveTargetObject(&orderId);
    if (!order->vtable->isValid(order)) {
        return;
    }

    AttachTargetToReligiousOrder(order, target);
    SetTargetReligiousOrderId(target, order->id);
}
