#include "CancelTradeCommand_Serialize.h"

// Saves the country identifier and the trade identifier, each only if it is not -1.
extern "C" EU5_ABI void CancelTradeCommand_Serialize(CCancelTradeCommand* command, CommandWriter* writer) // GUESS: saves the object
{
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr int kCountryToken = 0x2CD7; // "country" in the game's token table
    constexpr int kTradeToken = 0x2E93; // "trade" in the game's token table
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (command->countryId != kInvalidId)
    {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kCountryToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, command->countryId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (command->tradeId != kInvalidId)
    {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kTradeToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, command->tradeId);
        return Serializer_WriteToken(writer, kEndEntryToken);
    }
}
