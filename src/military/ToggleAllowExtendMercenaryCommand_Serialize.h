#pragma once
#include "../common/abi.h"

struct CToggleAllowExtendMercenaryCommand
{
    unsigned char pad00[0x20];
    int mercenaryState;        // +0x20 // GUESS: mercenary state or identifier
    unsigned char allowExtend; // +0x24 // GUESS: byte flag toggled by the command
};

extern "C" void EU5_ABI Serializer_BeginField(void* archive); // GUESS: starts a new serialized entry
extern "C" void EU5_ABI Serializer_WriteToken(void* archive, unsigned int token); // GUESS: writes a structural or field tag token
extern "C" void EU5_ABI Serializer_WriteUInt32(void* archive, unsigned int value); // GUESS: writes the 32-bit state value
extern "C" void EU5_ABI Serializer_WriteFlag(void* archive, unsigned int value); // GUESS: writes the boolean flag value

extern "C" void EU5_ABI ToggleAllowExtendMercenaryCommand_Serialize(CToggleAllowExtendMercenaryCommand* self, void* archive); // GUESS: serializes command fields into an archive
