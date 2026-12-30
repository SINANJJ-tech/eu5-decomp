#pragma once
#include "../common/abi.h"

struct CWinWarObjective {
    char pad_00[0x30];
    int unknown_30; // +0x30
};

static_assert(__builtin_offsetof(CWinWarObjective, unknown_30) == 0x30);

extern "C" EU5_ABI void Serializer_BeginField(void* writer); // GUESS: starts a serialized record
extern "C" EU5_ABI void Serializer_WriteToken(void* writer, int token); // GUESS: writes a token id to the writer
extern "C" EU5_ABI void Serializer_WriteUInt32(void* writer, int value); // GUESS: writes an integer field value

extern "C" EU5_ABI void WinWarObjective_Serialize(CWinWarObjective* self, void* writer); // GUESS: serializes win-war objective field
