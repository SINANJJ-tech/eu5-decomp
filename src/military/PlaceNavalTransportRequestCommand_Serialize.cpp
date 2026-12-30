#include "PlaceNavalTransportRequestCommand_Serialize.h"

// Serializes the country identifier, two 16-bit identifiers, and the embedded sub-object at offset 0x28 into the stream.
// Returns the result of the final stream token write.
extern "C" EU5_ABI unsigned long long PlaceNavalTransportRequestCommand_Serialize(CPlaceNavalTransportRequestCommand* self, void* stream) // GUESS: serializes naval transport request command fields
{
    constexpr unsigned int kCountryToken = 0x2CD7u; // "country" in the game's token table
    constexpr unsigned int kFromToken = 0x528u; // "from" in the game's token table
    constexpr unsigned int kToToken = 0x529u; // "to" in the game's token table
    constexpr unsigned int kMaxTransportCostToken = 0x3E35u; // "max_transport_cost" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    Serializer_BeginField(stream);
    Serializer_WriteToken(stream, kCountryToken);
    Serializer_WriteToken(stream, kAssignToken);
    Serializer_WriteUInt32(stream, self->countryId);
    Serializer_WriteToken(stream, kEndEntryToken);

    Serializer_BeginField(stream);
    Serializer_WriteToken(stream, kFromToken);
    Serializer_WriteToken(stream, kAssignToken);
    Serializer_WriteUInt32(stream, self->originId);
    Serializer_WriteToken(stream, kEndEntryToken);

    Serializer_BeginField(stream);
    Serializer_WriteToken(stream, kToToken);
    Serializer_WriteToken(stream, kAssignToken);
    Serializer_WriteUInt32(stream, self->destinationId);
    Serializer_WriteToken(stream, kEndEntryToken);

    Serializer_BeginField(stream);
    Serializer_WriteToken(stream, kMaxTransportCostToken);
    Serializer_WriteToken(stream, kAssignToken);
    Stream_WriteSubObject(stream, reinterpret_cast<char*>(self) + 0x28);
    return Serializer_WriteToken(stream, kEndEntryToken);
}
