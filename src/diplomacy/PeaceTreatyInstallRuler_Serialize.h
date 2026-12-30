#pragma once
#include "../common/abi.h"

struct CPeaceTreatyInstallRuler {
    unsigned char padding_00[0x40];
    int rulerId; // +0x40 GUESS: ruler identifier
    int rulerType; // +0x44 GUESS: ruler type identifier
    unsigned char enabled; // +0x48 GUESS: non-zero when rulerType should be serialized
    unsigned char padding_49[3];
};

extern "C" EU5_ABI void Serializer_BeginField(void* writer); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(void* writer, int token); // GUESS: writes a format or key token
extern "C" EU5_ABI void Serializer_WriteUInt32(void* writer, int value); // GUESS: writes a 32-bit integer value

extern "C" EU5_ABI void PeaceTreatyInstallRuler_Serialize(CPeaceTreatyInstallRuler* self, void* writer); // GUESS: serializes install-ruler peace treaty fields
