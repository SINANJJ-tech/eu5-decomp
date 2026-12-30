#pragma once
#include "../common/abi.h"

struct CCancelNavalTransportRequestCommand
{
    unsigned char pad00[0x20];
    unsigned int requestId;  // +0x20 // GUESS: 32-bit transport request identifier
    unsigned short sourceId; // +0x24 // GUESS: first 16-bit identifier field
    unsigned short targetId; // +0x26 // GUESS: second 16-bit identifier field
};

extern "C" void EU5_ABI Serializer_BeginField(void* archive); // GUESS: starts a new serialized entry
extern "C" unsigned long long EU5_ABI Serializer_WriteToken(void* archive, unsigned int token); // GUESS: writes a structural or field tag token
extern "C" void EU5_ABI Serializer_WriteUInt32(void* archive, unsigned int value); // GUESS: writes an unsigned 32-bit value

extern "C" unsigned long long EU5_ABI CancelNavalTransportRequestCommand_Serialize(CCancelNavalTransportRequestCommand* self, void* archive); // GUESS: serializes command fields into an archive
