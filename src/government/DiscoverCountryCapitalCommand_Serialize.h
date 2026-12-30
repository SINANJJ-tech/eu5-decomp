#pragma once
#include "../common/abi.h"

struct SerializerWriter; // GUESS: opaque serialization writer context

struct CDiscoverCountryCapitalCommand {
    char padding_00[0x20];
    int countryId; // +0x20 GUESS: country identifier
    int capitalId; // +0x24 GUESS: capital identifier
};

extern "C" EU5_ABI void Serializer_BeginField(SerializerWriter* writer); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(SerializerWriter* writer, unsigned int token); // GUESS: writes a format or key token
extern "C" EU5_ABI void Serializer_WriteUInt32(SerializerWriter* writer, int value); // GUESS: writes a 32-bit integer value

extern "C" EU5_ABI void DiscoverCountryCapitalCommand_Serialize(CDiscoverCountryCapitalCommand* self, SerializerWriter* writer); // GUESS: serializes country and capital IDs
