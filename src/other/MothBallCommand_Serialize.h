#pragma once
#include "../common/abi.h"

struct MothBallContext; // GUESS: command serialization context

struct CMothBallCommand {
    unsigned char padding_00[0x20];
    int itemRef; // +0x20 // GUESS: target item reference, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(MothBallContext* context); // GUESS: begins a record
extern "C" EU5_ABI void Serializer_WriteToken(MothBallContext* context, int value); // GUESS: writes an integer token or value
extern "C" EU5_ABI void Serializer_WriteUInt32(MothBallContext* context, int itemRef); // GUESS: writes the item reference

extern "C" EU5_ABI void MothBallCommand_Serialize(CMothBallCommand* self, MothBallContext* context); // GUESS: writes command data into the context
