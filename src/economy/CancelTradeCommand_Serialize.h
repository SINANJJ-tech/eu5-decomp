#pragma once
#include "../common/abi.h"

struct CommandWriter; // GUESS: opaque serializer context

struct CCancelTradeCommand
{
    unsigned char padding0[0x20];
    int firstTradeId;  // +0x20 // GUESS: first trade identifier
    int secondTradeId; // +0x24 // GUESS: second trade identifier
};

extern "C" EU5_ABI void Serializer_BeginField(CommandWriter* writer); // GUESS: begins a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(CommandWriter* writer, int token); // GUESS: writes a token or key
extern "C" EU5_ABI void Serializer_WriteUInt32(CommandWriter* writer, int value); // GUESS: writes a signed 32-bit integer

extern "C" EU5_ABI void CancelTradeCommand_Serialize(CCancelTradeCommand* command, CommandWriter* writer); // GUESS: serializes cancel trade command fields
