#include "DetachLeviesCommand_Serialize.h"

// Serializes the target levy ID if it is not equal to -1.
// Returns immediately when the target levy ID is -1.
extern "C" EU5_ABI void DetachLeviesCommand_Serialize(CDetachLeviesCommand* self, void* writer)
{
    constexpr int kInvalidId = -1;
    constexpr unsigned int kUnknownLevyIdToken = 0x27F7u;
    constexpr unsigned int kAssignToken = 1u;
    constexpr unsigned int kEndEntryToken = 0x10u;

    if (self->targetLevyId == kInvalidId) {
        return;
    }

    Serializer_BeginField(writer, writer);
    Serializer_WriteToken(writer, kUnknownLevyIdToken);
    Serializer_WriteToken(writer, kAssignToken);

    int targetLevyId = self->targetLevyId;
    Serializer_WriteUInt32(writer, targetLevyId);

    return Serializer_WriteToken(writer, kEndEntryToken);
}
