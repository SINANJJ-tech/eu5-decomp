#include "TickTask_AIDiplomacyMonthlyTasksRunDaily_Serialize.h"

// Serializes the daily task count when it is non-zero.
// Returns immediately when the count is zero.
extern "C" EU5_ABI void TickTask_AIDiplomacyMonthlyTasksRunDaily_Serialize(CTickTask_AIDiplomacyMonthlyTasksRunDaily* self, SerializerWriter* writer)
{
    constexpr int kUnknownDailyTaskCountToken = 0x2C8F; // GUESS: serializer token
    constexpr int kAssignToken = 1; // GUESS: stands between a key and its value
    constexpr int kEndEntryToken = 0x10; // GUESS: ends an entry

    if (self->dailyTaskCount == 0) {
        return;
    }

    Serializer_BeginField(writer);
    Serializer_WriteToken(writer, kUnknownDailyTaskCountToken);
    Serializer_WriteToken(writer, kAssignToken);

    int count = self->dailyTaskCount;
    Serializer_WriteCount(writer, count);

    return Serializer_WriteToken(writer, kEndEntryToken);
}
