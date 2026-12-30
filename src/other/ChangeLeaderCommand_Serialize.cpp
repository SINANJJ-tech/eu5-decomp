#include "ChangeLeaderCommand_Serialize.h"

// Serializes the command's leader IDs when they are not equal to -1.
// Writes the secondary leader ID first if valid, followed by the primary leader ID if valid.
extern "C" EU5_ABI void ChangeLeaderCommand_Serialize(CChangeLeaderCommand* self, SerializerWriter* writer)
{
    constexpr int kInvalidId = -1;
    constexpr int kUnknownSecondaryLeaderToken = 0x284C; // GUESS: serializer token
    constexpr int kUnknownToken27F7 = 0x27F7; // GUESS: serializer token
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->secondaryLeaderId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnknownSecondaryLeaderToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->secondaryLeaderId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->primaryLeaderId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnknownToken27F7);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->primaryLeaderId);
        return Serializer_WriteToken(writer, kEndEntryToken);
    }
}
