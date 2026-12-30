#pragma once
#include "../common/abi.h"

struct RefillGarrisonContext; // GUESS: serialization writer context

struct CRefillGarrisonCommand {
    char unknown_00[0x20];
    int unitId; // +0x20 // GUESS: unit identifier, -1 when unset
};

static_assert(__builtin_offsetof(CRefillGarrisonCommand, unitId) == 0x20);

extern "C" EU5_ABI void Serializer_BeginField(RefillGarrisonContext* context); // GUESS: starts a serialized record
extern "C" EU5_ABI void Serializer_WriteToken(RefillGarrisonContext* context, int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(RefillGarrisonContext* context, int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void RefillGarrisonCommand_Serialize(
    CRefillGarrisonCommand* self,
    RefillGarrisonContext* context); // GUESS: saves the object
