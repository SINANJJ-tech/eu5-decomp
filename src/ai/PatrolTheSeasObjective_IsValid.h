#pragma once
#include "../common/abi.h"

struct CountrySlot { // GUESS: 32-bit key passed to state resolver
    unsigned int word; // +0x00 // GUESS: low 32 bits of key or default value
};

struct CountrySubState { // GUESS: secondary state object holding validity flag
    char padding_0000[0x17C];
    int blockedFlag; // +0x17C // GUESS: zero when patrol objective is allowed
};

struct Country { // GUESS: country object
    char padding_0000[0x3340];
    CountrySubState* subState; // +0x3340 // GUESS: pointer to secondary state object
    char padding_3348[0x88];
    int status; // +0x33D0 // GUESS: status code checked against 0 and 3
};

extern "C" EU5_ABI Country* Country_ResolveById(CountrySlot* slot, unsigned long long arg2, unsigned long long arg3, unsigned long long arg4); // GUESS: resolves the country from slot and forwarded arguments
extern "C" CountrySubState* gDefaultCountrySubState; // GUESS: fallback secondary state pointer when resolved pointer is null

extern "C" EU5_ABI unsigned char PatrolTheSeasObjective_IsValid(unsigned long long ownerInstance, unsigned long long forwardedArg2, unsigned long long forwardedArg3, unsigned long long forwardedArg4); // GUESS: checks whether the patrol objective state is valid
