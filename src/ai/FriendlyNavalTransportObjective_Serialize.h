#pragma once
#include "../common/abi.h"

struct TransportContext; // GUESS: serialization context

struct CFriendlyNavalTransportObjective {
    unsigned char pad_0x00[0x10];
    unsigned short embarkLocationId; // +0x10 // GUESS: location where the ship loads
    unsigned short disembarkLocationId; // +0x12 // GUESS: location where the ship unloads
    unsigned char pad_0x14[4];
};
static_assert(__builtin_offsetof(CFriendlyNavalTransportObjective, embarkLocationId) == 0x10);
static_assert(__builtin_offsetof(CFriendlyNavalTransportObjective, disembarkLocationId) == 0x12);
static_assert(sizeof(CFriendlyNavalTransportObjective) == 0x18);

extern "C" EU5_ABI unsigned long long Serializer_BeginField(TransportContext* context); // GUESS: begins a serialized entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(TransportContext* context, unsigned int token); // GUESS: writes a token
extern "C" EU5_ABI unsigned long long Serializer_WriteUInt32(TransportContext* context, unsigned int value); // GUESS: writes a 32-bit value
extern "C" EU5_ABI unsigned long long Stream_WriteSubObject(TransportContext* context, CFriendlyNavalTransportObjective* next); // GUESS: serializes trailing objective data

extern "C" EU5_ABI unsigned long long FriendlyNavalTransportObjective_Serialize(CFriendlyNavalTransportObjective* objective, TransportContext* context); // GUESS: saves the object
