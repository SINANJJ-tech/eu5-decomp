#pragma once
#include "../common/abi.h"

enum class DynastyNameType : unsigned int { // GUESS: dynasty name formatting mode
    Default, // GUESS: default name mode
    Type1, // GUESS: name mode 1
    Type2, // GUESS: name mode 2
    Type3, // GUESS: name mode 3
    Type4, // GUESS: name mode 4
    Type5, // GUESS: name mode 5
};

struct StoredText { // GUESS: stored string object
    unsigned char unknown_00[1]; // +0x00
};

struct SetDynastyNameTypeEffect {
    unsigned char unknown_00[0x40]; // +0x00
    DynastyNameType nameType; // +0x40 // GUESS: parsed dynasty name mode
    unsigned char unknown_44[4]; // +0x44
    StoredText text; // +0x48 // GUESS: stored token text
};

struct ParseToken { // GUESS: script parser token
    int id; // +0x00 // GUESS: token identifier
    unsigned char unknown_04[4]; // +0x04
    const char* text; // +0x08 // GUESS: token text pointer
    unsigned int unknown_10; // +0x10
    unsigned int textLength; // +0x14 // GUESS: token text length in bytes
};

extern "C" EU5_ABI void StoredText_Assign(StoredText* target, const char* value); // GUESS: assigns a C string to stored text
extern "C" const char kEmptyString[]; // GUESS: empty string fallback

extern "C" EU5_ABI bool SetDynastyNameTypeEffect_Parse(SetDynastyNameTypeEffect* effect, const ParseToken* token); // GUESS: parses a token into the dynasty name type effect
