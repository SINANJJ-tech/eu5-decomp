#include "SetAutoAcceptTransportRequestsCommand_Serialize.h"

// Serializes the request state identifier when it is not 0xFFFFFFFF, followed by the auto-accept flag byte.
// Returns the result of the final stream token write.
extern "C" EU5_ABI unsigned long long SetAutoAcceptTransportRequestsCommand_Serialize(CSetAutoAcceptTransportRequestsCommand* self, void* stream) // GUESS: serializes auto-accept transport request command fields
{
    constexpr unsigned int kInvalidId = 0xFFFFFFFFu;
    constexpr unsigned int kUnknownToken27F7 = 0x27F7u; // GUESS: serializer token
    constexpr unsigned int kUnknownToken2D1F = 0x2D1Fu; // GUESS: serializer token
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->requestState != kInvalidId) {
        Serializer_BeginField(stream);
        Serializer_WriteToken(stream, kUnknownToken27F7);
        Serializer_WriteToken(stream, kAssignToken);
        unsigned int currentState = self->requestState;
        Serializer_WriteUInt32(stream, currentState);
        Serializer_WriteToken(stream, kEndEntryToken);
    }

    Serializer_BeginField(stream);
    Serializer_WriteToken(stream, kUnknownToken2D1F);
    Serializer_WriteToken(stream, kAssignToken);
    unsigned char acceptValue = self->acceptFlag;
    Serializer_WriteFlag(stream, acceptValue);
    return Serializer_WriteToken(stream, kEndEntryToken);
}
