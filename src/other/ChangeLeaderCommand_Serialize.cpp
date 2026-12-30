#include "ChangeLeaderCommand_Serialize.h"

// Saves the leader identifier and then the unit identifier, each only if it is not -1.
extern "C" EU5_ABI void ChangeLeaderCommand_Serialize(CChangeLeaderCommand* self, SerializerWriter* writer)
{
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr int kLeaderToken = 0x284C; // "leader" in the game's token table
    constexpr int kUnitToken = 0x27F7; // "unit" in the game's token table
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->leaderId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kLeaderToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->leaderId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->unitId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnitToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->unitId);
        return Serializer_WriteToken(writer, kEndEntryToken);
    }
}
