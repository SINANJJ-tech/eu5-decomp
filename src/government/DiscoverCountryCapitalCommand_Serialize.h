#pragma once
#include "../common/abi.h"

struct SerializerWriter; // GUESS: opaque serialization writer context

struct CDiscoverCountryCapitalCommand {
    char padding_00[0x20];
    int actorId; // +0x20 // GUESS: actor identifier, -1 when unset
    int recipientId; // +0x24 // GUESS: recipient identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(SerializerWriter* writer); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializerWriter* writer, unsigned int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializerWriter* writer, int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void DiscoverCountryCapitalCommand_Serialize(CDiscoverCountryCapitalCommand* self, SerializerWriter* writer); // GUESS: saves the object
