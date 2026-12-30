#include "SetGroupLogisticsCommand_Serialize.h"

// Serializes the command flags entry followed by a nested block containing the payload at offset +0x28.
// Tracks and updates the writer's nesting depth before and after delegating payload serialization.
extern "C" EU5_ABI unsigned long long SetGroupLogisticsCommand_Serialize(CSetGroupLogisticsCommand* command, SerializerState* writer) // GUESS: serializes group logistics command
{
    constexpr unsigned int kFlagsKey = 0x3Fu; // GUESS: serializer token
    constexpr unsigned int kPayloadKey = 0x363Fu; // GUESS: serializer token
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kOpenBlockToken = 3u; // GUESS: opens a block
    constexpr unsigned int kCloseBlockToken = 4u; // GUESS: closes a block
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kFlagsKey);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteUInt32(writer, command->flags);
    Serializer_WriteToken(writer, kEndEntryToken);

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kPayloadKey);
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
