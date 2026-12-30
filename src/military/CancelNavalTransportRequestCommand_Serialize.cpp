#include "CancelNavalTransportRequestCommand_Serialize.h"

// Serializes the command's three identifier fields into the archive as tagged entries in order.
// Returns the result of the final token write.
extern "C" unsigned long long EU5_ABI CancelNavalTransportRequestCommand_Serialize(CCancelNavalTransportRequestCommand* self, void* archive)
{
    constexpr unsigned int kUnknownToken2CD7 = 0x2CD7u; // GUESS: serializer token
    constexpr unsigned int kUnknownToken528 = 0x528u; // GUESS: serializer token
    constexpr unsigned int kUnknownToken529 = 0x529u; // GUESS: serializer token
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    Serializer_BeginField(archive);
    Serializer_WriteToken(archive, kUnknownToken2CD7);
    Serializer_WriteToken(archive, kAssignToken);
    Serializer_WriteUInt32(archive, self->requestId);
    Serializer_WriteToken(archive, kEndEntryToken);

    Serializer_BeginField(archive);
    Serializer_WriteToken(archive, kUnknownToken528);
    Serializer_WriteToken(archive, kAssignToken);
    Serializer_WriteUInt32(archive, self->sourceId);
    Serializer_WriteToken(archive, kEndEntryToken);

    Serializer_BeginField(archive);
    Serializer_WriteToken(archive, kUnknownToken529);
    Serializer_WriteToken(archive, kAssignToken);
    Serializer_WriteUInt32(archive, self->targetId);
    return Serializer_WriteToken(archive, kEndEntryToken);
}
