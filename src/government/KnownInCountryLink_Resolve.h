#pragma once
#include "../common/abi.h"

enum : unsigned short { // GUESS: country link tag constants
    kResolvedLinkType = 2, // GUESS: result type tag for resolved link
    kCountryCodeTag = 8, // GUESS: tag identifying country code entry
};

enum : unsigned int { // GUESS: country link constants
    kCountrySubObjectOffset = 0x4D0u, // GUESS: byte offset to sub-object in country base
    kInvalidCountryNumber = 0xFFFFFFFFu, // GUESS: sentinel for missing country id
};

struct CKnownInCountryLink;

struct CountryCodeEntry { // GUESS: tagged country entry record
    unsigned short code; // +0x00 // GUESS: entry type tag
    unsigned char pad_02[6]; // +0x02
    unsigned int number; // +0x08 // GUESS: country identifier
};

struct CountryNode { // GUESS: link node holding lookup key
    unsigned char pad_00[8]; // +0x00
    unsigned long long value; // +0x08 // GUESS: 64-bit lookup key
};

struct CountryLink { // GUESS: input link context
    CountryCodeEntry* entry; // +0x00 // GUESS: pointer to tagged country entry
    unsigned char pad_08[0x20]; // +0x08
    CountryNode* node; // +0x28 // GUESS: pointer to secondary node
};

struct CountryLinkResult { // GUESS: output record for resolved country link
    unsigned short type; // +0x00 // GUESS: result type tag
    unsigned short state; // +0x02 // GUESS: result state flag
    unsigned char pad_04[4]; // +0x04
    unsigned long long value; // +0x08 // GUESS: resolved 64-bit value
};

struct LinkQuery { // GUESS: 4-byte country id query
    unsigned int number; // +0x00 // GUESS: country identifier or invalid sentinel
};

extern "C" EU5_ABI unsigned char* Country_ResolveById(LinkQuery* query); // GUESS: looks up country record base pointer by id
extern "C" EU5_ABI unsigned long long* ResolveKnownInCountry(unsigned char* base, unsigned long long value); // GUESS: resolves link value from country sub-object

extern "C" EU5_ABI unsigned long long KnownInCountryLink_Resolve(CKnownInCountryLink* self, CountryLinkResult* out, CountryLink* link); // GUESS: resolves known-in-country link into output record
