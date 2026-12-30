#pragma once
#include "../common/abi.h"

struct CAIParliamentTarget {
    unsigned char pad00[8];
    void* targetRef; // +0x08 GUESS: parliament target reference
    unsigned char pad10[8];
    unsigned char hasTargetRef; // +0x18 GUESS: flag indicating target reference is present
    unsigned char pad19[7];
    unsigned char stateFlag; // +0x20 GUESS: boolean state flag serialized when zero
};

extern "C" EU5_ABI void Serializer_BeginField(void* writer, void* context); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(void* writer, unsigned int token); // GUESS: writes a format token or key identifier
extern "C" EU5_ABI void Serializer_WriteFlag(void* writer, unsigned int value); // GUESS: writes a byte-sized unsigned value
extern "C" EU5_ABI void Writer_WriteTargetField(void* writer, unsigned int key, void* fieldPtr); // GUESS: writes a keyed field from its address

extern "C" EU5_ABI void AIParliamentTarget_Serialize(CAIParliamentTarget* self, void* writer); // GUESS: serializes parliament target state and reference
