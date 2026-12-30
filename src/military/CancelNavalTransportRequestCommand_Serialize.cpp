#include "CancelNavalTransportRequestCommand_Serialize.h"

// Saves the country, the origin and the destination.
// Returns the result of the last token write.
extern "C" unsigned long long EU5_ABI CancelNavalTransportRequestCommand_Serialize(CCancelNavalTransportRequestCommand* self, void* archive)
{
    constexpr unsigned int kCountryToken = 0x2CD7u; // "country" in the game's token table
    constexpr unsigned int kFromToken = 0x528u; // "from" in the game's token table
    constexpr unsigned int kToToken = 0x529u; // "to" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    Serializer_BeginField(archive);
    Serializer_WriteToken(archive, kCountryToken);
    Serializer_WriteToken(archive, kAssignToken);
    Serializer_WriteUInt32(archive, self->countryId);
    Serializer_WriteToken(archive, kEndEntryToken);

    Serializer_BeginField(archive);
    Serializer_WriteToken(archive, kFromToken);
    Serializer_WriteToken(archive, kAssignToken);
    Serializer_WriteUInt32(archive, self->originId);
    Serializer_WriteToken(archive, kEndEntryToken);

    Serializer_BeginField(archive);
    Serializer_WriteToken(archive, kToToken);
    Serializer_WriteToken(archive, kAssignToken);
    Serializer_WriteUInt32(archive, self->destinationId);
    return Serializer_WriteToken(archive, kEndEntryToken);
}
