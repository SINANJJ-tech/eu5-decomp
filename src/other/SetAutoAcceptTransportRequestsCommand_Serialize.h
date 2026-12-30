#pragma once
#include "../common/abi.h"

struct CSetAutoAcceptTransportRequestsCommand {
    unsigned char pad00[0x20];
    unsigned int requestState; // +0x20 // GUESS: unit or request state identifier
    unsigned char acceptFlag; // +0x24 // GUESS: auto-accept enabled flag
};

static_assert(__builtin_offsetof(CSetAutoAcceptTransportRequestsCommand, requestState) == 0x20, "requestState offset");
static_assert(__builtin_offsetof(CSetAutoAcceptTransportRequestsCommand, acceptFlag) == 0x24, "acceptFlag offset");

extern "C" EU5_ABI unsigned long long Serializer_BeginField(void* stream); // GUESS: starts a serialized field entry
extern "C" EU5_ABI unsigned long long Serializer_WriteToken(void* stream, unsigned int value); // GUESS: writes a token or delimiter to the stream
extern "C" EU5_ABI unsigned long long Serializer_WriteUInt32(void* stream, unsigned int value); // GUESS: writes a 32-bit unsigned integer value
extern "C" EU5_ABI unsigned long long Serializer_WriteFlag(void* stream, unsigned int value); // GUESS: writes a boolean flag value

extern "C" EU5_ABI unsigned long long SetAutoAcceptTransportRequestsCommand_Serialize(CSetAutoAcceptTransportRequestsCommand* self, void* stream); // GUESS: serializes auto-accept transport request command fields
