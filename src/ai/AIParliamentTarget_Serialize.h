#pragma once
#include "../common/abi.h"

struct CAIParliamentTarget {
    unsigned char pad00[8];
    void* targetValue; // +0x08 // GUESS: target value reference
    unsigned char pad10[8];
    unsigned char hasTargetRef; // +0x18 GUESS: flag indicating target reference is present
    unsigned char pad19[7];
    unsigned char active; // +0x20 // GUESS: active flag, saved when zero
};

extern "C" EU5_ABI void Serializer_BeginField(void* writer, void* context); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(void* writer, unsigned int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteFlag(void* writer, unsigned int value); // GUESS: writes a flag
extern "C" EU5_ABI void Writer_WriteTargetField(void* writer, unsigned int key, void* fieldPtr); // GUESS: writes a keyed field from its address

extern "C" EU5_ABI void AIParliamentTarget_Serialize(CAIParliamentTarget* self, void* writer); // GUESS: saves the object
