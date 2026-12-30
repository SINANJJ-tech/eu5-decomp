#pragma once
#include "../common/abi.h"

struct CReorderTradeOrderCommand
{
    unsigned char padding0[0x20];
    unsigned int countryId;     // +0x20 // GUESS: country identifier, -1 when unset
    unsigned int tradeOrderRef; // +0x24 // GUESS: reference to a trade order
    unsigned char moveUp;   // +0x28 // GUESS: move the order up, saved when zero
    unsigned char toExtreme;    // +0x29 // GUESS: move the order to the very end, saved when one
};

extern "C" EU5_ABI unsigned long long Serializer_BeginField(void* writer); // GUESS: begins a serialized entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(void* writer, unsigned int token); // GUESS: writes a token
extern "C" EU5_ABI unsigned long long Serializer_WriteUInt32(void* writer, unsigned int value); // GUESS: writes a 32-bit value
extern "C" EU5_ABI unsigned long long Serializer_WriteFlag(void* writer, unsigned int value); // GUESS: writes a flag

extern "C" EU5_ABI unsigned long long ReorderTradeOrderCommand_Serialize(CReorderTradeOrderCommand* command, void* writer); // GUESS: saves the object
