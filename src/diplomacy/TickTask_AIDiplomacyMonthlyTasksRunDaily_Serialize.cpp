#include "TickTask_AIDiplomacyMonthlyTasksRunDaily_Serialize.h"

// Saves the value of last unless it is zero.
extern "C" EU5_ABI void TickTask_AIDiplomacyMonthlyTasksRunDaily_Serialize(CTickTask_AIDiplomacyMonthlyTasksRunDaily* self, SerializerWriter* writer)
{
    constexpr int kLastToken = 0x2C8F; // "last" in the game's token table
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->last == 0) {
        return;
    }

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kLastToken);
    Serializer_WriteToken(writer, kAssignToken);

    int count = self->last;
    Serializer_WriteCount(writer, count);

    return Serializer_WriteToken(writer, kEndEntryToken);
}
