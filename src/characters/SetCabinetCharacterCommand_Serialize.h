#pragma once
#include "../common/abi.h"

struct CSetCabinetCharacterCommand {
    unsigned char pad00[0x20];
    int primaryCharacter; // +0x20 // GUESS: primary character identifier or invalid sentinel
    int secondaryCharacter; // +0x24 // GUESS: secondary character identifier or invalid sentinel
    int characterEnabled; // +0x28 // GUESS: character enabled flag or value
};

extern "C" void EU5_ABI Serializer_BeginField(void* writer); // GUESS: starts a serialized field entry
extern "C" void EU5_ABI Serializer_WriteToken(void* writer, int token); // GUESS: writes a serialization token
extern "C" void EU5_ABI Serializer_WriteUInt32(void* writer, int value); // GUESS: writes a character identifier
extern "C" void EU5_ABI Serializer_WriteCount(void* writer, int value); // GUESS: writes a character flag value

extern "C" void EU5_ABI SetCabinetCharacterCommand_Serialize(CSetCabinetCharacterCommand* self, void* writer); // GUESS: serializes cabinet character command fields
