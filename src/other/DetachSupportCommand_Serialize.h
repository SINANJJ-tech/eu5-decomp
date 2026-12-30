#pragma once
#include "../common/abi.h"

struct PacketWriter; // GUESS: command packet writer

struct CDetachSupportCommand {
    unsigned char padding_00[0x20];
    unsigned int targetId; // +0x20 // GUESS: target identifier, 0xFFFFFFFF when unset
};
static_assert(__builtin_offsetof(CDetachSupportCommand, targetId) == 0x20, "targetId must be at +0x20");

extern "C" EU5_ABI void Serializer_BeginField(PacketWriter* writer); // GUESS: begins a record
extern "C" EU5_ABI void Serializer_WriteToken(PacketWriter* writer, unsigned int value); // GUESS: writes an unsigned integer token or value
extern "C" EU5_ABI void Serializer_WriteUInt32(PacketWriter* writer, unsigned int targetId); // GUESS: writes the target identifier

extern "C" EU5_ABI void DetachSupportCommand_Serialize(CDetachSupportCommand* self, PacketWriter* writer); // GUESS: writes command data into the packet writer
