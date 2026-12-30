#pragma once
#include "../common/abi.h"

struct CDetachLeviesCommand {
    unsigned char padding_00[0x20];
    int targetLevyId; // +0x20 GUESS: target levy identifier
};

extern "C" EU5_ABI void Serializer_BeginField(void* writer, void* writerCopy); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(void* writer, unsigned int token); // GUESS: writes a format or key token
extern "C" EU5_ABI void Serializer_WriteUInt32(void* writer, int value); // GUESS: writes a 32-bit integer value

extern "C" EU5_ABI void DetachLeviesCommand_Serialize(CDetachLeviesCommand* self, void* writer); // GUESS: serializes the target levy ID
