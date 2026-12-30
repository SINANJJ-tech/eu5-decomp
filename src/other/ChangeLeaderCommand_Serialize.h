#pragma once
#include "../common/abi.h"

struct SerializerWriter; // GUESS: opaque serialization writer context

struct CChangeLeaderCommand {
    char padding_00[0x20];
    int primaryLeaderId; // +0x20 GUESS: first leader identifier
    int secondaryLeaderId; // +0x24 GUESS: second leader identifier
};

extern "C" EU5_ABI void Serializer_BeginField(SerializerWriter* writer); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializerWriter* writer, int token); // GUESS: writes a format or key token
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializerWriter* writer, int value); // GUESS: writes a 32-bit integer value

extern "C" EU5_ABI void ChangeLeaderCommand_Serialize(CChangeLeaderCommand* self, SerializerWriter* writer); // GUESS: serializes leader IDs
