#include "ReorderTradeOrderCommand_Serialize.h"

// Saves the country identifier and the trade order. Saves moveUp when it is 0 and toExtreme when it is 1.
// Returns the result of the last token write.
extern "C" EU5_ABI unsigned long long ReorderTradeOrderCommand_Serialize(CReorderTradeOrderCommand* command, void* writer) // GUESS: saves the object
{
    constexpr unsigned int kCountryToken = 0x2CD7u; // "country" in the game's token table
    constexpr unsigned int kTradeOrderRefToken = 0x4007u; // "trade_order_ref" in the game's token table
    constexpr unsigned int kTradeOrderMoveUpToken = 0x3DEEu; // "trade_order_move_up" in the game's token table
    constexpr unsigned int kTradeOrderToExtremeToken = 0x3FFDu; // "trade_order_to_extreme" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    unsigned long long result;

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kCountryToken);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, command->countryId);
    Serializer_WriteToken(writer, kEndEntryToken);

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kTradeOrderRefToken);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, command->tradeOrderRef);
    result = Serializer_WriteToken(writer, kEndEntryToken);

    if (command->moveUp == 0)
    {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kTradeOrderMoveUpToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteFlag(writer, command->moveUp);
        result = Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (command->toExtreme == 1)
    {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kTradeOrderToExtremeToken);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteFlag(writer, command->toExtreme);
        return Serializer_WriteToken(writer, kEndEntryToken);
    }
    else
    {
        return result;
    }
}
