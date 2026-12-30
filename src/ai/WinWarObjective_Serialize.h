#pragma once
#include "../common/abi.h"

struct CWinWarObjective {
    char pad_00[0x30];
    int warId; // +0x30 // GUESS: war identifier, -1 when unset
};

static_assert(__builtin_offsetof(CWinWarObjective, warId) == 0x30);

extern "C" EU5_ABI void Serializer_BeginField(void* writer); // GUESS: starts a serialized record
extern "C" EU5_ABI void Serializer_WriteToken(void* writer, int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(void* writer, int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void WinWarObjective_Serialize(CWinWarObjective* self, void* writer); // GUESS: saves the object
