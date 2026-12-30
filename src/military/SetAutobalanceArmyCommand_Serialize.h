#pragma once
#include "../common/abi.h"

struct SerializeStream; // GUESS: command serialization stream

struct CSetAutobalanceArmyCommand {
    char pad00[0x20];
    unsigned char autobalanceFlag; // +0x20 // GUESS: autobalance enabled flag
    char pad21[3];
    unsigned int armyId; // +0x24 // GUESS: army identifier
};

extern "C" EU5_ABI void Serializer_BeginField(SerializeStream* stream); // GUESS: starts a serialized field entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(SerializeStream* stream, unsigned int token); // GUESS: writes a token or delimiter to the stream
extern "C" EU5_ABI void Serializer_WriteFlag(SerializeStream* stream, unsigned int flag); // GUESS: writes a boolean flag value
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializeStream* stream, unsigned int value); // GUESS: writes a 32-bit unsigned integer value

extern "C" EU5_ABI unsigned long long SetAutobalanceArmyCommand_Serialize(CSetAutobalanceArmyCommand* self, SerializeStream* stream); // GUESS: serializes set autobalance army command fields
