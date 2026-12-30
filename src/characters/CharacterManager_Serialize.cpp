#include "CharacterManager_Serialize.h"

// Writes a tagged entry containing a global unsigned 32-bit value to the writer.
// Starts a second tagged entry, invokes the second virtual method on the embedded sink sub-object at +0x08, and returns the result of writing the closing tag.
extern "C" EU5_ABI unsigned long long CharacterManager_Serialize(CCharacterManager* manager, void* writer) { // GUESS: serializes global value and embedded sink state
    constexpr unsigned int kPortraitsVersionToken = 0x271Au; // "portraits_version" in the game's token table
    constexpr unsigned int kDatabaseToken = 0x5ABu; // "database" in the game's token table
    constexpr unsigned int kAssignToken = 1u; // GUESS: stands between a key and its value
    constexpr unsigned int kEndEntryToken = 0x10u; // GUESS: ends an entry

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kPortraitsVersionToken);
    Serializer_WriteToken(writer, kAssignToken);
    Serializer_WriteCount(writer, gCharacterManagerGlobalValue);
    Serializer_WriteToken(writer, kEndEntryToken);

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kDatabaseToken);
    Serializer_WriteToken(writer, kAssignToken);

    manager->sink.vtable->writeState(&manager->sink, writer);

    return Serializer_WriteToken(writer, kEndEntryToken);
}
