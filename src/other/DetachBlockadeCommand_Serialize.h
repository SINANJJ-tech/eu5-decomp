#pragma once
#include "../common/abi.h"

struct GameContext; // GUESS: command serialization context

struct CDetachBlockadeCommand {
    void* vtable; // +0x00 // GUESS: virtual function table pointer
    unsigned char padding_08[0x18];
    int provinceId; // +0x20 // GUESS: target province identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(GameContext* context); // GUESS: begins a record
extern "C" EU5_ABI void Serializer_WriteToken(GameContext* context, int value); // GUESS: writes an integer token or value
extern "C" EU5_ABI void Serializer_WriteUInt32(GameContext* context, int provinceId); // GUESS: writes the province identifier

extern "C" EU5_ABI void DetachBlockadeCommand_Serialize(CDetachBlockadeCommand* self, GameContext* context); // GUESS: writes command data into the context
