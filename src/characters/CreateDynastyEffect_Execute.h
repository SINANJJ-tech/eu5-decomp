#pragma once
#include "../common/abi.h"

using Byte = unsigned char;
using Address = unsigned long long;

struct ExternalText { // GUESS: heap-backed string view
    const char* data; // +0x00 GUESS: pointer to characters
    unsigned size; // +0x08 GUESS: byte length
};

union DynastyName { // GUESS: small-string or external dynasty name
    ExternalText external; // +0x00 GUESS: external text representation
    char inlineStorage[16]; // +0x00 GUESS: inline character buffer
};

struct CreateDynastyEffect {
    Byte unknown_00[64]; // +0x00
    DynastyName name; // +0x40 GUESS: configured dynasty name
};

struct TextView { // GUESS: nullable string view
    const char* data; // +0x00 GUESS: pointer to characters
    unsigned size; // +0x08 GUESS: byte length
    bool absent; // +0x0c GUESS: true when no text is supplied
};

struct CompareLimits { // GUESS: page-boundary limits for block string comparison
    unsigned short mask; // +0x00 GUESS: address alignment mask
    unsigned short lastSafeStart; // +0x02 GUESS: highest offset safe for 16-byte reads
};

extern "C" const char kRandomDynastyKeyword[]; // GUESS: keyword selecting a random dynasty name
extern "C" const CompareLimits gStringCompareLimits; // GUESS: safe block comparison limits
extern "C" EU5_ABI int CompareStrings(const char* left, const char* right); // GUESS: compares two null-terminated strings
extern "C" EU5_ABI void ValidateDynastyName(const TextView* supplied, const TextView* fallback, unsigned unknownA, unsigned unknownB); // GUESS: validates a supplied dynasty name

extern "C" EU5_ABI void CreateDynastyEffect_Execute(const CreateDynastyEffect* effect); // GUESS: validates non-random dynasty name on effect
