#include "DetachLeviesCommand_Serialize.h"

// Serializes the target levy ID if it is not equal to -1.
// Returns immediately when the target levy ID is -1.
extern "C" EU5_ABI void DetachLeviesCommand_Serialize(CDetachLeviesCommand* self, void* writer)
{
    constexpr int kInvalidId = -1;
    constexpr unsigned int kUnknownToken27F7 = 0x27F7u; // GUESS: serializer token
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->targetLevyId == kInvalidId) {
        return;
    }

    Serializer_BeginField(writer, writer);
    Serializer_WriteToken(writer, kUnknownToken27F7);
    Serializer_WriteToken(writer, kAssignToken);

    int targetLevyId = self->targetLevyId;
    Serializer_WriteUInt32(writer, targetLevyId);

    return Serializer_WriteToken(writer, kEndEntryToken);
}
