#pragma once
#include "../common/abi.h"

struct CCancelNavalTransportRequestCommand
{
    unsigned char pad00[0x20];
    unsigned int countryId;  // +0x20 // GUESS: country identifier, -1 when unset
    unsigned short originId; // +0x24 // GUESS: origin location identifier
    unsigned short destinationId; // +0x26 // GUESS: destination location identifier
};

extern "C" void EU5_ABI Serializer_BeginField(void* archive); // GUESS: starts a new serialized entry
extern "C" unsigned long long EU5_ABI Serializer_WriteToken(void* archive, unsigned int token); // GUESS: writes a token
extern "C" void EU5_ABI Serializer_WriteUInt32(void* archive, unsigned int value); // GUESS: writes a 32-bit value

extern "C" unsigned long long EU5_ABI CancelNavalTransportRequestCommand_Serialize(CCancelNavalTransportRequestCommand* self, void* archive); // GUESS: saves the object
