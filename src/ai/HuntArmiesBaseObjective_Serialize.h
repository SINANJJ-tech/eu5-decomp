#pragma once
#include "../common/abi.h"

struct CHuntArmiesBaseObjective {
    char padding_00[0x10];
    char innerData[0x14]; // +0x10 GUESS: nested objective data block
    int innerDataCount; // +0x24 GUESS: non-zero when innerData should be serialized
    char padding_28[0x8];
    int targetId; // +0x30 GUESS: objective target identifier
};

extern "C" EU5_ABI void Serializer_BeginField(void* writer); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(void* writer, int token); // GUESS: writes a format or key token
extern "C" EU5_ABI void Serializer_WriteUInt32(void* writer, int value); // GUESS: writes a 32-bit integer value
extern "C" EU5_ABI void SerializerWriter_WriteInnerData(void* writer, void* data); // GUESS: writes nested objective data

extern "C" EU5_ABI void HuntArmiesBaseObjective_Serialize(CHuntArmiesBaseObjective* self, void* writer); // GUESS: serializes hunt-armies objective fields
