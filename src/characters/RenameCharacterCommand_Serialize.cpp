#include "RenameCharacterCommand_Serialize.h"

// Saves the character identifier, the new name and the key flag.
// The name comes from inline or heap storage, depending on the high bit of its flags byte.
// Returns the result of the last token write.
extern "C" EU5_ABI unsigned long long RenameCharacterCommand_Serialize(CRenameCharacterCommand* command, SerializerContext* context)
{
    constexpr unsigned int kCharacterToken = 0x6ECu; // "character" in the game's token table
    constexpr unsigned int kNameToken = 0x1Bu; // "name" in the game's token table
    constexpr unsigned int kKeyToken = 0xDCu; // "key" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry
    constexpr unsigned int kSmallStringHeapFlag = 0x80u;
    constexpr unsigned int kSmallStringInlineLengthMask = 0x0Fu;

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kCharacterToken);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteUInt32(context, command->characterId);
    Serializer_WriteToken(context, kEndEntryToken);

    const unsigned int flags = command->nameFlags;
    SerializedTextRef text;

    if ((flags & kSmallStringHeapFlag) != 0u) {
        text.data = command->nameData;
        text.length = command->nameLength;
    } else {
        text.data = &command->nameData;
        text.length = flags & kSmallStringInlineLengthMask;
    }
    text.tag = 0;

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kNameToken);
    Serializer_WriteToken(context, kAssignToken);
    Writer_WriteString(context, &text, 0u);
    Serializer_WriteToken(context, kEndEntryToken);

    Serializer_BeginField(context);
    Serializer_WriteToken(context, kKeyToken);
    Serializer_WriteToken(context, kAssignToken);
    Serializer_WriteFlag(context, command->key);
    return Serializer_WriteToken(context, kEndEntryToken);
}
