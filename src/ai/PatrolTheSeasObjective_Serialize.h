#pragma once
#include "../common/abi.h"

struct LocationList { // GUESS: embedded list of locations
    char bytes[20]; // +0x00 GUESS: raw bytes of the list
};

struct CPatrolTheSeasObjective {
    char pad0[0x10]; // +0x00
    LocationList locations; // +0x10 // GUESS: list of locations
    int locationCount; // +0x24 // GUESS: number of locations, nothing is saved when zero
};

static_assert(__builtin_offsetof(CPatrolTheSeasObjective, locations) == 0x10);
static_assert(__builtin_offsetof(CPatrolTheSeasObjective, locationCount) == 0x24);
static_assert(sizeof(CPatrolTheSeasObjective) == 0x28);

extern "C" EU5_ABI void Serializer_BeginField(void* context); // GUESS: starts a serialized entry
extern "C" EU5_ABI void Serializer_WriteToken(void* context, unsigned int token); // GUESS: writes a token
extern "C" EU5_ABI void Serializer_WriteLocations(void* context, LocationList* data); // GUESS: writes a list of locations

extern "C" EU5_ABI void PatrolTheSeasObjective_Serialize(CPatrolTheSeasObjective* self, void* context); // GUESS: saves the object
