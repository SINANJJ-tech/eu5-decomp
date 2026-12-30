#pragma once
#include "../common/abi.h"

struct CSetGroupLogisticsCommand
{
    unsigned char padding0[0x20];
    unsigned int groupId; // +0x20 // GUESS: group identifier
    unsigned char padding1[4];
};

struct SerializerState // GUESS: serializer context with block depth
{
    unsigned char padding0[0x18];
    int depth; // +0x18 // GUESS: current block nesting depth
};

extern "C" EU5_ABI void Serializer_BeginField(SerializerState* writer); // GUESS: begins a serialized entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(SerializerState* writer, unsigned int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializerState* writer, unsigned int value); // GUESS: writes a 32-bit value
extern "C" EU5_ABI void GroupLogistics_Serialize(SerializerState* writer, void* payload); // GUESS: serializes nested logistics payload

extern "C" EU5_ABI unsigned long long SetGroupLogisticsCommand_Serialize(CSetGroupLogisticsCommand* command, SerializerState* writer); // GUESS: saves the object
