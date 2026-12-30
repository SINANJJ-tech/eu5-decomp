#pragma once
#include "../common/abi.h"

struct SerializeStream; // GUESS: command serialization stream

struct CSetAutobalanceArmyCommand {
    char pad00[0x20];
    unsigned char value; // +0x20 // GUESS: new setting
    char pad21[3];
    unsigned int unitId; // +0x24 // GUESS: unit identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(SerializeStream* stream); // GUESS: starts a serialized field entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(SerializeStream* stream, unsigned int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteFlag(SerializeStream* stream, unsigned int flag); // GUESS: writes a flag
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializeStream* stream, unsigned int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI unsigned long long SetAutobalanceArmyCommand_Serialize(CSetAutobalanceArmyCommand* self, SerializeStream* stream); // GUESS: saves the object
