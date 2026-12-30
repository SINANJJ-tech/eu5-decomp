#pragma once
#include "../common/abi.h"

struct NetSink; // GUESS: serialization sink

struct CSellBondsCommand {
    void* vtable; // +0x00 GUESS: virtual function table pointer
    unsigned char pad0[0x18]; // +0x08
    volatile int countryId; // +0x20 // GUESS: country identifier, -1 when unset
};

static_assert(__builtin_offsetof(CSellBondsCommand, countryId) == 0x20);

extern "C" EU5_ABI void Serializer_BeginField(NetSink* sink); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(NetSink* sink, int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(NetSink* sink, int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void SellBondsCommand_Serialize(CSellBondsCommand* self, NetSink* sink); // GUESS: saves the object
