#pragma once
#include "../common/abi.h"

struct CommandWriter; // GUESS: opaque serializer context

struct CCancelTradeCommand
{
    unsigned char padding0[0x20];
    int countryId;  // +0x20 // GUESS: country identifier, -1 when unset
    int tradeId; // +0x24 // GUESS: trade identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(CommandWriter* writer); // GUESS: begins a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(CommandWriter* writer, int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(CommandWriter* writer, int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void CancelTradeCommand_Serialize(CCancelTradeCommand* command, CommandWriter* writer); // GUESS: saves the object
