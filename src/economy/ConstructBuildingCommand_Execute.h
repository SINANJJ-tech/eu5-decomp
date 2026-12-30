#pragma once
#include "../common/abi.h"

struct CountryLocation { // GUESS: embedded country and location
    unsigned char pad00[4];
    unsigned short locationIndex; // +0x04 // GUESS: index into the location table
};

struct CConstructBuildingCommand {
    unsigned char pad00[0x20];
    void* auxiliaryPointer; // +0x20 // GUESS: auxiliary pointer forwarded to construction handler
    CountryLocation subObject; // +0x28 // GUESS: embedded country and location
};

struct LocationTable { // GUESS: global game state with the location table
    unsigned char pad00[0x150];
    unsigned long long baseAddress; // +0x150 // GUESS: base address of pointer array
    unsigned char pad158[4];
    int entryCount; // +0x15C // GUESS: number of locations
};

extern "C" void* gGameState; // GUESS: global game state
extern "C" void* gDefaultLocation; // GUESS: default location

extern "C" void* EU5_ABI Country_ResolveById(CountryLocation* subObject, void* fallbackSlot); // GUESS: resolves the country from the command's sub-object
extern "C" unsigned long long EU5_ABI ExecuteBuildingConstruction(
    void* target,
    void* selectedEntry,
    void* auxiliaryPointer,
    unsigned long long flags,
    void* userData,
    unsigned long long reserved,
    unsigned char byteFlag,
    int intFlag); // GUESS: performs building construction for a country in a location

extern "C" unsigned long long EU5_ABI ConstructBuildingCommand_Execute(CConstructBuildingCommand* self, void* userData); // GUESS: resolves the location and the country, then executes construction
