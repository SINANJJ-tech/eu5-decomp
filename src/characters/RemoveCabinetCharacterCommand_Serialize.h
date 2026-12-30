#pragma once
#include "../common/abi.h"

struct CRemoveCabinetCharacterCommand {
    void* vtable; // +0x00 // GUESS: virtual table pointer
    char padding_0008[0x18];
    int countryId; // +0x20 // GUESS: country identifier, -1 when unset
    int cabinetIndex; // +0x24 // GUESS: index in the cabinet, 0 when unset
};

static_assert(__builtin_offsetof(CRemoveCabinetCharacterCommand, countryId) == 0x20);
static_assert(__builtin_offsetof(CRemoveCabinetCharacterCommand, cabinetIndex) == 0x24);

struct CommandWriter; // GUESS: serialization writer for command fields

extern "C" EU5_ABI void Serializer_BeginField(CommandWriter* writer); // GUESS: begins a serialized field entry
extern "C" EU5_ABI void Serializer_WriteToken(CommandWriter* writer, unsigned int tag); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(CommandWriter* writer, int countryId); // GUESS: writes a 32-bit value
extern "C" EU5_ABI void Serializer_WriteCount(CommandWriter* writer, int cabinetIndex); // GUESS: writes a signed number

extern "C" EU5_ABI void RemoveCabinetCharacterCommand_Serialize(CRemoveCabinetCharacterCommand* self, CommandWriter* writer); // GUESS: saves the object
