#pragma once
#include "../common/abi.h"

struct NetSink; // GUESS: serialization sink

struct CSellBondsCommand {
    void* vtable; // +0x00 GUESS: virtual function table pointer
    unsigned char pad0[0x18]; // +0x08
    volatile int amount; // +0x20 GUESS: bond amount to sell
};

static_assert(__builtin_offsetof(CSellBondsCommand, amount) == 0x20);

extern "C" EU5_ABI void Serializer_BeginField(NetSink* sink); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(NetSink* sink, int token); // GUESS: writes a token or marker
extern "C" EU5_ABI void Serializer_WriteUInt32(NetSink* sink, int value); // GUESS: writes an integer value

extern "C" EU5_ABI void SellBondsCommand_Serialize(CSellBondsCommand* self, NetSink* sink); // GUESS: serializes sell-bonds command amount to sink
