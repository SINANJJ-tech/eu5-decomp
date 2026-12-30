#pragma once
#include "../common/abi.h"

struct MothBallContext; // GUESS: command serialization context

struct CMothBallCommand {
    unsigned char padding_00[0x20];
    int unitId; // +0x20 // GUESS: unit identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(MothBallContext* context); // GUESS: begins a record
extern "C" EU5_ABI void Serializer_WriteToken(MothBallContext* context, int value); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(MothBallContext* context, int unitId); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void MothBallCommand_Serialize(CMothBallCommand* self, MothBallContext* context); // GUESS: saves the object
