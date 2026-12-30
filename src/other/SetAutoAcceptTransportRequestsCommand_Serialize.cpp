#include "SetAutoAcceptTransportRequestsCommand_Serialize.h"

// Saves the unit identifier unless it is 0xFFFFFFFF, and the new setting.
// Returns the result of the last token write.
extern "C" EU5_ABI unsigned long long SetAutoAcceptTransportRequestsCommand_Serialize(CSetAutoAcceptTransportRequestsCommand* self, void* stream) // GUESS: saves the object
{
    constexpr unsigned int kInvalidId = 0xFFFFFFFFu; // GUESS: marks an unset identifier
    constexpr unsigned int kUnitToken = 0x27F7u; // "unit" in the game's token table
    constexpr unsigned int kEnableToken = 0x2D1Fu; // "enable" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    if (self->unitId != kInvalidId) {
        Serializer_BeginField(stream);
        Serializer_WriteToken(stream, kUnitToken);
        Serializer_WriteToken(stream, kAssignToken);
        unsigned int unitId = self->unitId;
        Serializer_WriteUInt32(stream, unitId);
        Serializer_WriteToken(stream, kEndEntryToken);
    }

    Serializer_BeginField(stream);
    Serializer_WriteToken(stream, kEnableToken);
    Serializer_WriteToken(stream, kAssignToken);
    unsigned char enableValue = self->enable;
    Serializer_WriteFlag(stream, enableValue);
    return Serializer_WriteToken(stream, kEndEntryToken);
}
