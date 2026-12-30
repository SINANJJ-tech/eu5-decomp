#pragma once
#include "../common/abi.h"

struct CSetCabinetCharacterCommand {
    unsigned char pad00[0x20];
    int countryId; // +0x20 // GUESS: country identifier, -1 when unset
    int characterId; // +0x24 // GUESS: character identifier, -1 when unset
    int cabinetIndex; // +0x28 // GUESS: index in the cabinet, 0 when unset
};

extern "C" void EU5_ABI Serializer_BeginField(void* writer); // GUESS: starts a serialized field entry
extern "C" void EU5_ABI Serializer_WriteToken(void* writer, int token); // GUESS: writes a token
extern "C" void EU5_ABI Serializer_WriteUInt32(void* writer, int value); // GUESS: writes a 32-bit value
extern "C" void EU5_ABI Serializer_WriteCount(void* writer, int value); // GUESS: writes a signed number

extern "C" void EU5_ABI SetCabinetCharacterCommand_Serialize(CSetCabinetCharacterCommand* self, void* writer); // GUESS: saves the object
