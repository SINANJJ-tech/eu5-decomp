#pragma once
#include "../common/abi.h"

struct CToggleAllowExtendMercenaryCommand
{
    unsigned char pad00[0x20];
    int mercenaryId;        // +0x20 // GUESS: mercenary identifier, -1 when unset
    unsigned char allow; // +0x24 // GUESS: allow flag, saved when zero
};

extern "C" void EU5_ABI Serializer_BeginField(void* archive); // GUESS: starts a new serialized entry
extern "C" void EU5_ABI Serializer_WriteToken(void* archive, unsigned int token); // GUESS: writes a token
extern "C" void EU5_ABI Serializer_WriteUInt32(void* archive, unsigned int value); // GUESS: writes a 32-bit value
extern "C" void EU5_ABI Serializer_WriteFlag(void* archive, unsigned int value); // GUESS: writes a flag

extern "C" void EU5_ABI ToggleAllowExtendMercenaryCommand_Serialize(CToggleAllowExtendMercenaryCommand* self, void* archive); // GUESS: saves the object
