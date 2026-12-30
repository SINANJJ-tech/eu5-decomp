#include "DiscoverCountryCapitalCommand_Serialize.h"

// Serializes the country ID when it is not -1, followed by the capital ID when it is not -1.
extern "C" EU5_ABI void DiscoverCountryCapitalCommand_Serialize(CDiscoverCountryCapitalCommand* self, SerializerWriter* writer)
{
    constexpr int kInvalidId = -1;
    constexpr unsigned int kUnknownCountryIdToken = 0x28AAu; // GUESS: serializer token
    constexpr unsigned int kUnknownToken28AB = 0x28ABu; // GUESS: serializer token
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->countryId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnknownCountryIdToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->countryId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (self->capitalId != kInvalidId) {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnknownToken28AB);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, self->capitalId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }
}
