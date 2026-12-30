#include "HuntArmiesBaseObjective_Serialize.h"

// Serializes the objective's target ID when it is not -1.
// If the inner data count is non-zero, also serializes the nested data block.
extern "C" EU5_ABI void HuntArmiesBaseObjective_Serialize(CHuntArmiesBaseObjective* self, void* writer)
{
    constexpr int kInvalidId = -1;
    constexpr int kUnknownTargetIdToken = 0x2DD2;
    constexpr int kUnknownInnerDataToken = 0x2DC0;
    constexpr int kAssignToken = 1;
    constexpr int kEndEntryToken = 0x10;

    if (self->targetId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnknownTargetIdToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->targetId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->innerDataCount != 0) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnknownInnerDataToken);
        Serializer_WriteToken(writer, kAssignToken);
        SerializerWriter_WriteInnerData(writer, static_cast<void*>(self->innerData));
        return Serializer_WriteToken(writer, kEndEntryToken);
    }
}
