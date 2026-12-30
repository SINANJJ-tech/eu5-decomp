#pragma once
#include "../common/abi.h"

struct RefillGarrisonContext; // GUESS: serialization writer context

struct CRefillGarrisonCommand {
    char unknown_00[0x20];
    int refillState; // +0x20 GUESS: pending refill state, -1 when none
};

static_assert(__builtin_offsetof(CRefillGarrisonCommand, refillState) == 0x20);

extern "C" EU5_ABI void Serializer_BeginField(RefillGarrisonContext* context); // GUESS: starts a serialized record
extern "C" EU5_ABI void Serializer_WriteToken(RefillGarrisonContext* context, int token); // GUESS: writes a token id to the context
extern "C" EU5_ABI void Serializer_WriteUInt32(RefillGarrisonContext* context, int value); // GUESS: writes an integer field value

extern "C" EU5_ABI void RefillGarrisonCommand_Serialize(
    CRefillGarrisonCommand* self,
    RefillGarrisonContext* context); // GUESS: serializes refill-garrison command state
