#include "ReorderTradeOrderCommand_Serialize.h"

// Writes the two unsigned integer fields unconditionally, then writes the first byte flag if it is 0 and the second byte flag if it is 1.
// Returns the result of the last end-entry token write.
extern "C" EU5_ABI unsigned long long ReorderTradeOrderCommand_Serialize(CReorderTradeOrderCommand* command, void* writer) // GUESS: serializes reorder trade order command
{
    constexpr unsigned int kUnknownToken2CD7 = 0x2CD7u; // GUESS: serializer token
    constexpr unsigned int kTargetIndexKey = 0x4007u; // GUESS: serializer token
    constexpr unsigned int kFlagZeroKey = 0x3DEEu; // GUESS: serializer token
    constexpr unsigned int kFlagOneKey = 0x3FFDu; // GUESS: serializer token
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    unsigned long long result;

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kUnknownToken2CD7);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, command->tradeId);
    Serializer_WriteToken(writer, kEndEntryToken);

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kTargetIndexKey);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, command->targetIndex);
    result = Serializer_WriteToken(writer, kEndEntryToken);

    if (command->flagZero == 0)
    {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kFlagZeroKey);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteFlag(writer, command->flagZero);
        result = Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (command->flagOne == 1)
    {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kFlagOneKey);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteFlag(writer, command->flagOne);
        return Serializer_WriteToken(writer, kEndEntryToken);
    }
    else
    {
        return result;
    }
}
