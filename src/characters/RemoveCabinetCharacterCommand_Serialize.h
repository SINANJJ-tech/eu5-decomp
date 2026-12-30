#pragma once
#include "../common/abi.h"

struct CRemoveCabinetCharacterCommand {
    void* vtable; // +0x00 // GUESS: virtual table pointer
    char padding_0008[0x18];
    int characterId; // +0x20 // GUESS: character identifier, -1 when absent
    int cabinetId; // +0x24 // GUESS: cabinet identifier, 0 when absent
};

static_assert(__builtin_offsetof(CRemoveCabinetCharacterCommand, characterId) == 0x20);
static_assert(__builtin_offsetof(CRemoveCabinetCharacterCommand, cabinetId) == 0x24);

struct CommandWriter; // GUESS: serialization writer for command fields

extern "C" EU5_ABI void Serializer_BeginField(CommandWriter* writer); // GUESS: begins a serialized field entry
extern "C" EU5_ABI void Serializer_WriteToken(CommandWriter* writer, unsigned int tag); // GUESS: writes a tag or delimiter token
extern "C" EU5_ABI void Serializer_WriteUInt32(CommandWriter* writer, int characterId); // GUESS: writes a character identifier
extern "C" EU5_ABI void Serializer_WriteCount(CommandWriter* writer, int cabinetId); // GUESS: writes a cabinet identifier

extern "C" EU5_ABI void RemoveCabinetCharacterCommand_Serialize(CRemoveCabinetCharacterCommand* self, CommandWriter* writer); // GUESS: serializes present character and cabinet identifiers
