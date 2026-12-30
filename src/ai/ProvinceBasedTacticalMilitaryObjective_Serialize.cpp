#include "ProvinceBasedTacticalMilitaryObjective_Serialize.h"

// Serializes the objective's province ID array into the given serializer context.
// Returns immediately when the count is zero or negative; otherwise opens a block when
// nesting depth is non-negative, writes each province ID, and closes the block if needed.
extern "C" EU5_ABI void ProvinceBasedTacticalMilitaryObjective_Serialize(
    CProvinceBasedTacticalMilitaryObjective* self,
    SerializerContext* context)
{
    int count = self->provinceCount;
    if (count == 0) {
        return;
    }
    if (count <= 0) {
        return;
    }

    int* provinceIds = self->provinceIds;

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kUnknownFieldKey);
    Serializer_WriteToken(context, kAssignToken);

    int depth = context->nestingDepth;
    if (depth >= 0) {
        Serializer_WriteToken(context, kOpenBlockToken);
        Serializer_WriteToken(context, kSeparatorToken);
        depth = context->nestingDepth;
    }
    context->nestingDepth = depth + 1;

    for (int i = 0; i != count; ++i) {
        Serializer_WriteUInt32(context, provinceIds[i]);
        Serializer_WriteToken(context, kSeparatorToken);
    }

    int previousDepth = context->nestingDepth;
    context->nestingDepth = previousDepth - 1;
    if (previousDepth <= 0) {
        return;
    }

    Serializer_WriteToken(context, kCloseBlockToken);
    return Serializer_WriteToken(context, kEndEntryToken);
}
