#pragma once
#include "../common/abi.h"

struct PacketWriter; // GUESS: command packet writer

struct CDetachSupportCommand {
    unsigned char padding_00[0x20];
    unsigned int unitId; // +0x20 // GUESS: unit identifier, -1 when unset
};
static_assert(__builtin_offsetof(CDetachSupportCommand, unitId) == 0x20, "unitId must be at +0x20");

extern "C" EU5_ABI void Serializer_BeginField(PacketWriter* writer); // GUESS: begins a record
extern "C" EU5_ABI void Serializer_WriteToken(PacketWriter* writer, unsigned int value); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(PacketWriter* writer, unsigned int unitId); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void DetachSupportCommand_Serialize(CDetachSupportCommand* self, PacketWriter* writer); // GUESS: saves the object
