#include "PlaceNavalTransportRequestCommand_Serialize.h"

// Serializes the country identifier, two 16-bit identifiers, and the embedded sub-object at offset 0x28 into the stream.
// Returns the result of the final stream token write.
extern "C" EU5_ABI unsigned long long PlaceNavalTransportRequestCommand_Serialize(CPlaceNavalTransportRequestCommand* self, void* stream) // GUESS: serializes naval transport request command fields
{
    constexpr unsigned int kUnknownToken2CD7 = 0x2CD7u; // GUESS: serializer token
    constexpr unsigned int kUnknownToken528 = 0x528u; // GUESS: serializer token
    constexpr unsigned int kUnknownToken529 = 0x529u; // GUESS: serializer token
    constexpr unsigned int kUnknownToken3E35 = 0x3E35u; // GUESS: serializer token
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    Serializer_BeginField(stream);
    Serializer_WriteToken(stream, kUnknownToken2CD7);
    Serializer_WriteToken(stream, kAssignToken);
    Serializer_WriteUInt32(stream, self->countryId);
    Serializer_WriteToken(stream, kEndEntryToken);

    Serializer_BeginField(stream);
    Serializer_WriteToken(stream, kUnknownToken528);
    Serializer_WriteToken(stream, kAssignToken);
    Serializer_WriteUInt32(stream, self->originId);
    Serializer_WriteToken(stream, kEndEntryToken);

    Serializer_BeginField(stream);
    Serializer_WriteToken(stream, kUnknownToken529);
    Serializer_WriteToken(stream, kAssignToken);
    Serializer_WriteUInt32(stream, self->destinationId);
    Serializer_WriteToken(stream, kEndEntryToken);

    Serializer_BeginField(stream);
    Serializer_WriteToken(stream, kUnknownToken3E35);
    Serializer_WriteToken(stream, kAssignToken);
    Stream_WriteSubObject(stream, reinterpret_cast<char*>(self) + 0x28);
    return Serializer_WriteToken(stream, kEndEntryToken);
}
