#include "ChangeLeaderCommand_Serialize.h"

// Serializes the command's leader IDs when they are not equal to -1.
// Writes the secondary leader ID first if valid, followed by the primary leader ID if valid.
extern "C" EU5_ABI void ChangeLeaderCommand_Serialize(CChangeLeaderCommand* self, SerializerWriter* writer)
{
    constexpr int kInvalidId = -1;
    constexpr int kUnknownSecondaryLeaderToken = 0x284C;
    constexpr int kUnknownPrimaryLeaderToken = 0x27F7;
    constexpr int kAssignToken = 1;
    constexpr int kEndEntryToken = 0x10;

    if (self->secondaryLeaderId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnknownSecondaryLeaderToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->secondaryLeaderId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->primaryLeaderId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnknownPrimaryLeaderToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->primaryLeaderId);
        return Serializer_WriteToken(writer, kEndEntryToken);
    }
}
