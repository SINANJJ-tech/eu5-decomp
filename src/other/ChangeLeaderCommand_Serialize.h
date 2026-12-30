#pragma once
#include "../common/abi.h"

struct SerializerWriter; // GUESS: opaque serialization writer context

struct CChangeLeaderCommand {
    char padding_00[0x20];
    int unitId; // +0x20 // GUESS: unit identifier, -1 when unset
    int leaderId; // +0x24 // GUESS: leader identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(SerializerWriter* writer); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializerWriter* writer, int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializerWriter* writer, int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void ChangeLeaderCommand_Serialize(CChangeLeaderCommand* self, SerializerWriter* writer); // GUESS: saves the object
