#include "AddPopSatisfactionEffect_Execute.h"

// Resolves the pop referenced by the current scope and checks whether it is valid.
// For a valid pop, evaluates the satisfaction delta expression, adds any nonzero delta, recomputes satisfaction, and updates the stored value clamped to [0, 100000].
// For an invalid pop, formats a null-target error message and passes it to the effect error logger.
extern "C" EU5_ABI void AddPopSatisfactionEffect_Execute(
    CAddPopSatisfactionEffect* self,
    ScopeContext* context) {
    constexpr unsigned short kPopScopeType = 0x000Du;
    constexpr unsigned int kInvalidPopId = 0xFFFFFFFFu;
    constexpr long long kMaxSatisfaction = 0x186A0LL;
    constexpr unsigned int kBufferCapacity = 0x200u;
    constexpr int kMaxBufferLength = 0x1FF;

    const ScopeTarget* target = context->target;
    unsigned int popId = (target->scopeType == kPopScopeType) ? target->objectId : kInvalidPopId;

    Pop* pop = Pop_ResolveById(&popId);

    if (pop->vtable->isValid(pop)) {
        long long delta = 0;
        ValueExpression_Evaluate(
            &self->satisfactionExpr,
            &delta,
            context,
            context->extraContext,
            &self->effectMeta);

        if (delta != 0) {
            pop->satisfactionDelta += delta;
        }

        long long computedSatisfaction = 0;
        RecalculatePopRating(pop, &computedSatisfaction, 0u);

        long long clamped = (computedSatisfaction > 0) ? computedSatisfaction : 0;
        clamped = (clamped < kMaxSatisfaction) ? clamped : kMaxSatisfaction;

        if (pop->satisfaction != clamped) {
            pop->satisfaction = clamped;
        }
    } else {
        FixedBuffer512 buffer;
        buffer.length = 0;

        int written = FormatString(buffer.text, kBufferCapacity, kInvalidScopeFormat, kEffectName);
        buffer.length = (written < kMaxBufferLength) ? written : kMaxBufferLength;

        ErrorStringView message;
        message.data = buffer.text;
        message.length = MeasureString(buffer.text);
        message.flags = 0u;

        ReportEffectError(self, &message);
    }
}
