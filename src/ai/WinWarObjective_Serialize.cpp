#include "WinWarObjective_Serialize.h"

// Saves the war identifier unless it is -1.
extern "C" EU5_ABI void WinWarObjective_Serialize(CWinWarObjective* self, void* writer) { // GUESS: saves the object
    constexpr int kInvalidId = -1; // GUESS: marks an unset identifier
    constexpr int kWarToken = 0x2B3F; // "war" in the game's token table
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->warId == kInvalidId) {
        return;
    }

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kWarToken);
    Serializer_WriteToken(writer, kAssignToken);
    int value = self->warId;
    Serializer_WriteUInt32(writer, value);
    Serializer_WriteToken(writer, kEndEntryToken);
}
