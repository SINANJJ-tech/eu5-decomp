#pragma once
#include "../common/abi.h"

struct PatrolSeasPayload { // GUESS: inline payload data for patrol objective
    char bytes[20]; // +0x00 GUESS: raw payload bytes
};

struct CPatrolTheSeasObjective {
    char pad0[0x10]; // +0x00
    PatrolSeasPayload payload; // +0x10 GUESS: objective payload data
    int hasPayload; // +0x24 GUESS: non-zero when payload is present
};

static_assert(__builtin_offsetof(CPatrolTheSeasObjective, payload) == 0x10);
static_assert(__builtin_offsetof(CPatrolTheSeasObjective, hasPayload) == 0x24);
static_assert(sizeof(CPatrolTheSeasObjective) == 0x28);

extern "C" EU5_ABI void Serializer_BeginField(void* context); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(void* context, unsigned int token); // GUESS: writes a token or marker
extern "C" EU5_ABI void SerializerWriter_WriteInnerData(void* context, PatrolSeasPayload* data); // GUESS: writes patrol objective payload

extern "C" EU5_ABI void PatrolTheSeasObjective_Serialize(CPatrolTheSeasObjective* self, void* context); // GUESS: serializes patrol-the-seas objective payload
