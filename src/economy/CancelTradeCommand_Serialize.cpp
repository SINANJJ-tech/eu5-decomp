#include "CancelTradeCommand_Serialize.h"

// Writes each of the two trade identifier fields to the writer if its value is not -1.
// Each present field is emitted as a key-value entry followed by an end token.
extern "C" EU5_ABI void CancelTradeCommand_Serialize(CCancelTradeCommand* command, CommandWriter* writer) // GUESS: serializes cancel trade command fields
{
    constexpr int kInvalidId = -1;
    constexpr int kUnknownToken2CD7 = 0x2CD7; // GUESS: serializer token
    constexpr int kSecondTradeKey = 0x2E93; // GUESS: serializer token
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (command->firstTradeId != kInvalidId)
    {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kUnknownToken2CD7);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, command->firstTradeId);
        Serializer_WriteToken(writer, kEndEntryToken);
    }

    if (command->secondTradeId != kInvalidId)
    {
        Serializer_BeginField(writer);
        Serializer_WriteToken(writer, kSecondTradeKey);
        Serializer_WriteToken(writer, kAssignToken);
        Serializer_WriteUInt32(writer, command->secondTradeId);
        return Serializer_WriteToken(writer, kEndEntryToken);
    }
}
