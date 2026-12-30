#pragma once
#include "../common/abi.h"

struct SerializerWriter; // GUESS: opaque serialization writer context

struct CTickTask_AIDiplomacyMonthlyTasksRunDaily {
    char padding_00[0x58];
    int dailyTaskCount; // +0x58 GUESS: daily task count, zero skips serialization
};

extern "C" EU5_ABI void Serializer_BeginField(SerializerWriter* writer); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializerWriter* writer, int token); // GUESS: writes a format or key token
extern "C" EU5_ABI void Serializer_WriteCount(SerializerWriter* writer, int value); // GUESS: writes a 32-bit integer value

extern "C" EU5_ABI void TickTask_AIDiplomacyMonthlyTasksRunDaily_Serialize(CTickTask_AIDiplomacyMonthlyTasksRunDaily* self, SerializerWriter* writer); // GUESS: serializes the daily task count
