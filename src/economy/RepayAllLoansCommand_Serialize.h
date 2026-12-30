#pragma once
#include "../common/abi.h"

struct GameContext; // GUESS: opaque serialization context

struct CRepayAllLoansCommand {
    void* vtable;               // +0x00 // GUESS: virtual function table pointer
    unsigned char pad08[0x18];  // +0x08
    int countryId;              // +0x20 // GUESS: target country identifier
};

extern "C" EU5_ABI void Serializer_BeginField(GameContext* context); // GUESS: begins a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(GameContext* context, unsigned int token); // GUESS: writes a serialization token
extern "C" EU5_ABI void Serializer_WriteUInt32(GameContext* context, int value); // GUESS: writes a 32-bit signed integer

extern "C" EU5_ABI void RepayAllLoansCommand_Serialize(CRepayAllLoansCommand* self, GameContext* context); // GUESS: serializes the repay all loans command
