#include "SetGroupLogisticsCommand_Serialize.h"

// Saves the group identifier and a block with the logistics data at offset 0x28.
// Tracks the writer's nesting depth before and after the block.
extern "C" EU5_ABI unsigned long long SetGroupLogisticsCommand_Serialize(CSetGroupLogisticsCommand* command, SerializerState* writer) // GUESS: saves the object
{
    constexpr unsigned int kGroupToken = 0x3Fu; // "group" in the game's token table
    constexpr unsigned int kLogisticsToken = 0x363Fu; // "logistics" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kOpenBlockToken = 3u; // GUESS: opens a block
    constexpr unsigned int kCloseBlockToken = 4u; // GUESS: closes a block
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kGroupToken);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, command->groupId);
    Serializer_WriteToken(writer, kEndEntryToken);

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kLogisticsToken);
    Serializer_WriteToken(writer, kAssignToken);

    int depth = writer->depth;
    if (depth >= 0)
    {
        Serializer_WriteToken(writer, kOpenBlockToken);
        Serializer_WriteToken(writer, kEndEntryToken);
        depth = writer->depth;
    }
    writer->depth = depth + 1;

    GroupLogistics_Serialize(writer, static_cast<void*>(reinterpret_cast<char*>(command) + 0x28));
    writer->depth--;
    Serializer_BeginField(writer);

    if (writer->depth >= 0)
    {
        Serializer_WriteToken(writer, kCloseBlockToken);
    }

    return Serializer_WriteToken(writer, kEndEntryToken);
}
