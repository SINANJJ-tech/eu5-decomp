#pragma once
#include "../common/abi.h"

struct CReorderTradeOrderCommand
{
    unsigned char padding0[0x20];
    unsigned int tradeId;     // +0x20 // GUESS: trade identifier
    unsigned int targetIndex; // +0x24 // GUESS: new order index
    unsigned char flagZero;   // +0x28 // GUESS: boolean flag written when zero
    unsigned char flagOne;    // +0x29 // GUESS: boolean flag written when one
};

extern "C" EU5_ABI unsigned long long Serializer_BeginField(void* writer); // GUESS: begins a serialized entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(void* writer, unsigned int token); // GUESS: writes a token or key
extern "C" EU5_ABI unsigned long long Serializer_WriteUInt32(void* writer, unsigned int value); // GUESS: writes an unsigned 32-bit integer
extern "C" EU5_ABI unsigned long long Serializer_WriteFlag(void* writer, unsigned int value); // GUESS: writes a boolean flag value

extern "C" EU5_ABI unsigned long long ReorderTradeOrderCommand_Serialize(CReorderTradeOrderCommand* command, void* writer); // GUESS: serializes reorder trade order command
