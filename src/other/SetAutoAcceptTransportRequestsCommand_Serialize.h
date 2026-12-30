#pragma once
#include "../common/abi.h"

struct CSetAutoAcceptTransportRequestsCommand {
    unsigned char pad00[0x20];
    unsigned int unitId; // +0x20 // GUESS: unit identifier, -1 when unset
    unsigned char enable; // +0x24 // GUESS: new setting
};

static_assert(__builtin_offsetof(CSetAutoAcceptTransportRequestsCommand, unitId) == 0x20, "unitId offset");
static_assert(__builtin_offsetof(CSetAutoAcceptTransportRequestsCommand, enable) == 0x24, "enable offset");

extern "C" EU5_ABI unsigned long long Serializer_BeginField(void* stream); // GUESS: starts a serialized field entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(void* stream, unsigned int value); // GUESS: writes a token
extern "C" EU5_ABI unsigned long long Serializer_WriteUInt32(void* stream, unsigned int value); // GUESS: writes a 32-bit value
extern "C" EU5_ABI unsigned long long Serializer_WriteFlag(void* stream, unsigned int value); // GUESS: writes a flag

extern "C" EU5_ABI unsigned long long SetAutoAcceptTransportRequestsCommand_Serialize(CSetAutoAcceptTransportRequestsCommand* self, void* stream); // GUESS: saves the object
