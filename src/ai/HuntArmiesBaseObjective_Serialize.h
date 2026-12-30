#pragma once
#include "../common/abi.h"

struct CHuntArmiesBaseObjective {
    char padding_00[0x10];
    char locations[0x14]; // +0x10 // GUESS: list of locations
    int locationCount; // +0x24 // GUESS: number of locations, nothing is saved when zero
    char padding_28[0x8];
    int enemyId; // +0x30 // GUESS: enemy identifier, -1 when unset
};

extern "C" EU5_ABI void Serializer_BeginField(void* writer); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(void* writer, int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteUInt32(void* writer, int value); // GUESS: writes a 32-bit value
extern "C" EU5_ABI void Serializer_WriteLocations(void* writer, void* data); // GUESS: writes a list of locations

extern "C" EU5_ABI void HuntArmiesBaseObjective_Serialize(CHuntArmiesBaseObjective* self, void* writer); // GUESS: saves the object
