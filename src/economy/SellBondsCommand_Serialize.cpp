#include "SellBondsCommand_Serialize.h"

// Saves the country identifier unless it is -1. The value is read again after the tokens are written.
extern "C" EU5_ABI void SellBondsCommand_Serialize(CSellBondsCommand* self, NetSink* sink) // GUESS: saves the object
{
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr int kCountryToken = 0x2CD7; // "country" in the game's token table
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->countryId == kInvalidId) {
        return;
    }

    Serializer_BeginField(sink);
    Serializer_WriteToken(sink, kCountryToken);
    Serializer_WriteToken(sink, kAssignToken);
    Serializer_WriteUInt32(sink, self->countryId);
    return Serializer_WriteToken(sink, kEndEntryToken);
}
