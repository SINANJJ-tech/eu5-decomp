#pragma once
#include "../common/abi.h"

struct KeyRange { // GUESS: inclusive range entry for binary search
    unsigned short start; // +0x00 // GUESS: range start value
    unsigned short span; // +0x02 // GUESS: range length added to start
};

struct LookupObject { // GUESS: object holding the lookup key
    char pad00[0x20];
    int keyValue; // +0x20 // GUESS: raw key value clamped before search
};

struct LookupManager { // GUESS: table mapping indices to lookup objects
    char pad00[0x150];
    LookupObject** objects; // +0x150 // GUESS: array of object pointers
    char pad158[4];
    int objectLimit; // +0x15C // GUESS: upper bound for valid object indices
};

struct CHuntArmiesObjective {
    char pad00[0x18];
    KeyRange* ranges; // +0x18 // GUESS: sorted array of key ranges
    char pad20[4];
    int rangeCount; // +0x24 // GUESS: number of entries in ranges
};

extern "C" LookupManager* gGameState; // GUESS: global pointer to lookup manager
extern "C" LookupObject* gDefaultLocation; // GUESS: fallback lookup object pointer

extern "C" unsigned int EU5_ABI HuntArmiesObjective_CheckKeyInRange(CHuntArmiesObjective* self, const unsigned short* indexPtr); // GUESS: checks whether an indexed object's key falls inside any objective range
