#include "DiscoverCountryCapitalCommand_Serialize.h"

// Saves the actor identifier and the recipient identifier, each only if it is not -1.
extern "C" EU5_ABI void DiscoverCountryCapitalCommand_Serialize(CDiscoverCountryCapitalCommand* self, SerializerWriter* writer)
{
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr unsigned int kActorToken = 0x28AAu; // "actor" in the game's token table
    constexpr unsigned int kRecipientToken = 0x28ABu; // "recipient" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->actorId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kActorToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->actorId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->recipientId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kRecipientToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->recipientId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }
}
