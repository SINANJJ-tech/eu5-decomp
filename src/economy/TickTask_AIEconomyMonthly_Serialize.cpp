#include "TickTask_AIEconomyMonthly_Serialize.h"

// Saves the list of pending trades if there are any.
// Opens a block if the nesting depth is non-negative, calls each element's virtual serialize
// method, and closes the block if needed.
extern "C" EU5_ABI void TickTask_AIEconomyMonthly_Serialize(
    CTickTask_AIEconomyMonthly* self,
    SerializerContext* context)
{
    int count = self->pendingTradeCount;
    if (count <= 0) {
        return;
    }

    EconomyTaskElement* element = self->pendingTrades;

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kPendingTradesToken);
    Serializer_WriteToken(context, kAssignToken);

    int depth = context->nestingDepth;
    if (depth >= 0) {
        Serializer_WriteToken(context, kOpenBlockToken);
        Serializer_WriteToken(context, kSeparatorToken);
        depth = context->nestingDepth;
    }
    context->nestingDepth = static_cast<int>(static_cast<unsigned int>(depth) + 1u);

    for (int remaining = count; remaining > 0; --remaining) {
        element->vtable->serialize(element, context);
        Serializer_WriteToken(context, kSeparatorToken);
        ++element;
    }

    int previousDepth = context->nestingDepth;
    context->nestingDepth = static_cast<int>(static_cast<unsigned int>(previousDepth) - 1u);
    if (previousDepth > 0) {
        Serializer_WriteToken(context, kCloseBlockToken);
        return Serializer_WriteToken(context, kEndEntryToken);
    }
    return;
}
