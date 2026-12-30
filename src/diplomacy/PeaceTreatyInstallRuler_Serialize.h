#pragma once
#include "../common/abi.h"

struct CPeaceTreatyInstallRuler {
    unsigned char padding_00[0x40];
    int countryId; // +0x40 // GUESS: country identifier, -1 when unset
    int overrideActualTakerId; // +0x44 // GUESS: overriding taker identifier, -1 when unset
    unsigned char hasOverride; // +0x48 // GUESS: nonzero when overrideActualTakerId is set
    unsigned char padding_49[3];
};

extern "C" EU5_ABI void Serializer_BeginField(void* writer); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(void* writer, int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(void* writer, int value); // GUESS: writes a 32-bit value

extern "C" EU5_ABI void PeaceTreatyInstallRuler_Serialize(CPeaceTreatyInstallRuler* self, void* writer); // GUESS: saves the object
