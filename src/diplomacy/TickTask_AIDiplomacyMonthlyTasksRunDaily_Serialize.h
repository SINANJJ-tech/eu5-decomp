#pragma once
#include "../common/abi.h"

struct SerializerWriter; // GUESS: opaque serialization writer context

struct CTickTask_AIDiplomacyMonthlyTasksRunDaily {
    char padding_00[0x58];
    int last; // +0x58 // GUESS: value saved as "last", nothing is saved when zero
};

extern "C" EU5_ABI void Serializer_BeginField(SerializerWriter* writer); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializerWriter* writer, int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteCount(SerializerWriter* writer, int value); // GUESS: writes a signed number

extern "C" EU5_ABI void TickTask_AIDiplomacyMonthlyTasksRunDaily_Serialize(CTickTask_AIDiplomacyMonthlyTasksRunDaily* self, SerializerWriter* writer); // GUESS: saves the object
